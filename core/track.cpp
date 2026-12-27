#include "track.h"
#include <algorithm>

// ---------- TAYYOR QISM: trassa shakli ----------
static const int COUNT = 18;
static const Vec2 POINTS[COUNT] = {
    {640, 635}, {860, 635}, {1060, 625}, {1180, 520}, {1185, 340}, {1130, 190},
    {980, 140}, {840, 190}, {760, 330},  {640, 410},  {520, 330},  {440, 190},
    {300, 140}, {150, 190}, {95, 340},   {100, 520},  {220, 625},  {420, 635}};

// Trassa yopiq, shuning uchun -1 oxirgi nuqtani, 18 esa birinchisini beradi.
static Vec2 point(int i) { return POINTS[(i + COUNT) % COUNT]; }

// b va c orasidagi silliq nuqta, t = 0..1 (Catmull-Rom)
static Vec2 spline(Vec2 a, Vec2 b, Vec2 c, Vec2 d, float t) {
    return (b * 2 + (c - a) * t + (a * 2 - b * 5 + c * 4 - d) * (t * t)
            + (b * 3 - a - c * 3 + d) * (t * t * t)) * 0.5f;
}

const std::vector<Vec2>& roadPoints() {
    static const std::vector<Vec2> pts = [] {
        std::vector<Vec2> v;
        for (int i = 0; i < COUNT; i++)
            for (int k = 0; k < 16; k++)
                v.push_back(spline(point(i - 1), point(i), point(i + 1), point(i + 2), k / 16.0f));
        return v;
    }();
    return pts;
}

const std::vector<Line>& checkLines() {
    static const std::vector<Line> all = [] {
        std::vector<Line> v;
        for (int i = 0; i < COUNT; i += 2) {
            Vec2 dir = point(i + 1) - point(i - 1);
            dir = dir * (1 / length(dir));
            v.push_back({point(i), dir, {-dir.y, dir.x}});
        }
        return v;
    }();
    return all;
}

// ---------- BACK END YOZADI: 1-bosqich ----------
RoadHit nearestRoad(Vec2 p) {
    // TODO (1-bosqich): p nuqtaga eng yaqin yo'l bo'lagini toping.
    // Qadamlar: BACKEND.md, "1.1. nearestRoad"
    (void)p;
    return {};
}
