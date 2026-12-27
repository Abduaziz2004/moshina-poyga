#include "hud.h"
#include <cmath>
#include "draw.h"
#include "raylib.h"

const char* timeText(float seconds) {
    if (seconds < 0 || seconds >= NO_TIME) return "--:--";
    int tenths = (int)(seconds * 10);
    return TextFormat("%d:%02d.%d", tenths / 600, tenths / 10 % 60, tenths % 10);
}

// O'rtaga yozish
static void drawCentered(const char* text, int y, int size, Color color) {
    DrawText(text, SCREEN_W / 2 - MeasureText(text, size) / 2, y, size, color);
}

// Bitta o'yinchining bloki: ism, o'rin, aylana, tezlik, nitro, ogohlantirish
static void drawPlayer(const GameData& d, int i, int x) {
    const Car& c = d.cars[i];
    DrawText(i == 0 ? "1-O'YINCHI" : "2-O'YINCHI", x, 8, 20, PLAYER_COLOR[i]);

    if (d.leader != -1) {
        bool first = d.leader == i;
        DrawText(first ? "1-o'rin" : "2-o'rin", x + 150, 8, 20, first ? GOLD : GRAY);
    }
    DrawText(TextFormat("Aylana %d/%d", currentLap(c), LAPS), x, 34, 20, RAYWHITE);

    int speed = (int)(length(c.vel) * 0.6f);
    DrawText(TextFormat("%d km/soat", speed), x + 150, 34, 20, RAYWHITE);

    DrawText("NITRO", x + 290, 12, 10, LIGHTGRAY);
    DrawRectangle(x + 290, 30, 110, 16, Color{60, 64, 72, 255});
    DrawRectangle(x + 290, 30, (int)(110 * c.nitro / 100), 16, c.boosting ? ORANGE : SKYBLUE);

    if (c.wrongWay) DrawText("TESKARI YO'NALISH!", x, 66, 24, YELLOW);
}

void drawHud(const GameData& d) {
    DrawRectangle(0, 0, SCREEN_W, HUD_H, Color{22, 24, 30, 255});
    drawPlayer(d, 0, 20);
    drawPlayer(d, 1, 860);

    drawCentered(timeText(d.raceTime), 10, 40, RAYWHITE);
    if (d.finishTimer > 0)
        drawCentered(TextFormat("Qolgan vaqt: %d", (int)ceilf(d.finishTimer)), 66, 24, YELLOW);
}
