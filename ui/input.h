#pragma once
#include "../core/game.h"

PlayerInput readKeys(int player);    // 1 va 2-bosqich: 0 = WASD + Space, 1 = strelkalar + Enter
void handleMenuKeys(Game& game);     // 1 va 4-bosqich: Enter, Esc, M
