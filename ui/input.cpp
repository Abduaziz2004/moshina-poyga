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
    // Bitta switch: bitta Esc bir kadrda faqat bitta ish qiladi.
    switch (game.data().state) {
        case State::Menu:
            if (IsKeyPressed(KEY_ENTER)) game.startRace();
            break;
        case State::Race:
            if (IsKeyPressed(KEY_ESCAPE)) game.pause();
            break;
        case State::Pause:
            if (IsKeyPressed(KEY_ESCAPE)) game.resume();
            else if (IsKeyPressed(KEY_M)) game.backToMenu();
            break;
        case State::Result:
            if (IsKeyPressed(KEY_ENTER)) game.startRace();
            else if (IsKeyPressed(KEY_ESCAPE)) game.backToMenu();
            break;
        default:
            break;
    }
}
