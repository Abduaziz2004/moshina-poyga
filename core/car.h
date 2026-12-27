#pragma once
#include "types.h"

void moveCar(Car& c, PlayerInput in, float dt);      // 1-bosqich: harakat
void checkLine(Car& c, float raceTime, float dt);    // 3-bosqich: aylana hisobi
bool isAhead(const Car& a, const Car& b);            // 3-bosqich: a oldindami
void updateNitro(Car& c, bool behind, float dt);     // 5-bosqich: nitro zaxirasi
bool inDraft(const Car& c, const Car& rival);        // 7-bosqich: c raqibning havo izidami
