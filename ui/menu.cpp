#include "menu.h"
#include <cmath>
#include "draw.h"
#include "hud.h"
#include "raylib.h"

// Matnni ekran o'rtasiga chizadi. TAYYOR, boshqa oynalarda ham ishlating.
static void centered(const char* text, int y, int size, Color color) {
    DrawText(text, (SCREEN_W - MeasureText(text, size)) / 2, y, size, color);
}

static void dim(float alpha) { DrawRectangle(0, 0, SCREEN_W, SCREEN_H, Fade(BLACK, alpha)); }

// Soyali katta yozuv: avval 5 piksel pastda qora soya, keyin o'zi
static void shadowed(const char* text, int y, int size, Color color) {
    centered(text, y + 5, size, Fade(BLACK, 0.6f));
    centered(text, y, size, color);
}

void drawMenu(const Record& record) {
    dim(0.6f);
    centered("MOSHINA POYGA", 100, 90, GOLD);
    centered("Ikki kishilik poyga, 5 aylana", 205, 24, RAYWHITE);

    static const char* const ACTIONS[5] = {"Gaz", "Tormoz", "Chapga", "O'ngga", "Nitro"};
    static const char* const KEYS[2][5] = {
        {"W", "S", "A", "D", "Space"},
        {"Yuqori", "Past", "Chap", "O'ng", "Enter"},
    };
    static const char* const NAMES[2] = {"1-o'yinchi", "2-o'yinchi"};
    const int boxX[2] = {220, 660};
    for (int i = 0; i < 2; i++) {
        int x = boxX[i];
        DrawRectangleRounded({(float)x, 270, 400, 220}, 0.08f, 8, Color{28, 31, 38, 230});
        DrawText(NAMES[i], x + 24, 288, 24, PLAYER_COLOR[i]);
        for (int row = 0; row < 5; row++) {
            int y = 328 + row * 30;
            DrawText(ACTIONS[row], x + 24, y, 20, LIGHTGRAY);
            DrawText(KEYS[i][row], x + 170, y, 20, RAYWHITE);
        }
    }

    if (record.bestRace < NO_TIME) {
        // timeText TextFormat ishlatadi: ikkala vaqtni alohida nusxalab olamiz
        char race[16], lap[16];
        TextCopy(race, timeText(record.bestRace));
        TextCopy(lap, timeText(record.bestLap));
        centered(TextFormat("Rekord: poyga %s, aylana %s", race, lap), 520, 24, SKYBLUE);
    }
    if (fmod(GetTime(), 1.0) < 0.65) centered("ENTER - boshlash", 590, 36, RAYWHITE);
}

void drawCountdown(const GameData& d) {
    if (d.state == State::Countdown) {
        int n = (int)ceilf(d.countdown);
        if (n > 0) shadowed(TextFormat("%d", n), 260, 200, GOLD);
    } else if (d.state == State::Race && d.raceTime < 1) {
        shadowed("START!", 300, 120, GREEN);
    }
}

void drawPause() {
    dim(0.6f);
    centered("PAUZA", 230, 90, RAYWHITE);
    centered("Esc - davom etish", 360, 28, LIGHTGRAY);
    centered("M - menyuga chiqish", 405, 28, LIGHTGRAY);
}

void drawResult(const GameData& d, const Record& record, bool newRecord) {
    dim(0.72f);
    if (d.winner == 0 || d.winner == 1)
        centered(d.winner == 0 ? "1-O'YINCHI YUTDI!" : "2-O'YINCHI YUTDI!", 100, 70, PLAYER_COLOR[d.winner]);
    else
        centered("DURANG!", 100, 70, RAYWHITE);

    const int col[4] = {250, 470, 700, 960};
    static const char* const HEAD[4] = {"O'yinchi", "Vaqt", "Eng yaxshi aylana", "G'alaba"};
    for (int k = 0; k < 4; k++) DrawText(HEAD[k], col[k], 230, 22, GRAY);

    static const char* const NAMES[2] = {"1-o'yinchi", "2-o'yinchi"};
    for (int i = 0; i < 2; i++) {
        const Car& c = d.cars[i];
        int y = 270 + i * 44;
        DrawText(NAMES[i], col[0], y, 28, PLAYER_COLOR[i]);
        DrawText(c.finishTime >= 0 ? timeText(c.finishTime) : "yetib kelmadi", col[1], y, 28, RAYWHITE);
        DrawText(timeText(c.bestLap), col[2], y, 28, RAYWHITE);
        DrawText(TextFormat("%d", d.wins[i]), col[3], y, 28, RAYWHITE);
    }

    if (newRecord)
        centered("YANGI REKORD!", 390, 40, GOLD);
    else if (record.bestRace < NO_TIME)
        centered(TextFormat("Rekord: %s", timeText(record.bestRace)), 398, 24, SKYBLUE);

    if (d.resultTime > RESULT_LOCK) centered("Enter - revansh        Esc - menyu", 500, 28, LIGHTGRAY);
}
