#include "draw.h"
#include <algorithm>
#include <cmath>
#include <vector>
#include "../core/track.h"

static const Color ASPHALT = {62, 64, 70, 255};
static const Color KERB_RED = {200, 60, 55, 255};

static Vector2 v(Vec2 p) { return {p.x, p.y}; }

static void drawRoad(float half, bool kerb) {
    const auto& pts = roadPoints();
    for (size_t i = 0; i < pts.size(); i++) {
        Vector2 a = v(pts[i]);
        Vector2 b = v(pts[(i + 1) % pts.size()]);
        Color color = ASPHALT;
        if (kerb) color = (i / 4) % 2 ? RAYWHITE : KERB_RED;
        DrawLineEx(a, b, half * 2, color);
        DrawCircleV(a, half, color);
    }
}

void drawTrack() {
    // 1. O't va tik yo'laklar
    ClearBackground(Color{66, 130, 72, 255});
    for (int x = 0; x < SCREEN_W; x += 160) DrawRectangle(x, 0, 80, SCREEN_H, Color{60, 121, 66, 255});

    // 2-3. Yo'l cheti, keyin asfalt
    drawRoad(ROAD_HALF + 6, true);
    drawRoad(ROAD_HALF, false);

    // 4. O'rta chiziq
    const auto& pts = roadPoints();
    for (size_t i = 0; i < pts.size(); i++)
        if (i % 4 < 2) DrawLineEx(v(pts[i]), v(pts[(i + 1) % pts.size()]), 2, Fade(RAYWHITE, 0.35f));

    // 5. Start chizig'i
    const Line& start = checkLines()[0];
    for (int row = -5; row < 5; row++)
        for (int col = 0; col < 2; col++) {
            Vec2 p = start.center + start.normal * (row * 10.0f) + start.dir * (col * 10.0f - 10);
            DrawRectangleV(v(p), {10, 10}, (row + col) % 2 ? RAYWHITE : BLACK);
        }
}

// Mashinaning bir bo'lagi: dx = markazdan oldinga, dy = o'ngga siljish
static void part(const Car& c, float dx, float dy, float w, float h, Color color) {
    DrawRectanglePro({c.pos.x, c.pos.y, w, h}, {w / 2 - dx, h / 2 - dy}, c.angle * RAD2DEG, color);
}

void drawCars(const GameData& d) {
    for (int i = 0; i < 2; i++) {
        const Car& c = d.cars[i];
        if (c.boosting) {                                                     // nitro alangasi
            float flame = (float)GetRandomValue(8, 18);
            part(c, -CAR_LEN / 2 - flame / 2, 0, flame, 8, ORANGE);
            part(c, -CAR_LEN / 2 - flame / 4, 0, flame / 2, 4, YELLOW);
        }
        for (float dx : {10.0f, -10.0f})
            for (float dy : {9.0f, -9.0f}) part(c, dx, dy, 8, 5, BLACK);       // g'ildiraklar
        part(c, 0, 0, CAR_LEN, CAR_WID, PLAYER_COLOR[i]);                      // kuzov
        part(c, -2, 0, 14, 13, Color{25, 30, 40, 255});                         // oyna
        part(c, 15, 5, 3, 4, YELLOW);                                           // chiroqlar
        part(c, 15, -5, 3, 4, YELLOW);

        // O'tda qolsa, navbatdagi nazorat chizig'iga strelka
        if (d.state == State::Race && !c.onRoad && c.finishTime < 0) {
            Vec2 to = checkLines()[c.passed % LINES].center - c.pos;
            float angle = atan2f(to.y, to.x);
            Vector2 tip = {c.pos.x + cosf(angle) * 34, c.pos.y + sinf(angle) * 34};
            DrawPoly(tip, 3, 9, angle * RAD2DEG, YELLOW);
        }
    }
}

// Sirpanish izlari. FRONTEND.md, "5.4. Sirpanish izi"
struct Mark {
    Vec2 pos;
    float life;
};
static std::vector<Mark> marks;

void updateSkids(const GameData& d, float dt) {
    if (d.state == State::Pause) return;
    if (d.state == State::Menu || d.state == State::Countdown) {
        marks.clear();
        return;
    }

    // Iz 4 soniyada yo'qoladi
    for (Mark& m : marks) m.life -= dt / 4;
    marks.erase(std::remove_if(marks.begin(), marks.end(), [](const Mark& m) { return m.life <= 0; }), marks.end());

    if (d.state != State::Race) return;
    for (const Car& c : d.cars) {
        Vec2 f = {cosf(c.angle), sinf(c.angle)};
        Vec2 r = {-f.y, f.x};
        if (!c.onRoad || fabsf(dot(c.vel, r)) <= 100) continue;
        marks.push_back({c.pos - f * 10 + r * 8, 1});
        marks.push_back({c.pos - f * 10 - r * 8, 1});
    }
}

void drawSkids() {
    for (const Mark& m : marks) DrawCircleV(v(m.pos), 2.5f, Fade(BLACK, 0.35f * m.life));
}
