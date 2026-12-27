// Back end testlari. Oyna ochilmaydi, faqat hisob tekshiriladi.
//   ./build/test_core 1    faqat 1-bosqich
//   ./build/test_core 3    1, 2 va 3-bosqich
//   ./build/test_core      hammasi
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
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

int main(int argc, char** argv) {
    int stage = argc > 1 ? std::atoi(argv[1]) : 5;
    if (stage >= 1) stage1();
    if (stage >= 2) stage2();
    if (stage >= 3) stage3();
    if (stage >= 4) stage4();
    if (stage >= 5) stage5();
    std::printf("\nJami %d ta test, xato: %d ta\n", total, failed);
    return failed ? 1 : 0;
}
