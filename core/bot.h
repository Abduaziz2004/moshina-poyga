#pragma once
#include "types.h"

// Kompyuter raqibning bir qadamdan keyingisiga eslab qoladigan narsasi.
struct BotMemory {
    float stuck = 0;      // necha soniyadan beri tiqilib turibdi
    float reverse = 0;    // yana necha soniya orqaga yuradi
    float passLane = 0;   // raqibni shu yo'lakdan quvib o'tyapti, 0 = o'tmayapti
};

// Kompyuter raqib qaysi tugmalarni bosadi. U ham odam kabi faqat PlayerInput beradi:
// tezligi, nitrosi va to'qnashuvi o'yinchiniki bilan bir xil, yashirin yordam yo'q.
PlayerInput botInput(const Car& me, const Car& rival, Bot level, BotMemory& mem, float dt);
