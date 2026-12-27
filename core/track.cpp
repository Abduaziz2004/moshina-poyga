#include "track.h"
#include <algorithm>

// ---------- Trassalar ro'yxati ----------
// Har trassada aynan 18 ta nuqta bor, shuning uchun hammasida 288 ta yo'l nuqtasi va 9 ta
// nazorat chizig'i chiqadi. 0-nuqta start, u to'g'ri yo'lda turishi kerak.
// Yangi trassa qo'shsangiz, 7-bosqich testlari uning shaklini o'zi tekshiradi.
static const int COUNT = 18;
struct Shape {
    const char* name;
    Vec2 points[COUNT];
};
static const Shape SHAPES[] = {
    {"Vodiy",
     {{640, 635}, {860, 635}, {1060, 625}, {1180, 520}, {1185, 340}, {1130, 190},
      {980, 140}, {840, 190}, {760, 330},  {640, 410},  {520, 330},  {440, 190},
      {300, 140}, {150, 190}, {95, 340},   {100, 520},  {220, 625},  {420, 635}}},
    // Soat mili bo'yicha, uzun va tez burilishlar: nitro va havo izi uchun
    {"Tezkor halqa",
     {{640, 150},  {820, 150},  {990, 160},  {1115, 225}, {1170, 345}, {1150, 475},
      {1055, 580}, {915, 620},  {770, 585},  {640, 550},  {510, 585},  {365, 620},
      {225, 580},  {130, 475},  {110, 345},  {165, 225},  {290, 160},  {460, 150}}},
    // Yuqorida va pastda bittadan chuqurlik: tormozni to'g'ri ishlatgan yutadi
    {"Ilon izi",
     {{860, 150},  {1020, 160}, {1140, 240}, {1175, 390}, {1130, 540}, {1010, 615},
      {880, 560},  {790, 440},  {650, 440},  {560, 560},  {420, 625},  {250, 610},
      {135, 510},  {105, 360},  {170, 210},  {310, 190},  {430, 300},  {630, 240}}},
};
static const int TRACKS = sizeof(SHAPES) / sizeof(SHAPES[0]);
static int current = 0;

int trackCount() { return TRACKS; }
int currentTrack() { return current; }
const char* trackName(int index) { return SHAPES[std::clamp(index, 0, TRACKS - 1)].name; }
void selectTrack(int index) { current = std::clamp(index, 0, TRACKS - 1); }

// ---------- Silliq yo'l va nazorat chiziqlari ----------
// Trassa yopiq, shuning uchun -1 oxirgi nuqtani, 18 esa birinchisini beradi.
static Vec2 point(const Shape& s, int i) { return s.points[(i + COUNT) % COUNT]; }

// b va c orasidagi silliq nuqta, t = 0..1 (Catmull-Rom)
static Vec2 spline(Vec2 a, Vec2 b, Vec2 c, Vec2 d, float t) {
    return (b * 2 + (c - a) * t + (a * 2 - b * 5 + c * 4 - d) * (t * t)
            + (b * 3 - a - c * 3 + d) * (t * t * t)) * 0.5f;
}

// Hamma trassa bir marta hisoblanadi, keyin faqat tanlangani qaytariladi
struct Built {
    std::vector<Vec2> road;
    std::vector<Line> lines;
};

static Built build(const Shape& s) {
    Built b;
    for (int i = 0; i < COUNT; i++)
        for (int k = 0; k < 16; k++)
            b.road.push_back(spline(point(s, i - 1), point(s, i), point(s, i + 1), point(s, i + 2), k / 16.0f));
    for (int i = 0; i < COUNT; i += 2) {
        Vec2 dir = point(s, i + 1) - point(s, i - 1);
        dir = dir * (1 / length(dir));
        b.lines.push_back({point(s, i), dir, {-dir.y, dir.x}});
    }
    return b;
}

static const Built& built() {
    static const std::vector<Built> all = [] {
        std::vector<Built> v;
        for (const Shape& s : SHAPES) v.push_back(build(s));
        return v;
    }();
    return all[current];
}

const std::vector<Vec2>& roadPoints() { return built().road; }
const std::vector<Line>& checkLines() { return built().lines; }

// ---------- Eng yaqin yo'l bo'lagi ----------
RoadHit nearestRoad(Vec2 p) {
    const auto& pts = roadPoints();
    RoadHit hit;
    hit.distance = 1e9f;
    for (size_t i = 0; i < pts.size(); i++) {
        Vec2 a = pts[i];
        Vec2 ab = pts[(i + 1) % pts.size()] - a;
        float t = std::clamp(dot(p - a, ab) / dot(ab, ab), 0.0f, 1.0f);
        float distance = length(p - (a + ab * t));
        if (distance < hit.distance) {
            hit.distance = distance;
            hit.dir = ab * (1 / length(ab));
            hit.index = (int)i;
        }
    }
    return hit;
}
