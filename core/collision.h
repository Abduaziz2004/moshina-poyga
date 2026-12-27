#pragma once
#include "types.h"

// 2-bosqich: ikki mashina to'qnashuvi.
// Qaytaradi: yaqinlashish tezligi (piksel/soniya), to'qnashmagan bo'lsa 0.
float collide(Car& a, Car& b);

// 2-bosqich: ekran chetidagi devor.
// Qaytaradi: devorga urilish tezligi (piksel/soniya), tegmagan bo'lsa 0.
float hitWalls(Car& c);
