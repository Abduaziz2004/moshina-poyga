#pragma once
// KELISHUV FAYLI. Trassa haqidagi hamma ma'lumot shu yerdan olinadi.
#include <vector>
#include "types.h"

// Trassani tanlash. Front end buni to'g'ridan-to'g'ri emas, game.setTrack() orqali qiladi.
// Tanlangandan keyin quyidagi hamma funksiya shu trassani beradi.
int trackCount();
int currentTrack();
const char* trackName(int index);
void selectTrack(int index);    // chegaradan chiqsa, eng yaqin trassa tanlanadi

// Yo'lning o'rta chizig'i: 288 ta nuqta, yopiq (oxirgisi birinchisiga ulanadi).
const std::vector<Vec2>& roadPoints();

// 9 ta nazorat chizig'i. 0-chiziq start va marra.
const std::vector<Line>& checkLines();

// Berilgan nuqtaga eng yaqin yo'l bo'lagi.
struct RoadHit {
    float distance = 0;    // yo'l o'rtasigacha masofa, piksel
    Vec2 dir;              // shu joyda yo'l yo'nalishi, uzunligi 1
    int index = 0;         // roadPoints() dagi qaysi nuqtadan boshlangan bo'lak
};
RoadHit nearestRoad(Vec2 p);
