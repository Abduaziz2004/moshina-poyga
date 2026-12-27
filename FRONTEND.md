# Front end dasturchi uchun qo'llanma

Siz o'yinchi ko'radigan va eshitadigan hamma narsani qilasiz: trassa, mashinalar, ko'rsatkichlar, menyu, tugmalar va ovoz. Hamma ishingiz `ui/` papkasida. Tezlik qancha, kim oldinda, kim yutdi: bularni siz hisoblamaysiz, back end tayyor beradi.

**Asosiy qoida:** `game.data()` dan faqat o'qiysiz. Mashina joyini, vaqtni yoki hisobni `ui/` ichida o'zgartirmaysiz.

Tayyor o'yin taxminan shunday ko'rinadi. Rang va joylarni keyin o'zingizga yoqqanicha o'zgartirishingiz mumkin.

| Menyu | Poyga |
|---|---|
| ![Menyu](docs/menyu.png) | ![Poyga](docs/poyga.png) |
| **Sanoq** | **Natija** |
| ![Sanoq](docs/sanoq.png) | ![Natija](docs/natija.png) |

## Boshlash

[README.md](README.md) dagi "O'rnatish" bo'limini bajaring, keyin:

```bash
cmake -B build
cmake --build build
./build/SoxtaPoyga
```

Yig'ishda ikkita o'yin chiqadi:

| Dastur | Qachon ishlatasiz |
|---|---|
| `SoxtaPoyga` | Doim. Back end tayyor bo'lmasa ham ishlaydi: mashinalar trassa bo'ylab o'zi yuradi, poyga 25 soniyacha davom etadi |
| `MoshinaPoyga` | Haqiqiy o'yin. Back end dasturchi o'z bosqichini `main` ga qo'shgandan keyin |

`SoxtaPoyga` hamma narsani sinashga yetadi: 3.5-soniyada nitro yonadi, 6-8 soniyada "teskari yo'nalish", 10-12 soniyada 2-o'yinchi o'tda bo'ladi, har 7 soniyada urilish hodisasi keladi. Har ikkinchi poygada 2-o'yinchi yetib kelmaydi.

Hozircha oynada faqat uch qator yozuv chiqadi. Enter ishlashi uchun avval 1.1 ni yozasiz.

## Fayllaringiz

| Fayl | Ichida nima bor | Holati |
|---|---|---|
| `ui/main.cpp` | Oyna, asosiy sikl, qaysi holatda nima chizilishi | Tayyor, odatda o'zgartirilmaydi |
| `ui/fake_game.cpp` | `SoxtaPoyga` uchun soxta mantiq | Tayyor |
| `ui/input.cpp` | Tugmalar | Siz yozasiz: 1, 2 va 4-bosqich |
| `ui/draw.cpp` | Trassa, mashinalar, izlar | Siz yozasiz: 1, 3 va 5-bosqich |
| `ui/hud.cpp` | Yuqoridagi ko'rsatkichlar | Siz yozasiz: 2 va 3-bosqich |
| `ui/menu.cpp` | Menyu, sanoq, pauza, natija | Siz yozasiz: 4-bosqich |
| `ui/sound.cpp` | Ovozlar | Siz yozasiz: 5-bosqich |
| `ui/save.cpp` | Rekord fayli | Siz yozasiz: 5-bosqich |

Funksiyalar ro'yxati `.h` fayllarda tayyor. Yoziladigan har bir joyda `TODO`, bosqich raqami va shu qo'llanmadagi bo'lim nomi bor.

## Back end sizga nima beradi

Chizish funksiyalariga `const GameData& d` keladi:

| Maydon | Qiymati |
|---|---|
| `d.state` | `Menu`, `Countdown`, `Race`, `Pause` yoki `Result` |
| `d.countdown` | Sanoqda 3 dan 0 gacha |
| `d.raceTime` | Poyga vaqti, soniya |
| `d.finishTimer` | Birinchi marradan keyin qolgan vaqt. 0 bo'lsa, hali hech kim yetmagan |
| `d.resultTime` | Natija oynasi ochilganidan beri o'tgan vaqt |
| `d.leader` | Kim oldinda: 0, 1 yoki -1 (teng) |
| `d.winner` | Kim yutdi: 0, 1 yoki -1 (durang). Faqat `Result` holatida o'qing |
| `d.wins[i]` | G'alabalar soni |

Mashina `d.cars[0]` (1-o'yinchi, qizil) va `d.cars[1]` (2-o'yinchi, ko'k):

| Maydon | Qiymati |
|---|---|
| `pos` | Markazi, piksel |
| `vel` | Tezligi. Son kerak bo'lsa: `length(c.vel)` |
| `angle` | Burchagi, **radian** |
| `nitro` | Zaxira, 0 dan 100 gacha |
| `passed` | Nechta nazorat chizig'ini kesgan |
| `bestLap` | Eng yaxshi aylana. Hali yo'q bo'lsa `NO_TIME` |
| `finishTime` | Marra vaqti. Yetib kelmagan bo'lsa -1 |
| `onRoad`, `boosting`, `wrongWay` | Yo'ldami, nitro yonganmi, teskari ketyaptimi |

Trassa `core/track.h` dan: `roadPoints()` yo'l o'rtasidagi 288 ta nuqtani, `checkLines()` 9 ta nazorat chizig'ini beradi.

## raylib haqida bilish kerak bo'lgan narsalar

- (0, 0) nuqta oynaning chap yuqori burchagi. x o'ngga, y **pastga** o'sadi.
- Keyin chizilgan narsa oldingisining ustiga tushadi.
- raylib burchakni **gradusda** kutadi: `c.angle * RAD2DEG`.
- Matnda oddiy `'` belgisini ishlating ("o'yin"). Boshqa ko'rinishdagi tutuq belgilari raylib shriftida yo'q va `?` bo'lib chiqadi.
- Hamma funksiyalar ro'yxati: https://www.raylib.com/cheatsheet/cheatsheet.html

## Bosqichlar

Har bosqich bitta branch va bitta Pull Request. Git buyruqlari [README.md](README.md) da.

| Bosqich | Nima yozasiz | Fayl |
|---|---|---|
| 1 | Trassa, mashinalar, 1-o'yinchi tugmalari | `draw.cpp`, `input.cpp` |
| 2 | 2-o'yinchi tugmalari, tezlik va nitro ko'rsatkichi | `input.cpp`, `hud.cpp` |
| 3 | Aylana, vaqt, o'rin, ogohlantirishlar | `hud.cpp`, `draw.cpp` |
| 4 | Menyu, sanoq, pauza, natija | `menu.cpp`, `input.cpp` |
| 5 | Ovoz, rekord, sirpanish izi, nitro alangasi | `sound.cpp`, `save.cpp`, `draw.cpp` |
| 6 | Sozlash va chiqarish, back end dasturchi bilan birga | |

---

## 1-bosqich: trassa va mashinalar

Branch: `ui/1-trassa`

### 1.1. readKeys

Fayl: `ui/input.cpp`. raylib'da ikki xil funksiya bor:

- `IsKeyDown(KEY_W)`: tugma bosib turilsa, har kadrda `true`. Haydash uchun.
- `IsKeyPressed(KEY_ENTER)`: faqat bosilgan lahzada bir marta `true`. Menyu uchun.

`readKeys(player)` da `PlayerInput` maydonlarini `IsKeyDown` bilan to'ldiring. Bu bosqichda `player == 0` yetadi, ikkinchi ustunni 2-bosqichda qo'shasiz:

| Maydon | `player == 0` | `player == 1` |
|---|---|---|
| `gas` | `KEY_W` | `KEY_UP` |
| `brake` | `KEY_S` | `KEY_DOWN` |
| `left` | `KEY_A` | `KEY_LEFT` |
| `right` | `KEY_D` | `KEY_RIGHT` |
| `nitro` | `KEY_SPACE` | `KEY_ENTER` |

`handleMenuKeys` da hozircha bitta ish: holat `State::Menu` bo'lsa va Enter bosilsa, `game.startRace()`.

### 1.2. drawTrack

Fayl: `ui/draw.cpp`. Shu tartibda chizing:

1. **O't.** `ClearBackground(Color{66, 130, 72, 255})`. Ustidan har 160 pikselda eni 80 piksel, rangi `{60, 121, 66, 255}` bo'lgan tik yo'laklar.
2. **Yo'l cheti.** `drawRoad(ROAD_HALF + 6, true)`: qizil-oq.
3. **Asfalt.** `drawRoad(ROAD_HALF, false)`: chetidan 6 piksel ko'rinib qoladi.
4. **O'rta chiziq.** Yo'l bo'laklaridan `i % 4 < 2` bo'lganlarini `DrawLineEx` bilan chizing: qalinligi 2, rangi `Fade(RAYWHITE, 0.35f)`.
5. **Start chizig'i.** Oq-qora katakchalar.

`Vec2` ni raylib'ning `Vector2` turiga aylantirish va yo'lni chizish uchun yordamchi funksiyalar:

```cpp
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
```

`ASPHALT` va `KERB_RED` ranglarini fayl boshida o'zingiz e'lon qilasiz, masalan `{62, 64, 70, 255}` va `{200, 60, 55, 255}`. `DrawCircleV` burilishlarda bo'laklar orasidagi tirqishni yopadi.

Start chizig'i:

```cpp
    const Line& start = checkLines()[0];
    for (int row = -5; row < 5; row++)
        for (int col = 0; col < 2; col++) {
            Vec2 p = start.center + start.normal * (row * 10.0f) + start.dir * (col * 10.0f - 10);
            DrawRectangleV(v(p), {10, 10}, (row + col) % 2 ? RAYWHITE : BLACK);
        }
```

### 1.3. drawCars

Fayl: `ui/draw.cpp`. Mashina bir nechta to'rtburchakdan yig'iladi va hammasi mashina bilan birga buriladi. Buning uchun bitta yordamchi funksiya yetadi:

```cpp
// Mashinaning bir bo'lagi: dx = markazdan oldinga, dy = o'ngga siljish
static void part(const Car& c, float dx, float dy, float w, float h, Color color) {
    DrawRectanglePro({c.pos.x, c.pos.y, w, h}, {w / 2 - dx, h / 2 - dy}, c.angle * RAD2DEG, color);
}
```

Har mashina uchun shu tartibda chaqiring:

| Bo'lak | dx | dy | w | h | Rang |
|---|---|---|---|---|---|
| G'ildirak, 4 ta | 10 va -10 | 9 va -9 | 8 | 5 | `BLACK` |
| Kuzov | 0 | 0 | `CAR_LEN` | `CAR_WID` | `PLAYER_COLOR[i]` |
| Oyna | -2 | 0 | 14 | 13 | `{25, 30, 40, 255}` |
| Chiroq, 2 ta | 15 | 5 va -5 | 3 | 4 | `YELLOW` |

### Tayyor belgisi

- `SoxtaPoyga` da Enter bosilgach, 3 soniyadan keyin ikki mashina trassa bo'ylab yuradi.
- Burilishlarda mashinaning oldi (sariq chiroqlar) doim yurayotgan tomonga qaragan.
- Back end 1-bosqichni qo'shgan bo'lsa, `MoshinaPoyga` da W, A, S, D bilan haydaysiz.

---

## 2-bosqich: ikkinchi o'yinchi va ko'rsatkichlar

Branch: `ui/2-korsatkich`

### 2.1. 2-o'yinchi tugmalari

1.1 dagi jadvalning `player == 1` ustunini qo'shing.

### 2.2. drawHud

Fayl: `ui/hud.cpp`. Yuqoridagi 60 piksellik yo'lak (`HUD_H`) ko'rsatkichlar uchun, mashinalar u yerga chiqmaydi.

Har o'yinchining bloki bir xil, faqat boshlanish joyi boshqa: 1-o'yinchida `x = 20`, 2-o'yinchida `x = 860`. Shuning uchun `drawPlayer(d, i, x)` nomli bitta yordamchi funksiya yozib, ikki marta chaqiring.

| Nima | Joyi | O'lchami | Rang |
|---|---|---|---|
| Qora yo'lak (bir marta) | 0, 0 | 1280 x 60 | `{22, 24, 30, 255}` |
| Ism: `1-O'YINCHI` yoki `2-O'YINCHI` | x, 8 | 20 | `PLAYER_COLOR[i]` |
| Tezlik: `210 km/soat` | x + 150, 34 | 20 | `RAYWHITE` |
| `NITRO` yozuvi | x + 290, 12 | 10 | `LIGHTGRAY` |
| Nitro idishi | x + 290, 30 | 110 x 16 | `{60, 64, 72, 255}` |
| Nitro zaxirasi | x + 290, 30 | (110 * nitro / 100) x 16 | yonganda `ORANGE`, aks holda `SKYBLUE` |

Tezlik soni: `(int)(length(c.vel) * 0.6f)`. Shunda eng katta tezlik 210 km/soat bo'lib ko'rinadi. Matn: `TextFormat("%d km/soat", speed)`.

### Tayyor belgisi

- `SoxtaPoyga` da ikkala blok ko'rinadi, 1-o'yinchining nitrosi yonganda ko'rsatkich to'q sariq bo'ladi.
- `MoshinaPoyga` da ikki kishi birga haydaydi va 6 ta tugma birga bosilganda hammasi ishlaydi. Ba'zi klaviaturalar buni sezmaydi, shuning uchun hozir tekshiring.

---

## 3-bosqich: aylana, vaqt va ogohlantirishlar

Branch: `ui/3-aylana`

### 3.1. timeText

Fayl: `ui/hud.cpp`. Soniyani `1:02.3` ko'rinishiga keltiradi:

```cpp
const char* timeText(float seconds) {
    if (seconds < 0 || seconds >= NO_TIME) return "--:--";
    int tenths = (int)(seconds * 10);
    return TextFormat("%d:%02d.%d", tenths / 600, tenths / 10 % 60, tenths % 10);
}
```

Avval o'ndan bir soniyaga aylantirish muhim. Aks holda 59.97 soniya `0:60.0` bo'lib chiqadi.

### 3.2. Qolgan ko'rsatkichlar

| Nima | Joyi | O'lchami | Rang | Qachon |
|---|---|---|---|---|
| `Aylana 2/5` | x, 34 | 20 | `RAYWHITE` | Doim. Sonlar: `currentLap(c)` va `LAPS` |
| `1-o'rin` yoki `2-o'rin` | x + 150, 8 | 20 | 1-o'rin `GOLD`, 2-o'rin `GRAY` | `d.leader` -1 bo'lmasa |
| `TESKARI YO'NALISH!` | x, 66 | 24 | `YELLOW` | `c.wrongWay` bo'lsa |
| Poyga vaqti | o'rtada, y = 10 | 40 | `RAYWHITE` | Doim: `timeText(d.raceTime)` |
| `Qolgan vaqt: 12` | o'rtada, y = 66 | 24 | `YELLOW` | `d.finishTimer > 0`. Son: `(int)ceilf(d.finishTimer)` |

O'rtaga yozish uchun matn enini `MeasureText(text, size)` bilan o'lchab, yarmini `SCREEN_W / 2` dan ayiring.

### 3.3. Yo'lga qaytaruvchi strelka

Fayl: `ui/draw.cpp`, `drawCars` ichida. Poyga paytida mashina o'tda bo'lsa (`!c.onRoad`) va hali marraga yetmagan bo'lsa, navbatdagi chiziqni ko'rsating:

```cpp
        if (d.state == State::Race && !c.onRoad && c.finishTime < 0) {
            Vec2 to = checkLines()[c.passed % LINES].center - c.pos;
            float angle = atan2f(to.y, to.x);
            Vector2 tip = {c.pos.x + cosf(angle) * 34, c.pos.y + sinf(angle) * 34};
            DrawPoly(tip, 3, 9, angle * RAD2DEG, YELLOW);
        }
```

### Tayyor belgisi

- `SoxtaPoyga` da vaqt yuradi, aylana oshadi, 6-8 soniyada "TESKARI YO'NALISH!", 10-12 soniyada 2-o'yinchi yonida sariq strelka chiqadi.

---

## 4-bosqich: menyu, sanoq, pauza, natija

Branch: `ui/4-menyu`

Qaysi holatda qaysi oyna chizilishi `main.cpp` da tayyor. Siz faqat oynalarning o'zini chizasiz. `centered(text, y, size, color)` funksiyasi `menu.cpp` da bor, matnni o'rtaga yozadi.

Orqadagi trassani qoraytirish uchun: `DrawRectangle(0, 0, SCREEN_W, SCREEN_H, Fade(BLACK, 0.6f))`.

### 4.1. handleMenuKeys

Fayl: `ui/input.cpp`.

| Holat | Tugma | Nima chaqiriladi |
|---|---|---|
| `Menu` | Enter | `game.startRace()` |
| `Race` | Esc | `game.pause()` |
| `Pause` | Esc | `game.resume()` |
| `Pause` | M | `game.backToMenu()` |
| `Result` | Enter | `game.startRace()` |
| `Result` | Esc | `game.backToMenu()` |

Hammasini bitta `switch (game.data().state)` ichida yozing. Alohida-alohida `if` yozsangiz, bitta Esc avval pauza qiladi, keyin shu zahoti davom ettirib yuboradi.

### 4.2. drawMenu

Skeletdagi uch qator vaqtinchalik yozuvni o'chirib, o'rniga:

| Nima | Joyi | O'lchami | Rang |
|---|---|---|---|
| Qoraytirish, 0.6 | butun oyna | | |
| `MOSHINA POYGA` | o'rtada, y = 100 | 90 | `GOLD` |
| `Ikki kishilik poyga, 5 aylana` | o'rtada, y = 205 | 24 | `RAYWHITE` |
| Tugmalar qutisi, 2 ta | x = 220 va 660, y = 270 | 400 x 220 | `{28, 31, 38, 230}` |
| Quti sarlavhasi: o'yinchi nomi | quti x + 24, 288 | 24 | `PLAYER_COLOR[i]` |
| 5 ta amal: Gaz, Tormoz, Chapga, O'ngga, Nitro | quti x + 24, 328 + qator * 30 | 20 | `LIGHTGRAY` |
| Shu amallarning tugmasi | quti x + 170, o'sha y | 20 | `RAYWHITE` |
| `Rekord: poyga 0:57.1, aylana 0:10.9` | o'rtada, y = 520 | 24 | `SKYBLUE` |
| `ENTER - boshlash` | o'rtada, y = 590 | 36 | `RAYWHITE` |

- Quti burchaklari yumaloq bo'lsin: `DrawRectangleRounded({(float)x, 270, 400, 220}, 0.08f, 8, Color{28, 31, 38, 230})`.
- Rekord faqat `record.bestRace < NO_TIME` bo'lsa yoziladi.
- `ENTER` yozuvi miltillashi uchun: `if (fmod(GetTime(), 1.0) < 0.65)`.

### 4.3. drawCountdown

| Qachon | Matn | Joyi | O'lchami | Rang |
|---|---|---|---|---|
| `Countdown` holati | `(int)ceilf(d.countdown)`: 3, 2, 1 | y = 260 | 200 | `GOLD` |
| `Race` holati va `d.raceTime < 1` | `START!` | y = 300 | 120 | `GREEN` |

Yozuv aniq ko'rinishi uchun avval xuddi shu matnni 5 piksel pastroqda `Fade(BLACK, 0.6f)` bilan chizing, bu soya bo'ladi.

### 4.4. drawPause

Qoraytirish 0.6. `PAUZA` (y = 230, 90, `RAYWHITE`), `Esc - davom etish` (y = 360, 28, `LIGHTGRAY`), `M - menyuga chiqish` (y = 405, 28, `LIGHTGRAY`).

### 4.5. drawResult

Qoraytirish 0.72. Sarlavha y = 100 da, o'lchami 70:

- `d.winner` 0 yoki 1 bo'lsa: `1-O'YINCHI YUTDI!` yoki `2-O'YINCHI YUTDI!`, g'olib rangida.
- -1 bo'lsa: `DURANG!`, `RAYWHITE`.

Jadval ustunlari x = 250, 470, 700, 960. Sarlavhalar y = 230 da (22, `GRAY`), o'yinchilar y = 270 va 314 da (28):

| O'yinchi | Vaqt | Eng yaxshi aylana | G'alaba |
|---|---|---|---|
| `1-o'yinchi`, o'z rangida | `finishTime >= 0` bo'lsa `timeText(...)`, aks holda `yetib kelmadi` | `timeText(c.bestLap)` | `d.wins[i]` |

Pastida:

- `newRecord` bo'lsa: `YANGI REKORD!` (y = 390, 40, `GOLD`). Aks holda rekord bor bo'lsa: `Rekord: 0:57.1` (y = 398, 24, `SKYBLUE`).
- `Enter - revansh        Esc - menyu` (y = 500, 28, `LIGHTGRAY`). Faqat `d.resultTime > RESULT_LOCK` bo'lganda chizing, undan oldin Enter baribir ishlamaydi.

### Tayyor belgisi

- `SoxtaPoyga` da menyudan natijagacha o'tiladi, revansh va menyuga qaytish ishlaydi.
- Ikkinchi poygada natijada "yetib kelmadi" chiqadi.
- Esc pauza qiladi va oynani yopmaydi.

---

## 5-bosqich: ovoz, rekord, bezak

Branch: `ui/5-ovoz`

### 5.1. Ovoz

Fayl: `ui/sound.cpp`. Ovoz fayli kerak emas, to'lqinni kod bilan hisoblaymiz. Shuning uchun o'yin bitta `.exe` bo'lib qoladi.

```cpp
static Sound toSound(std::vector<short>& samples) {
    Wave wave = {};
    wave.frameCount = (unsigned int)samples.size();
    wave.sampleRate = 44100;
    wave.sampleSize = 16;
    wave.channels = 1;
    wave.data = samples.data();
    return LoadSoundFromWave(wave);    // raylib ma'lumotni o'ziga nusxalab oladi
}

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
```

`makeTone` balandligi `from` dan `to` gacha o'zgaradigan tovush yasaydi. Urilish uchun `makeNoise(seconds, volume)` ni o'zingiz yozing: xuddi shunday, faqat `sinf(phase)` o'rniga `GetRandomValue(-32000, 32000)` dan tasodifiy son olinadi.

| Hodisa | Ovoz |
|---|---|
| `CountBeep` | `makeTone(440, 440, 0.18f, 0.5f)` |
| `Go` | `makeTone(880, 880, 0.5f, 0.5f)` |
| `Lap` | `makeTone(660, 990, 0.25f, 0.4f)` |
| `NitroOn` | `makeTone(180, 520, 0.45f, 0.35f)` |
| `Finish` | `makeTone(520, 1040, 0.9f, 0.5f)` |
| `Hit` | `makeNoise(0.2f, 0.6f)`, balandligi `SetSoundVolume(hit, 0.3f + 0.7f * e.strength)` |

1. `initSounds`: `InitAudioDevice()`, keyin hamma ovozni bir marta yasab, `static Sound` o'zgaruvchilarda saqlang.
2. `playSounds`: har hodisa uchun mos ovozni `PlaySound` bilan chaling.
3. `closeSounds`: har biri uchun `UnloadSound`, oxirida `CloseAudioDevice()`.

Ovozni har safar qaytadan yasamang, o'yin sekinlashadi.

### 5.2. Rekord

Fayl: `ui/save.cpp`. Rekord o'yin papkasida emas, foydalanuvchining sozlamalar papkasida turadi. Shunda `.exe` ni istalgan joydan ochish mumkin:

```cpp
namespace fs = std::filesystem;

static fs::path recordPath() {
    const char* appdata = std::getenv("APPDATA");    // Windows
    const char* home = std::getenv("HOME");          // Linux
    fs::path dir = appdata ? fs::path(appdata) : home ? fs::path(home) / ".local/share" : fs::path(".");
    return dir / "MoshinaPoyga" / RECORD_FILE;
}
```

- **`loadRecord`**: `std::ifstream` bilan ikkita son o'qing, avval aylana, keyin poyga. Fayl yo'q, buzilgan yoki son 0 dan katta bo'lmasa, bo'sh `Record{}` qaytaring.
- **`saveRecord`**: papkani `fs::create_directories(papka, error)` bilan yarating. `std::error_code error` bering, shunda papka yaratilmasa ham o'yin yopilib qolmaydi. Keyin ikkita sonni alohida qatorga yozing.
- **`updateRecord`**: ikkala mashinaning `bestLap` va `finishTime` ini tekshiring (`finishTime` -1 bo'lsa hisobga olmang). Biror natija rekorddan yaxshi bo'lsa, `r` ni yangilang, `saveRecord(r)` ni chaqiring va `true` qaytaring.

### 5.3. Nitro alangasi

`drawCars` da g'ildiraklardan oldin:

```cpp
        if (c.boosting) {
            float flame = (float)GetRandomValue(8, 18);
            part(c, -CAR_LEN / 2 - flame / 2, 0, flame, 8, ORANGE);
            part(c, -CAR_LEN / 2 - flame / 4, 0, flame / 2, 4, YELLOW);
        }
```

### 5.4. Sirpanish izi

Fayl: `ui/draw.cpp`. Izlar ro'yxati: `struct Mark { Vec2 pos; float life; };` va `static std::vector<Mark> marks;`

`updateSkids(d, dt)`:

1. Pauzada hech narsa qilmang.
2. Menyu yoki sanoqda ro'yxatni tozalang.
3. Har bir izning `life` qiymatidan `dt / 4` ni ayiring, 0 dan kichiklarini o'chiring. Shunda iz 4 soniyada yo'qoladi.
4. Poygada, mashina yo'lda bo'lsa va yon tezligi 100 dan katta bo'lsa, orqa g'ildiraklar joyiga ikkita iz qo'shing (`life = 1`). Oldinga yo'nalish `f = {cosf(c.angle), sinf(c.angle)}`, yon yo'nalish `r = {-f.y, f.x}`, yon tezlik `fabsf(dot(c.vel, r))`. G'ildiraklar: `c.pos - f * 10 + r * 8` va `c.pos - f * 10 - r * 8`.

`drawSkids()`: har izni `DrawCircleV` bilan chizing, radiusi 2.5, rangi `Fade(BLACK, 0.35f * m.life)`.

`SoxtaPoyga` da mashinalar sirpanmaydi, izni `MoshinaPoyga` da sinang.

### Tayyor belgisi

- Sanoqda 3 ta signal va START ovozi eshitiladi, aylana va marra ovozi bor.
- O'yinni yopib qayta ochsangiz, menyuda rekord turadi.
- Tez burilishda asfaltda iz qoladi va sekin yo'qoladi.

---

## 6-bosqich: sozlash va chiqarish

Back end dasturchi bilan birga 10 ta poyga o'ynang. Sizning ishingiz: yozuvlar aniq o'qiladimi, ranglar ajralib turadimi, ovoz juda baland emasmi.

Keyin [README.md](README.md) dagi "`.exe` yig'ish" bo'limi bo'yicha `MoshinaPoyga.exe` ni yig'ib, hech narsa o'rnatilmagan Windows kompyuterida ochib ko'ring.

## Ko'p uchraydigan xatolar

- **Mashina noto'g'ri tomonga qaragan.** `RAD2DEG` ga ko'paytirish unutilgan.
- **Chizilgan narsa ko'rinmaydi.** Uning ustiga keyin boshqa narsa chizilgan. Tartibni tekshiring.
- **Uchburchak chiqmaydi.** `DrawTriangle` nuqtalar tartibiga qaraydi. O'rniga `DrawPoly(markaz, 3, radius, gradus, rang)` ishlating.
- **Tugma bir bosishda ikki marta ishlaydi.** Menyuda `IsKeyDown` emas, `IsKeyPressed` kerak.
- **`TextFormat` dagi eski matn o'zgarib qoladi.** U faqat oxirgi 4 ta matnni saqlaydi. Natijani darrov chizing, o'zgaruvchida uzoq saqlamang.

## Pull Request oldidan

- [ ] `SoxtaPoyga` da shu bosqichning "Tayyor belgisi" to'liq ishlaydi
- [ ] Back end tomoni tayyor bo'lsa, `MoshinaPoyga` da ham sinaldi
- [ ] Yig'ishda ogohlantirish (warning) chiqmaydi
- [ ] Faqat `ui/` o'zgargan
- [ ] Back end'dan yangi maydon kerak bo'lsa, avval kelishilgan va `types.h` alohida Pull Request'da o'zgargan
