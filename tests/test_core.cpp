// Back end testlari. Oyna ochilmaydi, faqat hisob tekshiriladi.
//   ./build/test_core 1    faqat 1-bosqich
//   ./build/test_core 3    1, 2 va 3-bosqich
//   ./build/test_core 7    7-bosqich ham: trassalar, havo izi, statistika, kompyuter raqib
//   ./build/test_core 7 7  faqat 7-bosqich (ikkinchi son: qaysi bosqichdan boshlash)
//   ./build/test_core      hammasi
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include "../core/bot.h"
#include "../core/car.h"
#include "../core/collision.h"
#include "../core/game.h"
#include "../core/track.h"

static int total = 0, failed = 0;

static void check(bool ok, const char* what) {
    total++;
    if (!ok) failed++;
    std::printf("  %s  %s\n", ok ? "OK  " : "XATO", what);
}

static bool same(float a, float b, float eps) { return std::fabs(a - b) <= eps; }

// Tekis yo'lda (yoki o'tda) bir xil tugmalar bilan yurgizib ko'rish
static Car drive(Car c, PlayerInput in, float seconds, bool onRoad = true) {
    for (int i = 0; i < (int)std::lround(seconds * 60); i++) {
        c.onRoad = onRoad;
        moveCar(c, in, DT);
    }
    return c;
}

static const PlayerInput GAS = {true, false, false, false, false};
static const PlayerInput GAS_NITRO = {true, false, false, false, true};
static const PlayerInput BRAKING = {false, true, false, false, false};

// ---------- 1-bosqich: trassa va harakat ----------
static void stage1() {
    std::printf("1-bosqich: trassa va harakat\n");
    RoadHit mid = nearestRoad({640, 635});
    check(same(mid.distance, 0, 0.5f), "yo'l o'rtasida masofa 0");
    check(same(mid.dir.x, 1, 0.05f) && same(mid.dir.y, 0, 0.05f), "startda yo'l o'ngga qaragan");
    check(same(nearestRoad({640, 665}).distance, 30, 1), "o'rtadan 30 piksel chetda masofa 30");
    check(nearestRoad({640, 520}).distance > ROAD_HALF, "trassa ichidagi maydon yo'l emas");

    Car still;
    Car fast = drive(still, GAS, 5);
    check(fast.vel.x > 349 && fast.vel.x < 350.01f, "5 soniya gaz: tezlik 349 va 350 orasida");
    check(fast.pos.x > 1000, "gaz bosilgan mashina oldinga yurdi");
    check(same(drive(still, GAS, 5, false).vel.x, 140, 0.5f), "o'tda tezlik 140");

    Car full;
    full.nitro = 100;
    float nitroSpeed = drive(full, GAS_NITRO, 6).vel.x;
    check(nitroSpeed > 471 && nitroSpeed < 472.6f, "nitro bilan tezlik 472.5 gacha");
    check(same(drive(full, GAS_NITRO, 6, false).vel.x, 140, 0.5f), "o'tda nitro ishlamaydi");
    Car empty;
    empty.nitro = 0;
    check(drive(empty, GAS_NITRO, 6).vel.x < 350.01f, "zaxira tugasa nitro ishlamaydi");

    check(same(drive(fast, BRAKING, 0.45f).vel.x, 0, 1), "350 dan 0.45 soniyada to'xtaydi");
    check(same(drive(still, BRAKING, 8).vel.x, -120, 0.5f), "orqaga tezlik 120");
    PlayerInput both = {true, true, false, false, false};
    check(drive(fast, both, 0.3f).vel.x < 200, "gaz va tormoz birga bosilsa, tormoz ustun");

    PlayerInput right = {true, false, false, true, false}, left = {true, false, true, false, false};
    PlayerInput onlyRight = {false, false, false, true, false};
    check(drive(still, onlyRight, 2).angle == 0, "turgan mashina burilmaydi");
    check(drive(fast, right, 0.5f).angle > 0.5f, "o'ngga burilganda burchak oshadi");
    check(drive(fast, left, 0.5f).angle < -0.5f, "chapga burilganda burchak kamayadi");
    PlayerInput backRight = {false, true, false, true, false};
    check(drive(drive(still, BRAKING, 4), backRight, 0.5f).angle < 0, "orqaga yurganda rul teskari");
}

// ---------- 2-bosqich: to'qnashuv va devor ----------
static void stage2() {
    std::printf("2-bosqich: to'qnashuv va devor\n");
    Car a, b;
    a.pos = b.pos = {500, 300};
    collide(a, b);
    check(same(length(b.pos - a.pos), 30, 0.01f), "bitta nuqtadagi mashinalar 30 pikselga ajraladi");

    a = Car{};
    b = Car{};
    a.pos = {500, 300};
    b.pos = {520, 305};
    a.vel = {300, 20};
    b.vel = {-100, 0};
    float before = dot(a.vel, a.vel) + dot(b.vel, b.vel);
    float speed = collide(a, b);
    check(speed > 300, "urilish tezligi qaytariladi");
    check(same(a.vel.x + b.vel.x, 200, 0.1f) && same(a.vel.y + b.vel.y, 20, 0.1f), "tezliklar yig'indisi o'zgarmaydi");
    check(a.vel.x < 300 && b.vel.x > -100, "urilgandan keyin ikkalasining tezligi o'zgardi");
    check(dot(a.vel, a.vel) + dot(b.vel, b.vel) <= before, "to'qnashuv energiya qo'shmaydi");

    a.pos = {500, 300};
    b.pos = {600, 300};
    a.vel = {300, 0};
    check(collide(a, b) == 0 && a.vel.x == 300, "uzoqdagi mashinalar to'qnashmaydi");
    b.pos = {520, 300};
    a.vel = {-50, 0};
    b.vel = {50, 0};
    check(collide(a, b) == 0 && a.vel.x == -50, "uzoqlashayotgan mashinalar tezligi o'zgarmaydi");

    Car w;
    w.pos = {0, 0};
    w.vel = {-100, -100};
    hitWalls(w);
    check(same(w.pos.x, 15, 0.01f) && same(w.pos.y, 75, 0.01f), "chap va yuqori devor");
    check(same(w.vel.x, 30, 0.01f) && same(w.vel.y, 30, 0.01f), "devordan 0.3 kuch bilan qaytadi");
    w.pos = {2000, 2000};
    w.vel = {100, 100};
    hitWalls(w);
    check(same(w.pos.x, 1265, 0.01f) && same(w.pos.y, 705, 0.01f), "o'ng va pastki devor");
    check(same(w.vel.x, -30, 0.01f) && same(w.vel.y, -30, 0.01f), "u yerdan ham orqaga qaytadi");
    w.pos = {600, 400};
    w.vel = {100, 50};
    hitWalls(w);
    check(w.vel.x == 100 && w.vel.y == 50, "o'rtadagi mashinaga devor ta'sir qilmaydi");
}

// ---------- 3-bosqich: aylana hisobi ----------
static void cross(Car& c, int line, float time, bool forward = true) {
    const Line& ln = checkLines()[line];
    float s = forward ? 1.0f : -1.0f;
    c.prev = ln.center - ln.dir * (3 * s);
    c.pos = ln.center + ln.dir * (3 * s);
    checkLine(c, time, DT);
}

static void stage3() {
    std::printf("3-bosqich: aylana hisobi\n");
    Car c;
    for (int i = 0; i < 10; i++) {
        cross(c, 0, 0);
        cross(c, 0, 0, false);
    }
    check(c.passed == 1, "startda 10 marta oldinga-orqaga: passed = 1");

    c = Car{};
    cross(c, 0, 0, false);
    check(c.passed == 0, "chiziqni teskari kesish hisoblanmaydi");

    c = Car{};
    for (int line : {0, 1, 3, 4, 5, 6, 7, 8, 0}) cross(c, line, 0);
    check(c.passed == 2, "2-chiziq o'tkazib yuborilsa, passed 2 da qoladi");

    c = Car{};
    const Line& ln = checkLines()[0];
    c.prev = ln.center - ln.dir * 3 + ln.normal * 80;
    c.pos = ln.center + ln.dir * 3 + ln.normal * 80;
    checkLine(c, 0, DT);
    check(c.passed == 1, "yo'l chetidan 30 piksel tashqarida kessa ham hisoblanadi");
    c = Car{};
    c.prev = ln.center - ln.dir * 3 + ln.normal * 120;
    c.pos = ln.center + ln.dir * 3 + ln.normal * 120;
    checkLine(c, 0, DT);
    check(c.passed == 0, "juda uzoqdan aylanib o'tish hisoblanmaydi");

    c = Car{};
    for (int i = 0; c.finishTime < 0 && i < 100; i++) cross(c, i % LINES, (float)(i + 1));
    check(c.passed == LAPS * LINES + 1, "5 aylanadan keyin passed = 46");
    check(same(c.finishTime, 46 + DT / 2, 0.001f), "marra vaqti chiziq kesilgan lahza bilan yoziladi");
    check(same(c.bestLap, 9, 0.001f), "eng yaxshi aylana vaqti to'g'ri");

    Car a, b;
    a.passed = 5;
    b.passed = 4;
    check(isAhead(a, b) && !isAhead(b, a), "ko'proq chiziq kesgan mashina oldinda");
    b.passed = 5;
    a.pos = checkLines()[5].center - checkLines()[5].dir * 20;
    b.pos = checkLines()[5].center - checkLines()[5].dir * 60;
    check(isAhead(a, b) && !isAhead(b, a), "teng bo'lsa, navbatdagi chiziqqa yaqini oldinda");
    b.pos = a.pos;
    check(!isAhead(a, b) && !isAhead(b, a), "bir joyda bo'lsa, hech kim oldinda emas");
}

// ---------- Avtomat haydovchi: 4 va 5-bosqich testlari uchun ----------
static PlayerInput autopilot(const Car& c) {
    const auto& pts = roadPoints();
    size_t best = 0;
    for (size_t i = 0; i < pts.size(); i++)
        if (length(pts[i] - c.pos) < length(pts[best] - c.pos)) best = i;
    Vec2 to = pts[(best + 10) % pts.size()] - c.pos;
    float turn = std::remainder(std::atan2(to.y, to.x) - c.angle, 6.2831853f);
    PlayerInput in;
    in.gas = std::fabs(turn) < 0.6f || length(c.vel) < 130;
    in.left = turn < -0.06f;
    in.right = turn > 0.06f;
    in.nitro = std::fabs(turn) < 0.12f;
    return in;
}

static int countEvents(Game& g, EventType type, int& kept) {
    for (const Event& e : g.takeEvents())
        if (e.type == type) kept++;
    return kept;
}

static void run(Game& g, float seconds, PlayerInput p1 = {}, PlayerInput p2 = {}) {
    for (int i = 0; i < (int)std::lround(seconds * 60); i++) g.update(p1, p2, DT);
}

// Avtomat haydovchi, lekin 1-aylanada "V" burilishni o'tdan kesib o'tadi
struct CutResult {
    bool warned = false;    // ogohlantirish chiqdi
    float silent = 0;       // chiziqni o'tkazib, ogohlantirishsiz oldinga yurgan eng uzun vaqt
    bool cleared = false;   // orqaga qaytayotganda ogohlantirish o'chdi
};
static CutResult driveCut() {
    Game g;
    g.startRace();
    run(g, 3.1f);
    CutResult out;
    int phase = 0;    // 0 = kesishgacha, 1 = o'tda, 2 = davom etyapti, 3 = qaytyapti
    float quiet = 0;
    for (int i = 0; i < 60 * 25; i++) {
        const Car& c = g.data().cars[0];
        if (phase == 0 && c.passed == 4 && c.pos.x < 860) phase = 1;
        if (phase == 1 && c.pos.x < 450) phase = 2;
        PlayerInput in = autopilot(c);
        if (phase == 1) {
            Vec2 to = Vec2{400, 165} - c.pos;
            float turn = std::remainder(std::atan2(to.y, to.x) - c.angle, 6.2831853f);
            in = {true, false, turn < -0.06f, turn > 0.06f, false};
        }
        if (phase == 3) in = BRAKING;
        g.update(in, {}, DT);
        if (phase == 2) {
            quiet += DT;
            out.silent = std::max(out.silent, quiet);
        }
        if ((phase == 1 || phase == 2) && c.wrongWay) phase = 3;    // ogohlantirildi, orqaga qaytadi
        out.warned = out.warned || phase == 3;
        if (phase == 3 && dot(c.vel, nearestRoad(c.pos).dir) < -60 && !c.wrongWay) out.cleared = true;
    }
    return out;
}

// ---------- 4-bosqich: to'liq o'yin ----------
static void stage4() {
    std::printf("4-bosqich: to'liq o'yin\n");
    Game g;
    check(g.data().state == State::Menu, "o'yin menyudan boshlanadi");
    g.startRace();
    check(g.data().state == State::Countdown, "startRace sanoqni boshlaydi");
    Vec2 p0 = g.data().cars[0].pos, p1 = g.data().cars[1].pos;
    check(same(length(p0 - p1), 50, 0.1f), "start joylari orasi 50 piksel");
    check(p0.x < 640 && same(p0.x, 600, 1), "mashinalar start chizig'idan 40 piksel orqada");

    int beeps = 0;
    run(g, 2.9f, GAS, GAS);
    countEvents(g, EventType::CountBeep, beeps);
    check(beeps == 3, "sanoqda 3 ta signal (3, 2, 1)");
    check(g.data().cars[0].pos.x == p0.x, "sanoqda gaz bosilsa ham mashina turadi");
    g.pause();
    check(g.data().state == State::Countdown, "sanoqda pauza ishlamaydi");
    int go = 0;
    run(g, 0.2f);
    countEvents(g, EventType::Go, go);
    check(g.data().state == State::Race && go == 1, "3 soniyadan keyin poyga boshlanadi");

    run(g, 1, GAS, GAS);
    g.pause();
    float t = g.data().raceTime;
    float x = g.data().cars[0].pos.x;
    run(g, 2, GAS, GAS);
    check(g.data().state == State::Pause && g.data().raceTime == t && g.data().cars[0].pos.x == x,
          "pauzada vaqt ham, mashina ham to'xtaydi");
    g.resume();
    check(g.data().state == State::Race, "resume poygani davom ettiradi");
    g.pause();
    g.backToMenu();
    check(g.data().state == State::Menu, "pauzadan menyuga chiqish");

    // Birinchi mashina avtomat, ikkinchisi joyida turadi
    g.startRace();
    run(g, 3.1f);
    g.takeEvents();
    int laps = 0, finishes = 0;
    int steps = 0;
    float firstTimer = 0;
    while (g.data().state == State::Race && steps++ < 60 * 200) {
        g.update(autopilot(g.data().cars[0]), {}, DT);
        for (const Event& e : g.takeEvents()) {
            if (e.type == EventType::Lap && e.player == 0) laps++;
            if (e.type == EventType::Finish && e.player == 0) finishes++;
        }
        firstTimer = std::max(firstTimer, g.data().finishTimer);
    }
    const GameData& d = g.data();
    std::printf("        avtomat haydovchi vaqti: %.1f soniya, eng yaxshi aylana: %.1f\n",
                d.cars[0].finishTime, d.cars[0].bestLap);
    check(d.state == State::Result, "marradan keyin natija oynasi");
    check(d.cars[0].finishTime > 45 && d.cars[0].finishTime < 80, "5 aylana 45-80 soniya oralig'ida");
    check(laps == 4 && finishes == 1, "4 ta Lap va 1 ta Finish hodisasi");
    check(firstTimer > 14.9f && firstTimer <= 15, "ikkinchisiga 15 soniya beriladi");
    check(d.winner == 0 && d.wins[0] == 1 && d.wins[1] == 0, "birinchi o'yinchi yutdi");
    check(d.cars[1].finishTime < 0, "ikkinchisi yetib kelmadi");

    Vec2 oldGrid = p0;
    g.startRace();
    check(g.data().state == State::Result, "natija ochilgach 1.5 soniya Enter ishlamaydi");
    run(g, 1.6f);
    g.startRace();
    check(g.data().state == State::Countdown, "keyin revansh boshlanadi");
    check(length(g.data().cars[1].pos - oldGrid) < 0.1f, "revanshda start joylari almashadi");
    check(g.data().wins[0] == 1, "revanshda g'alabalar hisobi saqlanadi");
    check(g.data().cars[0].passed == 0 && g.data().raceTime == 0, "revansh noldan boshlanadi");
    run(g, 3.1f);
    g.pause();
    g.backToMenu();
    check(g.data().wins[0] == 0, "menyuga qaytganda hisob nolga tushadi");

    // Teskari yurish
    g.startRace();
    run(g, 3.1f);
    run(g, 1, BRAKING, {});
    check(!g.data().cars[0].wrongWay, "1 soniyagacha ogohlantirish chiqmaydi");
    run(g, 1.5f, BRAKING, {});
    check(g.data().cars[0].wrongWay, "teskari ketsa wrongWay yonadi");
    check(!g.data().cars[1].wrongWay, "ikkinchi mashinaga ta'sir qilmaydi");

    // Chiziqni o'tkazib yuborish: aylana jimgina yo'qolib qolmasin
    CutResult cut = driveCut();
    check(cut.warned && cut.silent < 1.5f, "chiziqni o'tkazib yuborsa, ogohlantirish 1.5 soniyada yonadi");
    check(cut.cleared, "chiziqqa qaytayotganda ogohlantirish o'chadi");
    Game clean;
    clean.startRace();
    bool warned = false;
    for (int i = 0; clean.data().state != State::Result && i < 60 * 200; i++) {
        clean.update(autopilot(clean.data().cars[0]), {}, DT);
        warned = warned || clean.data().cars[0].wrongWay;
    }
    check(!warned, "to'g'ri haydagan o'yinchiga ogohlantirish chiqmaydi");

    // Devorga urilish: 2-mashina orqada turadi, 1-mashina to'g'ri devorga boradi
    Game wall;
    wall.startRace();
    run(wall, 3.1f);
    wall.takeEvents();
    int hits = 0, own = 0;
    float strength = 0;
    for (int i = 0; i < 60 * 6; i++) {
        wall.update(GAS, {}, DT);
        for (const Event& e : wall.takeEvents())
            if (e.type == EventType::Hit) {
                hits++;
                own += e.player == 0;
                strength = std::max(strength, e.strength);
            }
    }
    check(hits > 0 && own == hits, "devorga urilganda shu o'yinchi uchun Hit keladi");
    check(strength > 0.1f && strength <= 1, "urilish kuchi 0 va 1 orasida");
    check(hits <= 3, "devorga tiralib turganda Hit takrorlanmaydi");
}

// ---------- 5-bosqich: nitro va chidamlilik ----------
static void stage5() {
    std::printf("5-bosqich: nitro va chidamlilik\n");
    Car c;
    c.nitro = 100;
    c.boosting = true;
    for (int i = 0; i < 60; i++) updateNitro(c, false, DT);
    check(same(c.nitro, 60, 0.1f), "nitro soniyasiga 40 sarflanadi");
    for (int i = 0; i < 600; i++) updateNitro(c, false, DT);
    check(c.nitro == 0, "nitro manfiy bo'lmaydi");
    c.boosting = false;
    for (int i = 0; i < 60; i++) updateNitro(c, false, DT);
    check(same(c.nitro, 6, 0.1f), "yo'lda soniyasiga 6 yig'iladi");
    for (int i = 0; i < 60; i++) updateNitro(c, true, DT);
    check(same(c.nitro, 15, 0.1f), "orqadagi o'yinchida soniyasiga 9");
    c.onRoad = false;
    for (int i = 0; i < 60; i++) updateNitro(c, true, DT);
    check(same(c.nitro, 15, 0.1f), "o'tda yig'ilmaydi");
    c.onRoad = true;
    for (int i = 0; i < 6000; i++) updateNitro(c, true, DT);
    check(c.nitro == 100, "nitro 100 dan oshmaydi");

    // Zaxira tugagandan keyin tugma bosib turilsa, nitro o'chib-yonib turmasin
    Game n;
    n.startRace();
    run(n, 3.1f);
    n.takeEvents();
    int nitroOn = 0;
    run(n, 1.2f, GAS_NITRO);
    check(n.data().cars[0].boosting, "zaxira bor paytda nitro yonib turadi");
    run(n, 0.5f, GAS_NITRO);
    check(countEvents(n, EventType::NitroOn, nitroOn) == 1, "bosib turilsa, NitroOn faqat bir marta keladi");
    check(!n.data().cars[0].boosting && n.data().cars[0].nitro > 0, "zaxira tugasa, bosib turgan bilan nitro yonmaydi");
    run(n, DT, GAS);
    run(n, DT, GAS_NITRO);
    check(countEvents(n, EventType::NitroOn, nitroOn) == 2, "tugma qo'yib yuborilib, qayta bosilsa, yana yonadi");

    // Ikki avtomat haydovchi: 6 ta poyga, har safar start joylari almashadi
    Game two;
    two.startRace();
    bool rightWinner = true, cleanResult = true;
    int wins[2] = {0, 0};
    for (int race = 0; race < 6; race++) {
        for (int i = 0; two.data().state != State::Result && i < 60 * 200; i++) {
            PlayerInput keys[2];
            for (int k = 0; k < 2; k++) {
                keys[k] = autopilot(two.data().cars[k]);
                keys[k].nitro = two.data().cars[k].passed >= LAPS * LINES;    // marrani nitro bilan kesadi
            }
            two.update(keys[0], keys[1], DT);
        }
        const GameData& r = two.data();
        int best = r.cars[0].finishTime < r.cars[1].finishTime ? 0 : 1;
        rightWinner = rightWinner && r.state == State::Result && r.winner == best && r.leader == best;
        wins[best]++;
        for (const Car& k : r.cars) cleanResult = cleanResult && !k.boosting && !k.wrongWay;
        run(two, RESULT_LOCK + 0.1f);
        two.startRace();
    }
    check(rightWinner, "ikkalasi yetib kelsa, vaqti kichigi yutadi va oldinda turadi");
    check(two.data().wins[0] == wins[0] && two.data().wins[1] == wins[1], "6 ta revanshda g'alabalar to'g'ri sanaladi");
    check(cleanResult, "natija oynasida nitro va ogohlantirish yonib qolmaydi");

    // 20 daqiqa tasodifiy tugmalar
    std::srand(1);
    Game g;
    g.startRace();
    PlayerInput in[2];
    bool inside = true, nitroOk = true, finite = true;
    for (int i = 0; i < 60 * 60 * 20; i++) {
        if (i % 20 == 0)
            for (PlayerInput& p : in) {
                p.gas = std::rand() % 10 < 8;
                p.brake = std::rand() % 10 < 2;
                p.left = std::rand() % 3 == 0;
                p.right = std::rand() % 3 == 0;
                p.nitro = std::rand() % 10 < 3;
            }
        g.update(in[0], in[1], DT);
        if (g.data().state == State::Result) g.startRace();
        for (const Car& k : g.data().cars) {
            inside = inside && k.pos.x >= 14.9f && k.pos.x <= 1265.1f && k.pos.y >= 74.9f && k.pos.y <= 705.1f;
            nitroOk = nitroOk && k.nitro >= 0 && k.nitro <= 100;
            finite = finite && std::isfinite(k.pos.x + k.pos.y + k.vel.x + k.vel.y + k.angle);
        }
        g.takeEvents();
    }
    check(inside, "20 daqiqa tasodifiy tugma: mashina chegaradan chiqmaydi");
    check(nitroOk, "nitro doim 0-100 oralig'ida");
    check(finite, "hisobda buzilgan son chiqmaydi");
}

// ---------- 7-bosqich: trassalar, havo izi, statistika, kompyuter raqib ----------
static void checkOn(const char* track, bool ok, const char* what) {
    char text[200];
    std::snprintf(text, sizeof text, "%s: %s", track, what);
    check(ok, text);
}

// Uch nuqtadan o'tgan aylana radiusi: kichik bo'lsa, burilish keskin
static float radiusAt(size_t i) {
    const auto& p = roadPoints();
    size_t n = p.size();
    Vec2 a = p[(i + n - 6) % n], b = p[i], c = p[(i + 6) % n];
    float cross = std::fabs((b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x));
    return cross < 0.001f ? 1e9f : length(b - a) * length(c - b) * length(c - a) / (2 * cross);
}

static void testTrack(int index) {
    selectTrack(index);
    const char* name = trackName(index);
    const auto& p = roadPoints();
    checkOn(name, p.size() == 288 && checkLines().size() == (size_t)LINES, "288 ta nuqta va 9 ta chiziq");

    float edge = ROAD_HALF + 6;    // yo'lning cheti bilan birga yarim eni
    bool inside = true;
    float tight = 1e9f, start = 1e9f, gap = 1e9f, total = 0;
    std::vector<float> at;
    for (size_t i = 0; i < p.size(); i++) {
        inside = inside && p[i].x > edge && p[i].x < SCREEN_W - edge && p[i].y > HUD_H + edge && p[i].y < SCREEN_H - edge;
        tight = std::min(tight, radiusAt(i));
        if (i < 12 || i > p.size() - 12) start = std::min(start, radiusAt(i));
        at.push_back(total);
        total += length(p[(i + 1) % p.size()] - p[i]);
    }
    for (size_t i = 0; i < p.size(); i++)
        for (size_t j = i + 1; j < p.size(); j++) {
            float along = std::min(at[j] - at[i], total - (at[j] - at[i]));
            if (along > 330) gap = std::min(gap, length(p[i] - p[j]));
        }
    checkOn(name, inside, "yo'l oynadan va ko'rsatkichlar yo'lagidan chiqmaydi");
    checkOn(name, tight > ROAD_HALF + 15, "burilish yo'l enidan keskin emas");
    checkOn(name, start > 250, "start deyarli to'g'ri yo'lda");
    checkOn(name, gap > 2 * edge, "yo'lning ikki qismi ustma-ust tushmaydi");
}

// Bitta mashinani kompyuter haydaydi, raqib berilgan joyda turadi
static Car botDrive(Car c, const Car& rival, float seconds) {
    BotMemory mem;
    Car other = rival;
    for (int i = 0; i < (int)(seconds * 60) && c.finishTime < 0; i++) {
        c.prev = c.pos;
        c.onRoad = nearestRoad(c.pos).distance <= ROAD_HALF;
        moveCar(c, botInput(c, other, Bot::Hard, mem, DT), DT);
        collide(c, other);
        other.vel = {0, 0};
        hitWalls(c);
        checkLine(c, i * DT, DT);
    }
    return c;
}

// Kuchli bot sekin botdan 30 nuqta orqada boshlaydi. 12 soniyada o'tib ketsa, true
static bool botPasses(int from, int& crashes) {
    const auto& p = roadPoints();
    Car c[2];
    BotMemory mem[2];
    for (int i = 0; i < 2; i++) {
        int at = (from + i * 30) % 288;
        Vec2 d = p[(at + 1) % 288] - p[at];
        c[i].pos = p[at];
        c[i].angle = std::atan2(d.y, d.x);
        c[i].passed = at / 32 + 1;
    }
    for (int step = 0; step < 60 * 12; step++) {
        PlayerInput in[2] = {botInput(c[0], c[1], Bot::Hard, mem[0], DT), botInput(c[1], c[0], Bot::Easy, mem[1], DT)};
        for (int i = 0; i < 2; i++) {
            c[i].prev = c[i].pos;
            c[i].onRoad = nearestRoad(c[i].pos).distance <= ROAD_HALF;
            moveCar(c[i], in[i], DT);
        }
        if (collide(c[0], c[1]) > 40) crashes++;
        for (Car& k : c) {
            hitWalls(k);
            checkLine(k, step * DT, DT);
        }
        Vec2 gap = c[0].pos - c[1].pos;
        if (length(gap) < 200 && dot(gap, nearestRoad(c[1].pos).dir) > 40) return true;
    }
    return false;
}

static void stage7() {
    std::printf("7-bosqich: trassalar, havo izi, statistika, kompyuter raqib\n");
    check(trackCount() == 3, "3 ta trassa bor");
    for (int i = 0; i < trackCount(); i++) testTrack(i);
    selectTrack(-5);
    check(currentTrack() == 0, "manfiy raqam birinchi trassani tanlaydi");
    selectTrack(99);
    check(currentTrack() == trackCount() - 1, "juda katta raqam oxirgi trassani tanlaydi");
    selectTrack(0);

    // Havo izi
    Car back, front;
    back.pos = {400, 300};
    front.pos = {470, 300};
    back.vel = front.vel = {300, 0};
    check(inDraft(back, front) && !inDraft(front, back), "havo izi faqat orqadagi mashinaga ta'sir qiladi");
    front.pos = {470, 330};
    check(!inDraft(back, front), "yonma-yon yo'lakda havo izi yo'q");
    front.pos = {600, 300};
    check(!inDraft(back, front), "uzoqdagi raqibdan havo izi yo'q");
    front.pos = {470, 300};
    front.vel = {-300, 0};
    check(!inDraft(back, front), "qarshi kelayotgan raqibdan havo izi yo'q");
    front.vel = {100, 0};
    check(!inDraft(back, front), "sekin ketayotgan raqibdan havo izi yo'q");
    front.vel = {300, 0};
    back.onRoad = false;
    check(!inDraft(back, front), "o'tda havo izi yo'q");
    Car draft;
    draft.drafting = true;
    check(same(drive(draft, GAS, 6).vel.x, 392, 1), "havo izida tezlik 350 o'rniga 392");

    // Statistika
    Game g;
    g.startRace();
    for (int i = 0; g.data().state != State::Result && i < 60 * 200; i++) g.update(autopilot(g.data().cars[0]), {}, DT);
    Car done = g.data().cars[0];
    float sum = 0, best = NO_TIME;
    for (float t : done.lapTimes) {
        sum += t;
        best = std::min(best, t);
    }
    check(best > 5 && same(best, done.bestLap, 0.001f), "hamma aylana vaqti yozilgan, eng kichigi bestLap ga teng");
    check(done.finishTime > sum && done.finishTime - sum < 1.5f, "aylanalar yig'indisi poyga vaqtiga mos");
    check(done.topSpeed > 300 && done.topSpeed < 530, "eng katta tezlik yozilgan");
    check(g.data().cars[1].lapTimes[0] == 0, "aylanani tugatmagan mashinada aylana vaqti 0");
    run(g, RESULT_LOCK + 0.1f);
    g.startRace();
    check(g.data().cars[0].topSpeed == 0 && g.data().cars[0].lapTimes[0] == 0, "revanshda statistika tozalanadi");

    // Sozlamalar faqat menyuda o'zgaradi
    g.setBot(Bot::Hard);
    g.setTrack(1);
    check(g.data().bot == Bot::Off && g.data().track == 0 && currentTrack() == 0, "poyga paytida trassa va raqib o'zgarmaydi");

    // Kompyuter raqib: har trassada, har darajada
    for (int track = 0; track < trackCount(); track++) {
        float times[3] = {0, 0, 0}, grass = 0;
        for (int level = 0; level < 3; level++) {
            Game b;
            b.setTrack(track);
            b.setBot((Bot)(level + 1));
            b.startRace();
            PlayerInput wrong = {false, true, true, false, false};    // 2-o'yinchi tugmalari e'tiborga olinmaydi
            for (int i = 0; b.data().state != State::Result && i < 60 * 200; i++) {
                b.update({}, wrong, DT);
                if (!b.data().cars[1].onRoad && b.data().cars[1].finishTime < 0) grass += DT;
            }
            times[level] = b.data().winner == 1 ? b.data().cars[1].finishTime : 999;
        }
        std::printf("        %s: oson %.1f, o'rta %.1f, qiyin %.1f soniya\n", trackName(track), times[0], times[1], times[2]);
        checkOn(trackName(track), times[0] < 90 && times[0] > times[1] + 5 && times[1] > times[2] + 2,
                "bot marraga yetadi, qiyin daraja tezroq");
        checkOn(trackName(track), grass < 1, "bot o'tga chiqib ketmaydi");
    }

    // Qiyin holatlar: bot o'zi qutulib chiqib, aylanani davom ettiradi
    selectTrack(0);
    Car far;
    far.pos = {640, 250};
    Car c;
    c.pos = {1262, 340};
    c.passed = 3;
    check(botDrive(c, far, 10).passed >= 6, "devorga qadalgan bot qutulib chiqadi");
    c = Car{};
    c.pos = checkLines()[3].center + checkLines()[3].dir * 60 + checkLines()[3].normal * -10;
    c.angle = std::atan2(checkLines()[3].dir.y, checkLines()[3].dir.x);
    c.passed = 3;
    // Qaytmasa, chiziqqa butun aylanadan keyin, 9 soniyada yetadi
    check(botDrive(c, far, 6).passed >= 4, "chiziqni o'tkazib yuborgan bot qaytib, uni kesadi");

    // Kuchli bot sekin raqibni quvib o'tadi: 3 ta trassada 9 tadan joydan boshlab
    int passes = 0, crashes = 0;
    for (int start = 0; start < 27; start++) {
        selectTrack(start / 9);
        passes += botPasses(start % 9 * 32 + 8, crashes);
    }
    std::printf("        quvib o'tish: 27 tadan %d ta, kuchli urilish %d ta\n", passes, crashes);
    check(passes >= 26, "kuchli bot sekin raqibni 12 soniyada quvib o'tadi");
    check(crashes <= 18, "quvib o'tayotganda raqibga kam uriladi");

    // Betartib raqib bilan 20 ta poyga: bot hech qachon butunlay tiqilib qolmaydi
    std::srand(2);
    bool alive = true, legal = true;
    for (int race = 0; race < 20; race++) {
        Game b;
        b.setTrack(race % trackCount());
        b.setBot((Bot)(race % 3 + 1));
        b.startRace();
        run(b, 3.1f);
        PlayerInput in;
        int last = 0;
        float idle = 0;
        while (b.data().state == State::Race && b.data().cars[1].finishTime < 0 && idle < 20) {
            if (std::rand() % 20 == 0) in = {std::rand() % 10 < 8, std::rand() % 10 < 2, std::rand() % 3 == 0, std::rand() % 3 == 0, std::rand() % 10 < 3};
            b.update(in, {}, DT);
            const Car& k = b.data().cars[1];
            idle = k.passed == last ? idle + DT : 0;
            last = k.passed;
            legal = legal && k.nitro >= 0 && k.topSpeed < 535 && std::isfinite(k.pos.x + k.vel.x + k.angle);
        }
        alive = alive && idle < 20;
    }
    check(alive, "betartib raqib bilan 20 ta poyga: bot tiqilib qolmaydi");
    check(legal, "bot tezlik va nitro chegarasidan chiqmaydi");
    selectTrack(0);
}

int main(int argc, char** argv) {
    int last = argc > 1 ? std::atoi(argv[1]) : 7;
    int first = argc > 2 ? std::atoi(argv[2]) : 1;
    void (*const stages[])() = {nullptr, stage1, stage2, stage3, stage4, stage5, nullptr, stage7};
    for (int i = std::max(first, 1); i <= std::min(last, 7); i++)
        if (stages[i]) stages[i]();
    std::printf("\nJami %d ta test, xato: %d ta\n", total, failed);
    return failed ? 1 : 0;
}
