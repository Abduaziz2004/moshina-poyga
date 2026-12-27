#include "bot.h"
#include <algorithm>
#include <cmath>
#include "track.h"

// ---------- Sozlamalar: har daraja uchun bitta qator ----------
struct Skill {
    float topSpeed;       // shundan tez yurmaydi, piksel/soniya
    float cornerGrip;     // burilishda jasorati: katta bo'lsa, kechroq tormozlaydi
    float nitroFrom;      // zaxira shunga yetganda nitro yoqadi (100 dan katta = hech qachon)
    float apex;           // burilishning ichki tomoniga shuncha piksel yaqinlashadi
    bool overtakes;       // oldidagi mashinani aylanib o'tadimi
};
static Skill skillOf(Bot level) {
    if (level == Bot::Easy) return {250, 1.5f, 101, 0, false};
    if (level == Bot::Normal) return {310, 2.0f, 70, 12, true};
    return {1000, 2.6f, 15, 24, true};
}

const float BRAKING = 520;         // tormozlash hisobida ishlatiladigan sekinlashish
const float STUCK_SPEED = 25;      // shundan sekin yursa, tiqilgan deb hisoblanadi
const float STUCK_TIME = 0.6f;     // shuncha soniya tiqilsa, orqaga yuradi
const float REVERSE_TIME = 0.9f;
const float OVERTAKE_TIME = 0.7f;  // urilishdan shuncha soniya oldin yonga chiqadi
const float PASS_LANE = 35;        // o'tayotganda yo'l o'rtasidan shuncha yonda yuradi

static int wrap(int i) {
    int n = (int)roadPoints().size();
    return (i % n + n) % n;
}

static int nearestPoint(Vec2 p) {
    const auto& pts = roadPoints();
    int best = 0;
    float bestSq = 1e18f;    // masofaning kvadrati: taqqoslash uchun ildiz kerak emas
    for (int i = 0; i < (int)pts.size(); i++) {
        Vec2 to = pts[i] - p;
        if (dot(to, to) >= bestSq) continue;
        bestSq = dot(to, to);
        best = i;
    }
    return best;
}

static Vec2 nearestCenter(Vec2 p) { return roadPoints()[nearestPoint(p)]; }

static Vec2 directionAt(int i) {
    Vec2 ab = roadPoints()[wrap(i + 1)] - roadPoints()[wrap(i)];
    return ab * (1 / length(ab));
}

// Yo'l egriligi, 1/piksel. Musbat = o'ngga buriladi
static float curveAt(int i) {
    Vec2 a = directionAt(i - 4), b = directionAt(i + 4);
    float dist = 0;
    for (int k = i - 4; k < i + 4; k++) dist += length(roadPoints()[wrap(k + 1)] - roadPoints()[wrap(k)]);
    return std::atan2(a.x * b.y - a.y * b.x, dot(a, b)) / dist;
}

// Hozir qancha tez yursa, oldindagi hamma burilishga sekinlashib ulguradi
static float safeSpeed(int from, const Skill& skill) {
    float best = skill.topSpeed, dist = 0;
    for (int k = 0; k < 40 && dist < 320; k += 2) {
        float limit = skill.cornerGrip / std::max(std::fabs(curveAt(from + k)), 0.001f);
        best = std::min(best, std::sqrt(limit * limit + 2 * BRAKING * dist));
        dist += length(roadPoints()[wrap(from + k + 2)] - roadPoints()[wrap(from + k)]);
    }
    return best;
}

// Yo'l o'rtasidan qancha yonda yursin: burilishning ichki tomoni yoki raqibning bo'sh yoni.
// O'tish tomoni bir marta tanlanadi va o'tib bo'lguncha o'zgarmaydi, aks holda bot ikkilanib qoladi
static float chooseLane(const Car& me, const Car& rival, int here, const Skill& skill, BotMemory& mem) {
    float curve = curveAt(here + 8);
    float lane = std::clamp(curve * 160, -1.0f, 1.0f) * skill.apex;
    if (!skill.overtakes || rival.finishTime >= 0) return lane;

    Vec2 dir = directionAt(here), side = {-dir.y, dir.x};
    Vec2 to = rival.pos - me.pos;
    float ahead = dot(to, dir);
    float closing = dot(me.vel - rival.vel, dir);
    float reach = 60 + std::clamp(closing, 0.0f, 400.0f) * OVERTAKE_TIME;    // tez yaqinlashsa, uzoqroqdan
    if (mem.passLane != 0 && (ahead < -40 || ahead > reach + 80)) mem.passLane = 0;
    if (mem.passLane == 0 && closing > 0 && ahead > 0 && ahead < reach && std::fabs(dot(to, side)) < 40) {
        float rivalLane = dot(rival.pos - nearestCenter(rival.pos), side);
        bool goRight = std::fabs(rivalLane) > 8 ? rivalLane < 0 : curve > 0;    // bo'sh yon yoki ichki tomon
        mem.passLane = goRight ? PASS_LANE : -PASS_LANE;
    }
    return mem.passLane != 0 ? mem.passLane : lane;
}

PlayerInput botInput(const Car& me, const Car& rival, Bot level, BotMemory& mem, float dt) {
    const Skill skill = skillOf(level);
    const auto& pts = roadPoints();
    const int n = (int)pts.size(), perLine = n / LINES;
    int here = nearestPoint(me.pos);
    float speed = length(me.vel);

    // Qayerga qarab haydaydi
    int look = here + 6 + (int)(speed / 60);
    float lane = chooseLane(me, rival, here, skill, mem);
    Vec2 d = directionAt(look);
    Vec2 target = pts[wrap(look)] + Vec2{-d.y, d.x} * lane;

    // Turtilib, navbatdagi chiziqni o'tkazib yuborgan bo'lsa, uning orqasiga qaytadi
    int line = me.passed % LINES * perLine;
    int left = wrap(line - here);                       // chiziqqacha qancha nuqta qoldi
    bool missed = left > perLine + 12 && left < n - 2;
    if (missed) target = pts[wrap(line - 14)];

    Vec2 to = target - me.pos;
    float turn = std::remainder(std::atan2(to.y, to.x) - me.angle, 6.2831853f);
    PlayerInput in;

    // Devorga yoki raqibga tiqilib qolsa, orqaga yurib, burilib chiqadi
    mem.stuck = speed < STUCK_SPEED ? mem.stuck + dt : 0;
    if (mem.stuck > STUCK_TIME) {
        mem.stuck = 0;
        mem.reverse = REVERSE_TIME;
    }
    if (mem.reverse > 0) {
        mem.reverse -= dt;
        in.brake = true;
        in.left = turn > 0;     // orqaga yurganda rul teskari ishlaydi
        in.right = turn < 0;
        return in;
    }

    float limit = missed ? 150 : safeSpeed(here, skill);
    if (std::fabs(turn) > 0.6f) limit = std::min(limit, 130.0f);
    in.gas = speed < limit;
    in.brake = speed > limit + 45;
    in.left = turn < -0.05f;
    in.right = turn > 0.05f;

    // Nitro faqat to'g'ri ketayotganda va tezlashishga joy bor paytda
    bool room = std::fabs(turn) < 0.15f && limit > speed + 40;
    in.nitro = room && !missed && (me.boosting || me.nitro >= skill.nitroFrom);
    return in;
}
