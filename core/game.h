#pragma once
// KELISHUV FAYLI. public qismi faqat kelishib o'zgaradi.
// private qismini back end dasturchi xohlagancha o'zgartirishi mumkin.
#include <vector>
#include "bot.h"
#include "track.h"
#include "types.h"

class Game {
public:
    void startRace();     // Menu yoki Result -> Countdown
    void pause();         // faqat Race -> Pause
    void resume();        // Pause -> Race
    void backToMenu();    // Pause yoki Result -> Menu

    // Poyga sozlamalari. Faqat menyuda o'zgaradi, boshqa holatda e'tiborga olinmaydi.
    void setBot(Bot level) {
        if (d.state == State::Menu) d.bot = level;
    }
    void setTrack(int index) {
        if (d.state != State::Menu) return;
        selectTrack(index);
        d.track = currentTrack();
    }

    // Soniyasiga 60 marta chaqiriladi, dt doim DT ga teng.
    void update(PlayerInput p1, PlayerInput p2, float dt);

    const GameData& data() const { return d; }    // front end faqat o'qiydi
    std::vector<Event> takeEvents();              // hodisalarni beradi va ro'yxatni tozalaydi

private:
    void placeCars();
    void updateCountdown(float dt);
    void updateRace(PlayerInput p1, PlayerInput p2, float dt);
    void finishRace();

    GameData d;
    std::vector<Event> events;
    bool swapGrid = false;               // har revanshda start joylari almashadi
    float wrongTime[2] = {0, 0};         // necha soniyadan beri teskari ketyapti
    bool nitroEmpty[2] = {false, false};    // zaxira tugadi, tugma hali qo'yib yuborilmadi
    BotMemory botMemory;                 // kompyuter raqibning holati
};
