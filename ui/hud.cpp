#include "hud.h"
#include <cmath>
#include "draw.h"
#include "raylib.h"

const char* timeText(float seconds) {
    // TODO (3-bosqich): 62.35 -> "1:02.3". FRONTEND.md, "3.1. timeText"
    (void)seconds;
    return "--:--";
}

// Bitta o'yinchining bloki: ism, tezlik va nitro
static void drawPlayer(const GameData& d, int i, int x) {
    const Car& c = d.cars[i];
    DrawText(i == 0 ? "1-O'YINCHI" : "2-O'YINCHI", x, 8, 20, PLAYER_COLOR[i]);

    int speed = (int)(length(c.vel) * 0.6f);
    DrawText(TextFormat("%d km/soat", speed), x + 150, 34, 20, RAYWHITE);

    DrawText("NITRO", x + 290, 12, 10, LIGHTGRAY);
    DrawRectangle(x + 290, 30, 110, 16, Color{60, 64, 72, 255});
    DrawRectangle(x + 290, 30, (int)(110 * c.nitro / 100), 16, c.boosting ? ORANGE : SKYBLUE);
}

void drawHud(const GameData& d) {
    // TODO (3-bosqich): aylana, vaqt, o'rin, "teskari yo'nalish"
    DrawRectangle(0, 0, SCREEN_W, HUD_H, Color{22, 24, 30, 255});
    drawPlayer(d, 0, 20);
    drawPlayer(d, 1, 860);
}
