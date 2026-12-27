#include "game.h"
#include <algorithm>
#include <cmath>
#include "car.h"
#include "collision.h"
#include "track.h"

const float FINISH_WAIT = 15;    // birinchi marradan keyin ikkinchisiga beriladigan vaqt, soniya

// ---------- Holatlar orasida o'tish ----------
void Game::startRace() {
    if (d.state != State::Menu && d.state != State::Result) return;
    // Nitro uchun bosilgan Enter revanshni tasodifan boshlab yubormasin
    if (d.state == State::Result && d.resultTime < RESULT_LOCK) return;
    selectTrack(d.track);
    placeCars();
    d.countdown = 3;
    d.raceTime = 0;
    d.finishTimer = 0;
    d.leader = -1;
    d.winner = -1;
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
    swapGrid = false;
    d.state = State::Menu;
}

// Navbatdagi chiziq orqada qoldimi. O'tdan kesib o'tgan o'yinchi uni o'tkazib yuboradi va
// qaytib kesmaguncha aylanasi sanalmaydi. "Orqada" = orqaga yurish oldinga yurishdan yaqinroq
static bool missedLine(const Car& c, int here) {
    int n = (int)roadPoints().size();
    int left = (c.passed % LINES * (n / LINES) - here + n) % n;    // chiziqqacha nechta nuqta
    return left > n / 2;
}

// ---------- Har qadamdagi hisob ----------
void Game::update(PlayerInput p1, PlayerInput p2, float dt) {
    switch (d.state) {
        case State::Countdown: updateCountdown(dt); break;
        case State::Race: updateRace(p1, p2, dt); break;
        case State::Result: d.resultTime += dt; break;
        case State::Menu:
        case State::Pause: break;
    }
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
        nitroEmpty[i] = false;
    }
    botMemory = {};
}

void Game::updateCountdown(float dt) {
    float before = std::ceil(d.countdown);
    d.countdown -= dt;
    if (d.countdown <= 0) {
        d.countdown = 0;
        d.state = State::Race;
        events.push_back({EventType::Go, -1, 0});
    } else if (std::ceil(d.countdown) < before) {    // 3 dan 2 ga yoki 2 dan 1 ga tushdi
        events.push_back({EventType::CountBeep, -1, 0});
    }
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
    if (d.bot != Bot::Off) inputs[1] = botInput(d.cars[1], d.cars[0], d.bot, botMemory, dt);

    // Havo izi ham ikkalasi harakatlanmasdan oldin aniqlanadi. Marradan keyin u yo'q
    bool racing = d.cars[0].finishTime < 0 && d.cars[1].finishTime < 0;
    for (int i = 0; i < 2; i++) d.cars[i].drafting = racing && inDraft(d.cars[i], d.cars[1 - i]);

    for (int i = 0; i < 2; i++) {
        Car& c = d.cars[i];
        bool was = c.boosting;
        // Marraga yetgan mashina tugmalarga bo'ysunmaydi va sekin to'xtaydi
        PlayerInput in = c.finishTime >= 0 ? PlayerInput{} : inputs[i];
        // Zaxira tugasa, tugma qo'yib yuborilmaguncha nitro qayta yonmaydi. Aks holda u har
        // ikkinchi qadamda o'chib-yonib, bo'sh zaxira bilan ham mashinani tezlatib turadi
        if (!in.nitro) nitroEmpty[i] = false;
        if (nitroEmpty[i]) in.nitro = false;
        moveCar(c, in, dt);
        updateNitro(c, d.leader == 1 - i, dt);
        if (c.nitro <= 0) nitroEmpty[i] = true;
        if (c.boosting && !was) events.push_back({EventType::NitroOn, i, 0});
    }

    // Marradan keyin to'xtagan mashina yo'lni to'sib qo'ymasin
    if (racing) {
        float speed = collide(d.cars[0], d.cars[1]);
        if (speed > 40) events.push_back({EventType::Hit, -1, std::min(1.0f, speed / 400)});
    }
    for (int i = 0; i < 2; i++) {
        float speed = hitWalls(d.cars[i]);
        if (speed > 40) events.push_back({EventType::Hit, i, std::min(1.0f, speed / 400)});
    }

    // To'qnashuv va devordan keyin: turtilib chiziqdan o'tgan mashina ham hisobga olinadi
    for (int i = 0; i < 2; i++) {
        Car& c = d.cars[i];
        if (c.finishTime >= 0) continue;
        c.topSpeed = std::max(c.topSpeed, length(c.vel));
        int before = c.passed;
        checkLine(c, d.raceTime, dt);
        if (c.finishTime >= 0) events.push_back({EventType::Finish, i, 0});
        else if (c.passed != before && c.passed > 1 && (c.passed - 1) % LINES == 0)
            events.push_back({EventType::Lap, i, 0});
    }

    // Teskari yo'nalish: ogohlantirish 1 soniyadan keyin yonadi
    for (int i = 0; i < 2; i++) {
        Car& c = d.cars[i];
        RoadHit road = nearestRoad(c.pos);
        float along = dot(c.vel, road.dir);
        if (missedLine(c, road.index)) along = -along;    // endi to'g'ri yo'l orqada qolgan chiziqqa
        bool wrong = c.finishTime < 0 && along < -50;
        wrongTime[i] = wrong ? wrongTime[i] + dt : 0;
        c.wrongWay = wrongTime[i] > 1;
    }

    d.raceTime += dt;

    // Poyga tugadimi: ikkalasi yetib keldi yoki ikkinchisining vaqti tugadi
    bool done0 = d.cars[0].finishTime >= 0, done1 = d.cars[1].finishTime >= 0;
    if (done0 && done1) {
        finishRace();
    } else if (done0 || done1) {
        if (d.finishTimer == 0) d.finishTimer = FINISH_WAIT;
        else d.finishTimer -= dt;
        if (d.finishTimer <= 0) finishRace();
    }
}

void Game::finishRace() {
    float t0 = d.cars[0].finishTime, t1 = d.cars[1].finishTime;
    if (t1 < 0) d.winner = 0;
    else if (t0 < 0) d.winner = 1;
    else if (std::fabs(t0 - t1) < 0.001f) d.winner = -1;    // durang
    else d.winner = t0 < t1 ? 0 : 1;

    if (d.winner >= 0) d.wins[d.winner]++;
    d.leader = d.winner;
    for (Car& c : d.cars) c.boosting = c.wrongWay = c.drafting = false;    // natija oynasida yonib qolmasin
    d.finishTimer = 0;
    d.resultTime = 0;
    swapGrid = !swapGrid;    // keyingi poygada start joylari almashadi
    d.state = State::Result;
}

std::vector<Event> Game::takeEvents() {
    std::vector<Event> out;
    out.swap(events);
    return out;
}
