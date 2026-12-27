// SOXTA MANTIQ. Faqat SoxtaPoyga dasturida ishlatiladi, haqiqiy o'yinga kirmaydi.
// Front end dasturchi back end tayyor bo'lishini kutmasdan chizish, ko'rsatkich,
// menyu va ovozlarni shu yerda sinaydi.
//
// Mashinalar tugmalarga bo'ysunmaydi, trassa bo'ylab o'zi yuradi (poyga 25 soniyacha).
//   3.5-5 soniya    1-o'yinchi nitro yoqadi (har 5 soniyada takrorlanadi)
//   6-8 soniya      2-o'yinchida "teskari yo'nalish" belgisi yonadi
//   10-12 soniya    2-o'yinchi o'tda (navbatdagi chiziqqa strelka ko'rinishi kerak)
//   har 7 soniyada  urilish ovozi uchun Hit hodisasi
//   Har ikkinchi poygada 2-o'yinchi yo'lda to'xtab qoladi ("yetib kelmadi")
#include <algorithm>
#include <cmath>
#include "../core/game.h"
#include "../core/track.h"

static const float SPEED[2] = {58, 56};    // soniyasiga necha yo'l nuqtasi
static float place[2];                     // mashina yo'lning nechanchi nuqtasida
static int raceCount = 0;
static float hitTimer = 0;

static void putCar(Car& c, int i) {
    const auto& pts = roadPoints();
    int n = (int)pts.size();
    float cell = std::floor(place[i]);
    int k = ((int)cell % n + n) % n;
    Vec2 a = pts[k];
    Vec2 ab = pts[(k + 1) % n] - a;
    Vec2 dir = ab * (1 / length(ab));
    Vec2 side = Vec2{-dir.y, dir.x} * (i == 0 ? -25.0f : 25.0f);
    c.prev = c.pos;
    c.pos = a + ab * (place[i] - cell) + side;
    c.angle = std::atan2(dir.y, dir.x);
    c.vel = dir * (c.boosting ? 460.0f : 330.0f);
}

void Game::placeCars() {
    for (int i = 0; i < 2; i++) {
        d.cars[i] = Car{};
        place[i] = -4;
        putCar(d.cars[i], i);
        d.cars[i].vel = {0, 0};
    }
}

void Game::startRace() {
    if (d.state != State::Menu && d.state != State::Result) return;
    if (d.state == State::Result && d.resultTime < RESULT_LOCK) return;
    placeCars();
    raceCount++;
    hitTimer = 0;
    d.countdown = 3;
    d.raceTime = d.finishTimer = 0;
    d.leader = d.winner = -1;
    d.state = State::Countdown;
    events.push_back({EventType::CountBeep, -1, 0});
}

void Game::pause() {
    if (d.state == State::Race) d.state = State::Pause;
}

void Game::resume() {
    if (d.state == State::Pause) d.state = State::Race;
}

void Game::backToMenu() {
    if (d.state != State::Pause && d.state != State::Result) return;
    d.wins[0] = d.wins[1] = 0;
    d.state = State::Menu;
}

std::vector<Event> Game::takeEvents() {
    std::vector<Event> out;
    out.swap(events);
    return out;
}

void Game::updateCountdown(float dt) {
    float before = std::ceil(d.countdown);
    d.countdown = std::max(0.0f, d.countdown - dt);
    if (d.countdown == 0) {
        d.state = State::Race;
        events.push_back({EventType::Go, -1, 0});
    } else if (std::ceil(d.countdown) < before) {
        events.push_back({EventType::CountBeep, -1, 0});
    }
}

void Game::updateRace(PlayerInput, PlayerInput, float dt) {
    float t = d.raceTime;
    d.leader = place[0] == place[1] ? -1 : place[0] > place[1] ? 0 : 1;

    for (int i = 0; i < 2; i++) {
        Car& c = d.cars[i];
        if (c.finishTime >= 0) {
            c.vel = {0, 0};
            continue;
        }
        bool stopped = i == 1 && raceCount % 2 == 0 && t > 14;
        bool was = c.boosting;
        c.boosting = i == 0 && std::fmod(t, 5.0f) > 3.5f;
        if (c.boosting && !was) events.push_back({EventType::NitroOn, i, 0});
        c.nitro = 50 + 50 * std::sin(t + i);
        c.wrongWay = i == 1 && t > 6 && t < 8;
        c.onRoad = !(i == 1 && t > 10 && t < 12);

        if (!stopped) place[i] += SPEED[i] * dt;
        putCar(c, i);
        if (stopped) c.vel = {0, 0};

        int passed = place[i] < 0 ? 0 : (int)(place[i] / 32) + 1;
        if (passed == c.passed) continue;
        c.passed = passed;
        if ((passed - 1) % LINES != 0) continue;
        if (passed > 1) c.bestLap = std::min(c.bestLap, t - c.lapStart);
        c.lapStart = t;
        if (passed == LAPS * LINES + 1) {
            c.finishTime = t;
            c.boosting = false;
            events.push_back({EventType::Finish, i, 0});
        } else if (passed > 1) {
            events.push_back({EventType::Lap, i, 0});
        }
    }

    hitTimer += dt;
    if (hitTimer > 7) {
        hitTimer = 0;
        events.push_back({EventType::Hit, -1, 0.7f});
    }

    d.raceTime += dt;

    bool done0 = d.cars[0].finishTime >= 0, done1 = d.cars[1].finishTime >= 0;
    if (done0 || done1) d.finishTimer = d.finishTimer == 0 ? 6 : d.finishTimer - dt;
    if ((done0 && done1) || ((done0 || done1) && d.finishTimer <= 0)) finishRace();
}

void Game::finishRace() {
    d.winner = d.cars[0].finishTime >= 0 ? 0 : 1;
    d.wins[d.winner]++;
    d.finishTimer = 0;
    d.resultTime = 0;
    d.state = State::Result;
}

void Game::update(PlayerInput p1, PlayerInput p2, float dt) {
    if (d.state == State::Countdown) updateCountdown(dt);
    else if (d.state == State::Race) updateRace(p1, p2, dt);
    else if (d.state == State::Result) d.resultTime += dt;
}
