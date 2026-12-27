#include "car.h"
#include <algorithm>
#include <cmath>
#include "track.h"

// ---------- Sozlamalar (o'yinni shu yerda moslaysiz) ----------
const float ACC = 420;            // gaz kuchi. Eng katta tezlik = ACC / DRAG = 350
const float DRAG = 1.2f;          // yo'ldagi qarshilik
const float BRAKE = 600;          // tormoz kuchi
const float REVERSE = 144;        // orqaga yurish kuchi
const float TURN = 2.2f;          // burilish tezligi, radian/soniya
const float TURN_SPEED = 120;     // shu tezlikdan boshlab rul to'liq ishlaydi
const float GRIP = 4;             // yonga sirpanish shuncha tez so'nadi
const float DRAG_GRASS = 3;       // o'tdagi qarshilik
const float GRIP_GRASS = 2;       // o'tdagi ushlash
const float NITRO_POWER = 1.35f;  // nitro gazni shuncha marta kuchaytiradi
const float DRAFT_POWER = 1.12f;     // havo izida gaz shuncha marta kuchliroq: 350 -> 392
const float DRAFT_LENGTH = 150;      // havo izi raqib ortida shuncha pikselga cho'ziladi
const float DRAFT_WIDTH = 20;        // yonga shundan ko'p chiqsa, havo izi yo'q
const float DRAFT_SPEED = 200;       // ikkala mashina ham shundan tez yurishi kerak
const float NITRO_USE = 40;          // nitro yonganda zaxira soniyasiga shuncha kamayadi
const float NITRO_GAIN = 6;          // yo'lda soniyasiga shuncha yig'iladi
const float NITRO_GAIN_BEHIND = 9;   // orqadagi o'yinchi tezroq yig'adi

void moveCar(Car& c, PlayerInput in, float dt) {
    // 1. Burilish: turgan mashina burilmaydi, orqaga yurganda teskari buriladi
    Vec2 f = {std::cos(c.angle), std::sin(c.angle)};
    float steer = (in.right ? 1.0f : 0.0f) - (in.left ? 1.0f : 0.0f);
    c.angle += TURN * steer * std::clamp(dot(c.vel, f) / TURN_SPEED, -1.0f, 1.0f) * dt;

    // 2. Tezlikni yangi yo'nalish bo'yicha ikkiga ajratish
    f = {std::cos(c.angle), std::sin(c.angle)};
    Vec2 r = {-f.y, f.x};
    float vf = dot(c.vel, f);    // oldinga
    float vr = dot(c.vel, r);    // yonga

    // 3. Tormoz gazdan ustun, nitro faqat yo'lda ishlaydi
    c.boosting = in.gas && !in.brake && in.nitro && c.nitro > 0 && c.onRoad;
    float acc = 0;
    if (in.brake) {
        if (vf > 0) vf = std::max(0.0f, vf - BRAKE * dt);
        else acc = -REVERSE;
    } else if (in.gas) {
        acc = c.boosting ? ACC * NITRO_POWER : ACC;
        if (c.drafting) acc *= DRAFT_POWER;
    }

    // 4. Qarshilik va yon sirpanish
    vf += (acc - (c.onRoad ? DRAG : DRAG_GRASS) * vf) * dt;
    vr *= std::exp(-(c.onRoad ? GRIP : GRIP_GRASS) * dt);

    // 5. Yangi tezlik va joy
    c.vel = f * vf + r * vr;
    c.pos = c.pos + c.vel * dt;
}

void checkLine(Car& c, float raceTime, float dt) {
    const Line& ln = checkLines()[c.passed % LINES];    // faqat navbatdagi chiziq
    float s0 = dot(c.prev - ln.center, ln.dir);
    float s1 = dot(c.pos - ln.center, ln.dir);
    if (!(s0 < 0 && s1 >= 0)) return;                   // to'g'ri yo'nalishda kesmadi

    float t = s0 / (s0 - s1);                           // kesgan lahza, 0..1
    Vec2 hit = c.prev + (c.pos - c.prev) * t;
    if (std::fabs(dot(hit - ln.center, ln.normal)) > ROAD_HALF + 40) return;

    float now = raceTime + t * dt;
    if (c.passed % LINES == 0) {                        // start/marra chizig'i
        int lap = c.passed / LINES;                     // hozir tugagan aylana, 1..LAPS
        if (lap > 0) c.bestLap = std::min(c.bestLap, now - c.lapStart);
        if (lap > 0 && lap <= LAPS) c.lapTimes[lap - 1] = now - c.lapStart;
        c.lapStart = now;
    }
    c.passed++;
    if (c.passed == LAPS * LINES + 1) c.finishTime = now;
}

bool isAhead(const Car& a, const Car& b) {
    if (a.passed != b.passed) return a.passed > b.passed;
    Vec2 next = checkLines()[a.passed % LINES].center;
    return length(a.pos - next) < length(b.pos - next);
}

void updateNitro(Car& c, bool behind, float dt) {
    float rate = 0;                                          // o'tda o'zgarmaydi
    if (c.boosting) rate = -NITRO_USE;
    else if (c.onRoad) rate = behind ? NITRO_GAIN_BEHIND : NITRO_GAIN;
    c.nitro = std::clamp(c.nitro + rate * dt, 0.0f, 100.0f);
}

bool inDraft(const Car& c, const Car& rival) {
    if (!c.onRoad || length(c.vel) < DRAFT_SPEED || length(rival.vel) < DRAFT_SPEED) return false;
    Vec2 f = {std::cos(c.angle), std::sin(c.angle)};
    Vec2 to = rival.pos - c.pos;
    float ahead = dot(to, f), side = std::fabs(dot(to, Vec2{-f.y, f.x}));
    // Raqib oldinda, bir chiziqda va shu tomonga ketyapti (qarama-qarshi kelayotgani hisobmas)
    return ahead > 0 && ahead < DRAFT_LENGTH && side < DRAFT_WIDTH && dot(rival.vel, f) > DRAFT_SPEED * 0.8f;
}
