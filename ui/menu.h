#pragma once
#include "../core/types.h"
#include "save.h"

void drawMenu(const Record& record);                                          // 4-bosqich
void drawCountdown(const GameData& d);                                        // 4-bosqich: 3-2-1 va START
void drawPause();                                                             // 4-bosqich
void drawResult(const GameData& d, const Record& record, bool newRecord);     // 4-bosqich
