#include "game.h"
#include <algorithm>
#include <cmath>
#include "car.h"
#include "collision.h"
#include "track.h"

const float FINISH_WAIT = 15;    // birinchi marradan keyin ikkinchisiga beriladigan vaqt, soniya

// ---------- Holatlar orasida o'tish ----------
void Game::startRace() {
    // TODO (4-bosqich): sanoq va holat tekshiruvi. BACKEND.md, "4.1"
    placeCars();
    d.raceTime = 0;
    d.state = State::Race;
}

void Game::pause() {
    // TODO (4-bosqich): BACKEND.md, "4.1. Holatlar orasida o'tish"
}

void Game::resume() {
    // TODO (4-bosqich): BACKEND.md, "4.1. Holatlar orasida o'tish"
}

void Game::backToMenu() {
    // TODO (4-bosqich): BACKEND.md, "4.1. Holatlar orasida o'tish"
}

// ---------- Har qadamdagi hisob ----------
void Game::update(PlayerInput p1, PlayerInput p2, float dt) {
    // TODO (4-bosqich): har holat o'z funksiyasini chaqiradi. BACKEND.md, "4.2"
    if (d.state == State::Race) updateRace(p1, p2, dt);
}

void Game::placeCars() {
    const Line& start = checkLines()[0];
    for (int i = 0; i < 2; i++) {
        float side = (i == 0) != swapGrid ? -1.0f : 1.0f;
        Car c;
        c.pos = start.center - start.dir * 40 + start.normal * (25 * side);
        c.prev = c.pos;
        c.angle = std::atan2(start.dir.y, start.dir.x);
        d.cars[i] = c;
        wrongTime[i] = 0;
    }
}

void Game::updateCountdown(float dt) {
    // TODO (4-bosqich): 3-2-1. BACKEND.md, "4.3. updateCountdown"
    (void)dt;
}

void Game::updateRace(PlayerInput p1, PlayerInput p2, float dt) {
    // To'liq tartib: BACKEND.md, "Poyga qadamining to'liq tartibi"
    PlayerInput inputs[2] = {p1, p2};
    d.leader = isAhead(d.cars[0], d.cars[1]) ? 0 : isAhead(d.cars[1], d.cars[0]) ? 1 : -1;

    // Avval ikkalasi uchun yoziladi, keyin ikkalasi harakatlanadi: hech kim ustunlik olmaydi
    for (int i = 0; i < 2; i++) {
        Car& c = d.cars[i];
        c.prev = c.pos;
        c.onRoad = nearestRoad(c.pos).distance <= ROAD_HALF;
    }
    for (int i = 0; i < 2; i++) moveCar(d.cars[i], inputs[i], dt);

    float speed = collide(d.cars[0], d.cars[1]);
    if (speed > 40) events.push_back({EventType::Hit, -1, std::min(1.0f, speed / 400)});
    hitWalls(d.cars[0]);
    hitWalls(d.cars[1]);

    // To'qnashuv va devordan keyin: turtilib chiziqdan o'tgan mashina ham hisobga olinadi
    for (int i = 0; i < 2; i++) {
        Car& c = d.cars[i];
        if (c.finishTime >= 0) continue;
        int before = c.passed;
        checkLine(c, d.raceTime, dt);
        if (c.finishTime >= 0) events.push_back({EventType::Finish, i, 0});
        else if (c.passed != before && c.passed > 1 && (c.passed - 1) % LINES == 0)
            events.push_back({EventType::Lap, i, 0});
    }

    // Teskari yo'nalish: ogohlantirish 1 soniyadan keyin yonadi
    for (int i = 0; i < 2; i++) {
        Car& c = d.cars[i];
        bool wrong = c.finishTime < 0 && dot(c.vel, nearestRoad(c.pos).dir) < -50;
        wrongTime[i] = wrong ? wrongTime[i] + dt : 0;
        c.wrongWay = wrongTime[i] > 1;
    }

    d.raceTime += dt;
}

void Game::finishRace() {
    // TODO (4-bosqich): g'olibni aniqlash va natija holatiga o'tish. BACKEND.md, "4.5. finishRace"
}

// ---------- TAYYOR ----------
std::vector<Event> Game::takeEvents() {
    std::vector<Event> out;
    out.swap(events);
    return out;
}
