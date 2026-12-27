#include "input.h"
#include "raylib.h"

PlayerInput readKeys(int player) {
    // 1-bosqich: 0 = WASD + Space. TODO (2-bosqich): 1 = strelkalar + Enter.
    PlayerInput in;
    if (player == 0) {
        in.gas = IsKeyDown(KEY_W);
        in.brake = IsKeyDown(KEY_S);
        in.left = IsKeyDown(KEY_A);
        in.right = IsKeyDown(KEY_D);
        in.nitro = IsKeyDown(KEY_SPACE);
    }
    return in;
}

void handleMenuKeys(Game& game) {
    // 1-bosqich: menyuda Enter poygani boshlaydi.
    // TODO (4-bosqich): Esc, M va revansh. FRONTEND.md, "4.1. handleMenuKeys"
    if (game.data().state == State::Menu && IsKeyPressed(KEY_ENTER)) game.startRace();
}
