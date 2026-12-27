#include "menu.h"
#include <cmath>
#include "draw.h"
#include "hud.h"
#include "raylib.h"

// Matnni ekran o'rtasiga chizadi. TAYYOR, boshqa oynalarda ham ishlating.
static void centered(const char* text, int y, int size, Color color) {
    DrawText(text, (SCREEN_W - MeasureText(text, size)) / 2, y, size, color);
}

void drawMenu(const Record& record) {
    // TODO (4-bosqich): menyuning haqiqiy ko'rinishi. FRONTEND.md, "4.2. drawMenu"
    // Quyidagi uch qator vaqtinchalik: skelet ishlayotganini ko'rsatadi.
    (void)record;
    centered("MOSHINA POYGA", 220, 80, RAYWHITE);
    centered("Skelet ishlayapti", 330, 30, RAYWHITE);
    centered("Keyingi qadam: BACKEND.md va FRONTEND.md", 380, 24, LIGHTGRAY);
}

void drawCountdown(const GameData& d) {
    // TODO (4-bosqich): 3-2-1 va START. FRONTEND.md, "4.3. drawCountdown"
    (void)d;
}

void drawPause() {
    // TODO (4-bosqich): FRONTEND.md, "4.4. drawPause"
}

void drawResult(const GameData& d, const Record& record, bool newRecord) {
    // TODO (4-bosqich): FRONTEND.md, "4.5. drawResult"
    (void)d, (void)record, (void)newRecord;
}
