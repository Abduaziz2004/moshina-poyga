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
    }

    // 4. Qarshilik va yon sirpanish
    vf += (acc - (c.onRoad ? DRAG : DRAG_GRASS) * vf) * dt;
    vr *= std::exp(-(c.onRoad ? GRIP : GRIP_GRASS) * dt);

    // 5. Yangi tezlik va joy
    c.vel = f * vf + r * vr;
    c.pos = c.pos + c.vel * dt;
}

void checkLine(Car& c, float raceTime, float dt) {
    // TODO (3-bosqich): navbatdagi nazorat chizig'i kesildimi?
    // Kod va izoh: BACKEND.md, "3.1. checkLine"
    (void)c, (void)raceTime, (void)dt;
}

bool isAhead(const Car& a, const Car& b) {
    // TODO (3-bosqich): a mashina b dan oldindami?
    // Qadamlar: BACKEND.md, "3.2. isAhead"
    (void)a, (void)b;
    return false;
}

void updateNitro(Car& c, bool behind, float dt) {
    // TODO (5-bosqich): nitro zaxirasini kamaytirish yoki to'ldirish.
    // Qadamlar: BACKEND.md, "5.1. updateNitro"
    (void)c, (void)behind, (void)dt;
}
