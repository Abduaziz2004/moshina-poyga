#include "sound.h"
#include <cmath>
#include "raylib.h"

// Ovoz fayli kerak emas: to'lqinni kod bilan hisoblaymiz. FRONTEND.md, "5.1. Ovoz"
static Sound countBeep, go, lap, nitroOn, finish, hit;

static Sound toSound(std::vector<short>& samples) {
    Wave wave = {};
    wave.frameCount = (unsigned int)samples.size();
    wave.sampleRate = 44100;
    wave.sampleSize = 16;
    wave.channels = 1;
    wave.data = samples.data();
    return LoadSoundFromWave(wave);    // raylib ma'lumotni o'ziga nusxalab oladi
}

// Balandligi from dan to gacha o'zgaradigan, asta so'nadigan tovush
static Sound makeTone(float from, float to, float seconds, float volume) {
    std::vector<short> samples((size_t)(44100 * seconds));
    float phase = 0;
    for (size_t i = 0; i < samples.size(); i++) {
        float k = (float)i / samples.size();
        phase += 2 * PI * (from + (to - from) * k) / 44100;
        samples[i] = (short)(32000 * volume * (1 - k) * sinf(phase));
    }
    return toSound(samples);
}

// Urilish uchun shovqin
static Sound makeNoise(float seconds, float volume) {
    std::vector<short> samples((size_t)(44100 * seconds));
    for (size_t i = 0; i < samples.size(); i++) {
        float k = (float)i / samples.size();
        samples[i] = (short)(volume * (1 - k) * GetRandomValue(-32000, 32000));
    }
    return toSound(samples);
}

void initSounds() {
    InitAudioDevice();
    countBeep = makeTone(440, 440, 0.18f, 0.5f);
    go = makeTone(880, 880, 0.5f, 0.5f);
    lap = makeTone(660, 990, 0.25f, 0.4f);
    nitroOn = makeTone(180, 520, 0.45f, 0.35f);
    finish = makeTone(520, 1040, 0.9f, 0.5f);
    hit = makeNoise(0.2f, 0.6f);
}

void playSounds(const std::vector<Event>& events) {
    for (const Event& e : events) {
        switch (e.type) {
            case EventType::CountBeep: PlaySound(countBeep); break;
            case EventType::Go: PlaySound(go); break;
            case EventType::Lap: PlaySound(lap); break;
            case EventType::NitroOn: PlaySound(nitroOn); break;
            case EventType::Finish: PlaySound(finish); break;
            case EventType::Hit:
                SetSoundVolume(hit, 0.3f + 0.7f * e.strength);
                PlaySound(hit);
                break;
        }
    }
}

void closeSounds() {
    for (Sound s : {countBeep, go, lap, nitroOn, finish, hit}) UnloadSound(s);
    CloseAudioDevice();
}
