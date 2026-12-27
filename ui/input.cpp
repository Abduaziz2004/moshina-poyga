#include "input.h"
#include "raylib.h"

PlayerInput readKeys(int player) {
    // 0 = WASD + Space, 1 = strelkalar + Enter
    PlayerInput in;
    if (player == 0) {
        in.gas = IsKeyDown(KEY_W);
        in.brake = IsKeyDown(KEY_S);
        in.left = IsKeyDown(KEY_A);
        in.right = IsKeyDown(KEY_D);
        in.nitro = IsKeyDown(KEY_SPACE);
    } else {
        in.gas = IsKeyDown(KEY_UP);
        in.brake = IsKeyDown(KEY_DOWN);
        in.left = IsKeyDown(KEY_LEFT);
        in.right = IsKeyDown(KEY_RIGHT);
        in.nitro = IsKeyDown(KEY_ENTER);
    }
    return in;
}

void handleMenuKeys(Game& game) {
    // 1-bosqich: menyuda Enter poygani boshlaydi.
    // TODO (4-bosqich): Esc, M va revansh. FRONTEND.md, "4.1. handleMenuKeys"
    if (game.data().state == State::Menu && IsKeyPressed(KEY_ENTER)) game.startRace();
}
