#pragma once
#include "raylib.h"
#include "../core/types.h"

// Ikkala o'yinchining rangi: hamma oynada bir xil bo'lsin
const Color PLAYER_COLOR[2] = {{222, 55, 50, 255}, {45, 115, 225, 255}};

void drawTrack();                                   // 1-bosqich: o't, yo'l, start chizig'i
void drawCars(const GameData& d);                   // 1 va 2-bosqich
void updateSkids(const GameData& d, float dt);      // 5-bosqich: sirpanish izlari
void drawSkids();                                   // 5-bosqich
