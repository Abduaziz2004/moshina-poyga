#include "collision.h"
#include <cmath>

// ---------- Sozlamalar ----------
const float BOUNCE = 0.4f;         // mashinalar bir-biridan qaytish kuchi
const float WALL_BOUNCE = 0.3f;    // devordan qaytish kuchi

float collide(Car& a, Car& b) {
    // TODO (2-bosqich): ustma-ust tushgan mashinalarni ajratish va tezligini almashtirish.
    // Kod va izoh: BACKEND.md, "2.1. collide"
    (void)a, (void)b;
    return 0;
}

void hitWalls(Car& c) {
    // TODO (2-bosqich): mashina ekrandan chiqib ketmasin.
    // Qadamlar: BACKEND.md, "2.2. hitWalls"
    (void)c;
}
