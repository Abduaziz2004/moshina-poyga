#include <algorithm>
#include "raylib.h"
#include "../core/game.h"
#include "draw.h"
#include "hud.h"
#include "input.h"
#include "menu.h"
#include "save.h"
#include "sound.h"

int main() {
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT);
    InitWindow(SCREEN_W, SCREEN_H, "Moshina Poyga");
    SetExitKey(KEY_NULL);    // raylib'da Esc oynani yopadi, bizda esa u pauza
    initSounds();

    Game game;
    Record record = loadRecord();
    bool newRecord = false;
    State lastState = State::Menu;
    float accumulator = 0;

    while (!WindowShouldClose()) {
        if (!IsWindowFocused()) game.pause();    // Alt+Tab bosilsa
        handleMenuKeys(game);                    // Enter, Esc, M: kadrda bir marta

        // Mantiq soniyasiga aniq 60 marta hisoblanadi, ekran tezligi qanday bo'lishidan qat'i nazar
        PlayerInput p1 = readKeys(0), p2 = readKeys(1);
        accumulator += std::min(GetFrameTime(), 0.25f);
        while (accumulator >= DT) {
            game.update(p1, p2, DT);
            accumulator -= DT;
        }

        const GameData& d = game.data();
        if (d.state == State::Result && lastState != State::Result) newRecord = updateRecord(record, d);
        lastState = d.state;
        playSounds(game.takeEvents());
        updateSkids(d, GetFrameTime());

        BeginDrawing();
        drawTrack();
        if (d.state != State::Menu) {
            drawSkids();
            drawCars(d);
            drawHud(d);
        }
        switch (d.state) {
            case State::Menu: drawMenu(record); break;
            case State::Countdown:
            case State::Race: drawCountdown(d); break;
            case State::Pause: drawPause(); break;
            case State::Result: drawResult(d, record, newRecord); break;
        }
        EndDrawing();
    }

    closeSounds();
    CloseWindow();
    return 0;
}
