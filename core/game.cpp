#include "game.h"
#include <algorithm>
#include <cmath>
#include "car.h"
#include "collision.h"
#include "track.h"

const float FINISH_WAIT = 15;    // birinchi marradan keyin ikkinchisiga beriladigan vaqt, soniya

// ---------- Holatlar orasida o'tish ----------
void Game::startRace() {
    // TODO (1-bosqich): mashinalarni startga qo'yib, poygani boshlang.
    // 4-bosqichda sanoq qo'shiladi. BACKEND.md, "1.3" va "4.1"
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
    // TODO (1-bosqich): faqat harakat. BACKEND.md, "1.3"
    // TODO (4-bosqich): har holat o'z funksiyasini chaqiradi. BACKEND.md, "4.2"
    (void)p1, (void)p2, (void)dt;
}

void Game::placeCars() {
    // TODO (1-bosqich): ikkala mashinani start chizig'i orqasiga qo'yish
}

void Game::updateCountdown(float dt) {
    // TODO (4-bosqich): 3-2-1. BACKEND.md, "4.3. updateCountdown"
    (void)dt;
}

void Game::updateRace(PlayerInput p1, PlayerInput p2, float dt) {
    // TODO (1-bosqichdan 5-bosqichgacha): poygadagi bitta qadam.
    // To'liq tartib: BACKEND.md, "Poyga qadamining to'liq tartibi"
    (void)p1, (void)p2, (void)dt;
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
