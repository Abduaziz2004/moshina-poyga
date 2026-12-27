#include "car.h"
#include <algorithm>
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
    // TODO (1-bosqich): burilish, gaz, tormoz, sirpanish va yangi joy.
    // Kod va izoh: BACKEND.md, "1.2. moveCar"
    (void)c, (void)in, (void)dt;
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
