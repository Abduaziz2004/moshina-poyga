#include "collision.h"
#include <algorithm>
#include <cmath>

// ---------- Sozlamalar ----------
const float BOUNCE = 0.4f;         // mashinalar bir-biridan qaytish kuchi
const float WALL_BOUNCE = 0.3f;    // devordan qaytish kuchi

float collide(Car& a, Car& b) {
    Vec2 d = b.pos - a.pos;
    float dist = length(d);
    if (dist >= 2 * CAR_R) return 0;
    Vec2 n = dist > 0.001f ? d * (1 / dist) : Vec2{1, 0};    // bitta nuqtada bo'lsa, nolga bo'linmasin

    float push = (2 * CAR_R - dist) / 2;     // ustma-ust tushgan qismini ajratish
    a.pos = a.pos - n * push;
    b.pos = b.pos + n * push;

    float vn = dot(b.vel - a.vel, n);        // manfiy bo'lsa, yaqinlashyapti
    if (vn >= 0) return 0;
    float j = -(1 + BOUNCE) * vn / 2;
    a.vel = a.vel - n * j;
    b.vel = b.vel + n * j;
    return -vn;
}

// Bitta o'q bo'yicha: chegaradan chiqqan bo'lsa, qaytarib, tezlikni ichkariga qaratadi
static float hitWall(float& pos, float& vel, float low, float high) {
    if (pos >= low && pos <= high) return 0;
    float speed = std::fabs(vel), inward = pos < low ? 1.0f : -1.0f;
    pos = pos < low ? low : high;
    vel = inward * speed * WALL_BOUNCE;
    return speed;
}

float hitWalls(Car& c) {
    float x = hitWall(c.pos.x, c.vel.x, CAR_R, SCREEN_W - CAR_R);
    float y = hitWall(c.pos.y, c.vel.y, HUD_H + CAR_R, SCREEN_H - CAR_R);
    return std::max(x, y);
}
