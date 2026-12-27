#pragma once
// KELISHUV FAYLI. Buni ikkala dasturchi ham ishlatadi.
// O'zgartirish kerak bo'lsa: avval kelishasiz, keyin alohida Pull Request ochasiz.
#include <cmath>

// ---------- Vektor ----------
struct Vec2 {
    float x = 0, y = 0;
};
inline Vec2 operator+(Vec2 a, Vec2 b) { return {a.x + b.x, a.y + b.y}; }
inline Vec2 operator-(Vec2 a, Vec2 b) { return {a.x - b.x, a.y - b.y}; }
inline Vec2 operator*(Vec2 a, float k) { return {a.x * k, a.y * k}; }
inline float dot(Vec2 a, Vec2 b) { return a.x * b.x + a.y * b.y; }
inline float length(Vec2 a) { return std::sqrt(dot(a, a)); }

// ---------- Umumiy o'lchamlar ----------
const int SCREEN_W = 1280;        // oyna eni, piksel
const int SCREEN_H = 720;         // oyna bo'yi, piksel
const int HUD_H = 60;             // yuqoridagi ko'rsatkichlar yo'lagi
const float ROAD_HALF = 50;       // yo'l enining yarmi
const float CAR_R = 15;           // to'qnashuvda mashina shu radiusli doira
const float CAR_LEN = 34;         // mashinaning ekrandagi uzunligi
const float CAR_WID = 18;         // mashinaning ekrandagi eni
const int LAPS = 5;               // poygadagi aylanalar soni
const int LINES = 9;              // nazorat chiziqlari soni
const float DT = 1.0f / 60.0f;    // bitta hisob qadami, soniya
const float NO_TIME = 1e9f;       // "hali vaqt yo'q" belgisi
const float RESULT_LOCK = 1.5f;   // natija oynasida Enter shuncha soniya ishlamaydi

// ---------- Tugmalar ----------
struct PlayerInput {
    bool gas = false, brake = false, left = false, right = false, nitro = false;
};

// ---------- Nazorat chizig'i ----------
struct Line {
    Vec2 center;    // yo'l o'rtasidagi nuqta
    Vec2 dir;       // harakat yo'nalishi, uzunligi 1
    Vec2 normal;    // chiziq bo'ylab yo'nalish, uzunligi 1
};

// ---------- Mashina ----------
struct Car {
    Vec2 pos;                   // markazi, piksel
    Vec2 prev;                  // oldingi qadamdagi joyi
    Vec2 vel;                   // tezligi, piksel/soniya
    float angle = 0;            // radian: 0 = o'ngga, musbat = soat mili bo'yicha
    float nitro = 50;           // 0..100
    int passed = 0;             // tartib bilan kesilgan nazorat chiziqlari soni
    float lapStart = 0;         // joriy aylana boshlangan vaqt
    float bestLap = NO_TIME;    // shu poygadagi eng yaxshi aylana, soniya
    float finishTime = -1;      // marraga yetmagan bo'lsa -1
    bool onRoad = true;         // yo'ldami yoki o'tdami
    bool boosting = false;      // hozir nitro ishlayaptimi
    bool wrongWay = false;      // teskari ketyaptimi
    bool drafting = false;      // raqib ortidagi havo izidami (tezroq yuradi)
    float topSpeed = 0;         // shu poygadagi eng katta tezlik, piksel/soniya
    float lapTimes[LAPS] = {};  // har aylana vaqti, soniya. 0 = hali tugamagan
};

// Ekranda ko'rsatiladigan aylana raqami: 1..LAPS
inline int currentLap(const Car& c) {
    int lap = (c.passed > 0 ? c.passed - 1 : 0) / LINES + 1;
    return lap < LAPS ? lap : LAPS;
}

// ---------- Kompyuter raqib ----------
// Off = 2-o'yinchi odam. Qolganlarida 2-mashinani kompyuter haydaydi.
enum class Bot { Off, Easy, Normal, Hard };

// ---------- O'yin holati ----------
enum class State { Menu, Countdown, Race, Pause, Result };

enum class EventType { CountBeep, Go, Hit, Lap, NitroOn, Finish };

struct Event {
    EventType type;
    int player = -1;       // 0, 1 yoki -1 (ikkalasi uchun)
    float strength = 0;    // faqat Hit uchun: 0..1
};

struct GameData {
    State state = State::Menu;
    float countdown = 0;       // sanoq: 3 dan 0 gacha
    float raceTime = 0;        // poyga boshlanganidan beri, soniya
    float finishTimer = 0;     // birinchi marradan keyin qolgan vaqt, 0 = hali hech kim yetmagan
    float resultTime = 0;      // natija oynasi ochilganidan beri, soniya
    Car cars[2];               // 0 = qizil (1-o'yinchi), 1 = ko'k (2-o'yinchi)
    int wins[2] = {0, 0};      // g'alabalar soni
    int leader = -1;           // kim oldinda: 0, 1 yoki -1 (teng)
    int winner = -1;           // kim yutdi: 0, 1 yoki -1 (durang). Faqat Result holatida o'qing
    Bot bot = Bot::Off;        // 2-mashinani kim haydaydi
    int track = 0;             // tanlangan trassa. Nomi: trackName(track)
};
