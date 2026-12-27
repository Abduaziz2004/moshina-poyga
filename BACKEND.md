# Back end dasturchi uchun qo'llanma

Siz o'yinning mantig'ini yozasiz: mashina qanday yuradi, qanday to'qnashadi, aylana qachon hisoblanadi va kim yutadi. Hamma ishingiz `core/` papkasida. Ekranga hech narsa chizmaysiz, buni front end dasturchi qiladi.

**Asosiy qoida:** `core/` ichida `raylib.h` ulanmaydi. Shunda mantiqni oyna ochmasdan, testlar bilan tekshirasiz.

## Boshlash

[README.md](README.md) dagi "O'rnatish" bo'limini bajaring, keyin testlarni ishga tushiring:

```bash
cmake -B build
cmake --build build
./build/test_core 1
```

Raqam bosqichni bildiradi: `test_core 1` faqat 1-bosqichni, `test_core 3` esa 1, 2 va 3-bosqichni tekshiradi. Boshida ko'p qatorda `XATO` chiqadi, bu normal. Kod yozganingiz sari ular `OK` ga aylanadi.

Kodni o'zgartirgandan keyin faqat ikkinchi va uchinchi buyruqni qaytarasiz.

## Fayllaringiz

| Fayl | Ichida nima bor | Holati |
|---|---|---|
| `core/types.h` | Umumiy turlar va o'lchamlar | Tayyor, faqat kelishib o'zgaradi |
| `core/track.h` | Trassa ma'lumotlari | Tayyor, faqat kelishib o'zgaradi |
| `core/game.h` | `Game` klassi, front end shuni chaqiradi | `public` qismi tayyor, `private` qismi sizniki |
| `core/track.cpp` | Trassa shakli va nazorat chiziqlari | Tayyor, faqat `nearestRoad` ni siz yozasiz |
| `core/car.cpp` | Harakat, aylana, nitro | Siz yozasiz: 1, 3 va 5-bosqich |
| `core/collision.cpp` | To'qnashuv va devor | Siz yozasiz: 2-bosqich |
| `core/bot.cpp` | Kompyuter raqib | Siz yozasiz: 7-bosqich |
| `core/game.cpp` | Holatlar va har qadamdagi tartib | Siz yozasiz: hamma bosqichda |
| `tests/test_core.cpp` | 131 ta test | Tayyor. Xato topsangiz, yangi test qo'shing |

Yoziladigan har bir joyda `TODO`, bosqich raqami va shu qo'llanmadagi bo'lim nomi bor.

## Front end sizdan nima kutadi

Front end har kadrda `game.data()` ni o'qiydi. Quyidagilar doim to'g'ri turishi kerak:

| Maydon | Qiymati |
|---|---|
| `state` | Hozirgi holat: `Menu`, `Countdown`, `Race`, `Pause`, `Result` |
| `countdown` | Sanoqda 3 dan 0 gacha kamayadi |
| `raceTime` | Poyga vaqti, soniya. Pauzada to'xtaydi |
| `finishTimer` | Hech kim marraga yetmagan bo'lsa 0, birinchi marradan keyin 15 dan kamayadi |
| `resultTime` | Natija oynasi ochilganidan beri o'tgan vaqt |
| `leader` | Kim oldinda: 0, 1 yoki -1 (teng) |
| `winner` | Kim yutdi: 0, 1 yoki -1 (durang) |
| `wins[2]` | G'alabalar soni |
| `bot` | 2-mashinani kim haydaydi: `Bot::Off` (odam), `Easy`, `Normal`, `Hard` |
| `track` | Tanlangan trassa raqami. Nomi: `trackName(d.track)` |
| `cars[2]` | Ikki mashina. Maydonlari `types.h` da izohlangan |

Ovozlar uchun hodisalar yuborasiz, masalan `events.push_back({EventType::Lap, i, 0});`

| Hodisa | Qachon qo'shiladi | `player` |
|---|---|---|
| `CountBeep` | Sanoqda 3, 2 va 1 chiqqanda, jami 3 marta | -1 |
| `Go` | Poyga boshlanganda | -1 |
| `Hit` | Mashinalar bir-biriga yoki devorga 40 dan katta tezlikda urilganda. `strength` = tezlik / 400, ko'pi bilan 1 | -1, devorda 0 yoki 1 |
| `Lap` | O'yinchi 1, 2, 3 yoki 4-aylanani tugatganda | 0 yoki 1 |
| `NitroOn` | Nitro yonganda. Yonib turganda takrorlanmaydi | 0 yoki 1 |
| `Finish` | O'yinchi marraga yetganda | 0 yoki 1 |

## Bosqichlar

Har bosqich bitta branch va bitta Pull Request. Git buyruqlari [README.md](README.md) da.

| Bosqich | Nima yozasiz | Qanday tekshirasiz |
|---|---|---|
| 1 | `nearestRoad`, `moveCar`, `Game` ning birinchi ko'rinishi | `test_core 1` |
| 2 | `collide`, `hitWalls` | `test_core 2` |
| 3 | `checkLine`, `isAhead`, teskari yo'nalish | `test_core 3` |
| 4 | Sanoq, pauza, marra, g'olib, revansh | `test_core 4` |
| 5 | `updateNitro` va chidamlilik | `test_core` (hammasi) |
| 6 | Sozlash, front end dasturchi bilan birga | 10 ta poyga o'ynash |
| 7 | Yangi trassalar, havo izi, statistika, kompyuter raqib | `test_core 7` |

---

## 1-bosqich: mashina yuradi

Branch: `core/1-harakat`

### 1.1. nearestRoad

Fayl: `core/track.cpp`. Berilgan nuqtadan yo'lning o'rta chizig'igacha masofani va shu joydagi yo'l yo'nalishini topadi. Mashina yo'lda yoki o'tda ekani shundan bilinadi.

`roadPoints()` 288 ta nuqta beradi. Har ikki qo'shni nuqta bitta kichik bo'lak. Hamma bo'lakni aylanib chiqib, eng yaqinini toping:

1. Bo'lakning boshi `a = pts[i]`, oxiri `pts[(i + 1) % pts.size()]`. `%` oxirgi nuqtani birinchisiga ulaydi, chunki trassa yopiq.
2. `ab` vektorini hisoblang: oxiri minus boshi.
3. `p` ning bo'lakdagi o'rnini toping: `t = dot(p - a, ab) / dot(ab, ab)`. Keyin `std::clamp(t, 0.0f, 1.0f)` bilan 0 va 1 orasiga keltiring.
4. Bo'lakdagi eng yaqin nuqta `a + ab * t`. Undan `p` gacha masofani `length` bilan o'lchang.
5. Masofa hozirgacha topilganidan kichik bo'lsa, natijadagi `distance` va `dir` ni yangilang. `dir = ab * (1 / length(ab))`.

`distance` boshida juda katta son bo'lsin (`1e9f`), aks holda birinchi taqqoslash ishlamaydi.

### 1.2. moveCar

Fayl: `core/car.cpp`. Bitta mashinani bitta qadamga (1/60 soniya) suradi.

Mashina tezligi ikki qismga bo'linadi: `vf` oldinga, `vr` yonga. Yon tezlik asta so'nadi, shu tufayli mashina burilishda biroz sirpanadi.

```cpp
void moveCar(Car& c, PlayerInput in, float dt) {
    // 1. Burilish: turgan mashina burilmaydi, orqaga yurganda teskari buriladi
    Vec2 f = {std::cos(c.angle), std::sin(c.angle)};
    float steer = (in.right ? 1.0f : 0.0f) - (in.left ? 1.0f : 0.0f);
    c.angle += TURN * steer * std::clamp(dot(c.vel, f) / TURN_SPEED, -1.0f, 1.0f) * dt;

    // 2. Tezlikni yangi yo'nalish bo'yicha ikkiga ajratish
    f = {std::cos(c.angle), std::sin(c.angle)};
    Vec2 r = {-f.y, f.x};
    float vf = dot(c.vel, f);    // oldinga
    float vr = dot(c.vel, r);    // yonga

    // 3. Tormoz gazdan ustun, nitro faqat yo'lda ishlaydi
    c.boosting = in.gas && !in.brake && in.nitro && c.nitro > 0 && c.onRoad;
    float acc = 0;
    if (in.brake) {
        if (vf > 0) vf = std::max(0.0f, vf - BRAKE * dt);
        else acc = -REVERSE;
    } else if (in.gas) {
        acc = c.boosting ? ACC * NITRO_POWER : ACC;
    }

    // 4. Qarshilik va yon sirpanish
    vf += (acc - (c.onRoad ? DRAG : DRAG_GRASS) * vf) * dt;
    vr *= std::exp(-(c.onRoad ? GRIP : GRIP_GRASS) * dt);

    // 5. Yangi tezlik va joy
    c.vel = f * vf + r * vr;
    c.pos = c.pos + c.vel * dt;
}
```

- Burchak **radianda**: 0 o'ngga qaraydi. Ekranda y pastga o'sadi, shuning uchun burchak oshsa, mashina o'ngga buriladi.
- Eng katta tezlik alohida yozilmagan, u `ACC / DRAG` dan kelib chiqadi: 420 / 1.2 = 350.
- Nitro zaxirasi bu yerda kamaymaydi. Uni 5-bosqichda `updateNitro` qiladi.

### 1.3. Game ning birinchi ko'rinishi

Fayl: `core/game.cpp`. Hozircha sanoq yo'q, Enter bosilishi bilan poyga boshlanadi. Shu funksiyalarni to'ldiring:

```cpp
void Game::startRace() {
    placeCars();
    d.raceTime = 0;
    d.state = State::Race;    // sanoq 4-bosqichda qo'shiladi
}

void Game::update(PlayerInput p1, PlayerInput p2, float dt) {
    if (d.state == State::Race) updateRace(p1, p2, dt);
}

void Game::placeCars() {
    const Line& start = checkLines()[0];
    for (int i = 0; i < 2; i++) {
        float side = (i == 0) != swapGrid ? -1.0f : 1.0f;
        Car c;
        c.pos = start.center - start.dir * 40 + start.normal * (25 * side);
        c.prev = c.pos;
        c.angle = std::atan2(start.dir.y, start.dir.x);
        d.cars[i] = c;
        wrongTime[i] = 0;
    }
}

void Game::updateRace(PlayerInput p1, PlayerInput p2, float dt) {
    PlayerInput inputs[2] = {p1, p2};

    for (int i = 0; i < 2; i++) {
        Car& c = d.cars[i];
        c.prev = c.pos;
        c.onRoad = nearestRoad(c.pos).distance <= ROAD_HALF;
    }
    for (int i = 0; i < 2; i++) moveCar(d.cars[i], inputs[i], dt);

    d.raceTime += dt;
}
```

Avval ikkala mashina uchun `prev` va `onRoad` yoziladi, keyin ikkalasi harakatlanadi. Shunda 1-o'yinchi ustunlik olmaydi.

`swapGrid` start joylarini almashtiradi. Uni 4-bosqichda ishlatasiz.

### Tayyor belgisi

- `./build/test_core 1` da 17 ta testning hammasi `OK`.
- Front end ham 1-bosqichni tugatgan bo'lsa, `./build/MoshinaPoyga` da Enter bosib mashinani haydab ko'rasiz.

---

## 2-bosqich: to'qnashuv va devor

Branch: `core/2-toqnashuv`

### 2.1. collide

Fayl: `core/collision.cpp`. Har mashina radiusi 15 piksel (`CAR_R`) bo'lgan doira deb olinadi. Doiralar ustma-ust tushsa, ular ajratiladi va bir-birini turtadi.

```cpp
float collide(Car& a, Car& b) {
    Vec2 d = b.pos - a.pos;
    float dist = length(d);
    if (dist >= 2 * CAR_R) return 0;
    Vec2 n = dist > 0.001f ? d * (1 / dist) : Vec2{1, 0};

    float push = (2 * CAR_R - dist) / 2;     // ustma-ust tushgan qismini ajratish
    a.pos = a.pos - n * push;
    b.pos = b.pos + n * push;

    float vn = dot(b.vel - a.vel, n);        // manfiy bo'lsa, yaqinlashyapti
    if (vn >= 0) return 0;
    float j = -(1 + BOUNCE) * vn / 2;
    a.vel = a.vel - n * j;
    b.vel = b.vel + n * j;
    return -vn;
}
```

- `Vec2{1, 0}` ikki mashina aynan bitta nuqtada bo'lgan holat uchun. Usiz nolga bo'lish chiqadi.
- Bittasi yo'qotgan tezlikni ikkinchisi oladi, shuning uchun tezliklar yig'indisi o'zgarmaydi.
- Funksiya urilish tezligini qaytaradi. Undan ovoz balandligi chiqadi.

### 2.2. hitWalls

Fayl: `core/collision.cpp`. Mashina markazi shu chegaradan chiqmaydi:

| O'q | Eng kichik | Eng katta |
|---|---|---|
| x | `CAR_R` = 15 | `SCREEN_W - CAR_R` = 1265 |
| y | `HUD_H + CAR_R` = 75 | `SCREEN_H - CAR_R` = 705 |

Mashina chegaradan chiqsa:

1. Joyini chegaraga qaytaring.
2. Shu o'qdagi tezlikni ichkariga qarating va `WALL_BOUNCE` (0.3) ga ko'paytiring. Chap devorda `vel.x = std::fabs(vel.x) * WALL_BOUNCE`, o'ng devorda shuning oldiga minus qo'yiladi. y uchun ham xuddi shunday.

`-vel.x` yozmang, `std::fabs` ishlating. Aks holda devorga tegib turgan mashina har qadamda yo'nalishini almashtirib, titrab qoladi.

x va y uchun ish bir xil, shuning uchun bitta yordamchi funksiya yozib, uni ikki marta chaqirish qulay.

### 2.3. updateRace ga qo'shish

`moveCar` dan keyin, `d.raceTime += dt` dan oldin:

```cpp
    float speed = collide(d.cars[0], d.cars[1]);
    if (speed > 40) events.push_back({EventType::Hit, -1, std::min(1.0f, speed / 400)});
    for (int i = 0; i < 2; i++) {
        float speed = hitWalls(d.cars[i]);
        if (speed > 40) events.push_back({EventType::Hit, i, std::min(1.0f, speed / 400)});
    }
```

`hitWalls` devorga urilish tezligini qaytaradi, tegmagan bo'lsa 0.

### Tayyor belgisi

- `./build/test_core 2` da hammasi `OK`.
- Haqiqiy o'yinda ikki mashina bir-birini turtadi va ekrandan chiqib ketmaydi.

---

## 3-bosqich: aylana hisobi

Branch: `core/3-aylana`

### 3.1. checkLine

Fayl: `core/car.cpp`. Trassada 9 ta nazorat chizig'i bor, 0-chiziq start va marra. Mashina ularni faqat tartib bilan kesishi kerak.

Hamma hisob bitta butun songa tayanadi: `passed`, ya'ni tartib bilan kesilgan chiziqlar soni.

```cpp
void checkLine(Car& c, float raceTime, float dt) {
    const Line& ln = checkLines()[c.passed % LINES];    // faqat navbatdagi chiziq
    float s0 = dot(c.prev - ln.center, ln.dir);
    float s1 = dot(c.pos - ln.center, ln.dir);
    if (!(s0 < 0 && s1 >= 0)) return;                   // to'g'ri yo'nalishda kesmadi

    float t = s0 / (s0 - s1);                           // kesgan lahza, 0..1
    Vec2 hit = c.prev + (c.pos - c.prev) * t;
    if (std::fabs(dot(hit - ln.center, ln.normal)) > ROAD_HALF + 40) return;

    float now = raceTime + t * dt;
    if (c.passed % LINES == 0) {                        // start/marra chizig'i
        if (c.passed > 0) c.bestLap = std::min(c.bestLap, now - c.lapStart);
        c.lapStart = now;
    }
    c.passed++;
    if (c.passed == LAPS * LINES + 1) c.finishTime = now;
}
```

- `s0` va `s1` mashina chiziqning qaysi tomonida ekanini bildiradi: manfiy bo'lsa orqasida, musbat bo'lsa oldida.
- Faqat navbatdagi chiziq tekshiriladi. Shuning uchun oldinga-orqaga yurib yoki yo'lni kesib o'tib aylana "yig'ib" bo'lmaydi.
- Marra 45 da emas, 46 da: mashinalar start chizig'i orqasida turadi va uni birinchi kesish 1-aylanani boshlaydi.
- `t` tufayli ikki mashina bitta qadamda yetib kelsa ham, kim oldin kelgani bilinadi.

### 3.2. isAhead

Fayl: `core/car.cpp`. `a` mashina `b` dan oldinda bo'lsa `true` qaytaradi:

1. `passed` lari har xil bo'lsa, kattasi oldinda.
2. Teng bo'lsa, navbatdagi chiziq markazini oling: `checkLines()[a.passed % LINES].center`. Unga yaqinroq mashina oldinda.
3. Masofalar ham teng bo'lsa, `false`.

### 3.3. updateRace ga qo'shish

Eng boshida kim oldinda ekanini aniqlang:

```cpp
    d.leader = isAhead(d.cars[0], d.cars[1]) ? 0 : isAhead(d.cars[1], d.cars[0]) ? 1 : -1;
```

`hitWalls` dan keyin chiziqlarni tekshiring:

```cpp
    for (int i = 0; i < 2; i++) {
        Car& c = d.cars[i];
        if (c.finishTime >= 0) continue;
        int before = c.passed;
        checkLine(c, d.raceTime, dt);
        if (c.finishTime >= 0) events.push_back({EventType::Finish, i, 0});
        else if (c.passed != before && c.passed > 1 && (c.passed - 1) % LINES == 0)
            events.push_back({EventType::Lap, i, 0});
    }
```

### 3.4. Teskari yo'nalish

`updateRace` ichida, chiziqlardan keyin, har mashina uchun:

1. Shu joydagi yo'l yo'nalishini oling: `nearestRoad(c.pos).dir`.
2. `dot(c.vel, dir) < -50` bo'lsa, mashina teskari ketyapti: `wrongTime[i] += dt`. Aks holda `wrongTime[i] = 0`.
3. `c.wrongWay = wrongTime[i] > 1`. Ya'ni ogohlantirish 1 soniyadan keyin yonadi.
4. Marraga yetgan mashinada `wrongWay` doim `false`.
5. Navbatdagi chiziq orqada qolgan bo'lsa (`missedLine`), yo'nalish teskari hisoblanadi: oldinga ketsa ogohlantiriladi, chiziqqa qaytsa ogohlantirish o'chadi. Busiz burilishni o'tdan kesib o'tgan o'yinchining aylanasi jimgina sanalmay qoladi.

### Tayyor belgisi

- `./build/test_core 3` da hammasi `OK`.
- Haqiqiy o'yinda aylana raqami start chizig'idan o'tganda oshadi, teskari yursangiz ogohlantirish chiqadi.

---

## 4-bosqich: to'liq o'yin

Branch: `core/4-holatlar`

### 4.1. Holatlar orasida o'tish

| Funksiya | Qaysi holatda ishlaydi | Nima qiladi |
|---|---|---|
| `startRace` | `Menu`, `Result` | Quyida |
| `pause` | faqat `Race` | `state = State::Pause` |
| `resume` | faqat `Pause` | `state = State::Race` |
| `backToMenu` | `Pause`, `Result` | `wins` ni nolga tushiradi, `swapGrid = false`, `state = State::Menu` |

Boshqa holatda chaqirilsa, funksiya hech narsa qilmasdan qaytadi. Bu muhim: Alt+Tab bosilganda front end `pause` ni har kadrda chaqiradi.

`startRace` ning to'liq ko'rinishi:

1. Holat `Menu` ham, `Result` ham bo'lmasa, qayting.
2. Holat `Result` va `resultTime < RESULT_LOCK` bo'lsa, qayting. Nitro uchun bosilgan Enter revanshni tasodifan boshlab yubormasin.
3. `placeCars()` ni chaqiring.
4. `countdown = 3`, `raceTime = 0`, `finishTimer = 0`, `leader = -1`, `winner = -1`.
5. `state = State::Countdown` qiling va birinchi `CountBeep` hodisasini qo'shing.

### 4.2. update

```cpp
void Game::update(PlayerInput p1, PlayerInput p2, float dt) {
    switch (d.state) {
        case State::Countdown: updateCountdown(dt); break;
        case State::Race: updateRace(p1, p2, dt); break;
        case State::Result: d.resultTime += dt; break;
        case State::Menu:
        case State::Pause: break;
    }
}
```

### 4.3. updateCountdown

1. Kamaytirishdan oldin `std::ceil(d.countdown)` ni eslab qoling.
2. `d.countdown` dan `dt` ni ayiring.
3. 0 yoki undan kichik bo'lsa: `countdown = 0`, `state = State::Race`, `Go` hodisasi.
4. Aks holda `std::ceil(d.countdown)` oldingisidan kichik bo'lsa (3 dan 2 ga yoki 2 dan 1 ga tushsa), `CountBeep` hodisasi.

### 4.4. Marra

`updateRace` da uchta o'zgarish:

1. Marraga yetgan mashinaga bo'sh tugma bering, u sekin to'xtaydi: `PlayerInput in = c.finishTime >= 0 ? PlayerInput{} : inputs[i];`
2. `collide` ni faqat ikkala mashina ham hali poygada bo'lsa chaqiring (`finishTime < 0`). Aks holda to'xtagan mashina yo'lni to'sib qo'yadi.
3. Eng oxirida, `d.raceTime += dt` dan keyin, poyga tugaganini tekshiring:
   - Ikkalasi ham yetib kelgan bo'lsa, `finishRace()`.
   - Faqat bittasi yetib kelgan bo'lsa: `finishTimer` 0 bo'lsa, uni `FINISH_WAIT` ga tenglang, aks holda undan `dt` ni ayiring. 0 yoki undan kichik bo'lib qolsa, `finishRace()`.

### 4.5. finishRace

1. G'olibni aniqlang. Faqat bittasi yetib kelgan bo'lsa, o'sha. Ikkalasi ham yetib kelgan bo'lsa, `finishTime` i kichigi. Farq 0.001 soniyadan kam bo'lsa, durang: -1.
2. Durang bo'lmasa, `wins[winner]` ni bittaga oshiring.
3. `finishTimer = 0`, `resultTime = 0`.
4. `leader = winner`, ikkala mashinada `boosting` va `wrongWay` ni `false` qiling. Aks holda natija oynasida nitro alangasi yoki ogohlantirish yonib qoladi.
5. `swapGrid = !swapGrid`: keyingi poygada start joylari almashadi.
6. `state = State::Result`.

### Tayyor belgisi

- `./build/test_core 4` da hammasi `OK`. Testdagi avtomat haydovchi poygani 45-80 soniyada tugatishi kerak.
- Haqiqiy o'yinda menyudan natijagacha to'liq poyga o'ynaladi va revansh ishlaydi.

---

## 5-bosqich: nitro va chidamlilik

Branch: `core/5-nitro`

### 5.1. updateNitro

Fayl: `core/car.cpp`. Zaxira shunday o'zgaradi:

| Holat | Soniyasiga |
|---|---|
| Nitro ishlayapti (`c.boosting`) | -40 |
| Yo'lda, oldinda yoki teng | +6 |
| Yo'lda, orqada (`behind`) | +9 |
| O'tda | o'zgarmaydi |

Har bir sonni `dt` ga ko'paytiring va natijani `std::clamp` bilan 0 va 100 orasida ushlang. Orqadagi o'yinchi nitroni tezroq yig'adi, bu unga quvib yetish uchun kichik yordam.

### 5.2. updateRace ga qo'shish

`moveCar` chaqirilgan sikl shu ko'rinishga keladi:

```cpp
    for (int i = 0; i < 2; i++) {
        Car& c = d.cars[i];
        bool was = c.boosting;
        PlayerInput in = c.finishTime >= 0 ? PlayerInput{} : inputs[i];
        if (!in.nitro) nitroEmpty[i] = false;
        if (nitroEmpty[i]) in.nitro = false;
        moveCar(c, in, dt);
        updateNitro(c, d.leader == 1 - i, dt);
        if (c.nitro <= 0) nitroEmpty[i] = true;
        if (c.boosting && !was) events.push_back({EventType::NitroOn, i, 0});
    }
```

`nitroEmpty[2]` `game.h` ning `private` qismida turadi va `placeCars` da `false` bo'ladi. Zaxira tugagach, tugma qo'yib yuborilmaguncha nitro qayta yonmaydi. Busiz tugma bosib turilsa, nitro har ikkinchi qadamda o'chib-yonadi: soniyasiga 30 ta `NitroOn` keladi va bo'sh zaxira bilan ham tezlik 350 o'rniga 412 bo'ladi.

### Tayyor belgisi

- `./build/test_core 5` da hammasi `OK`. Oxirgi testlar 20 daqiqa tasodifiy tugma bosadi va mashina chegaradan chiqmasligini tekshiradi.

---

## 6-bosqich: sozlash

Bu bosqichni front end dasturchi bilan birga qilasiz: 10 ta poyga o'ynang va qanday his qilganingizga qarab qiymatlarni o'zgartiring. Hammasi `core/car.cpp` boshida turadi.

| Nima yoqmadi | Nimani o'zgartirasiz |
|---|---|
| Mashina juda sekin yoki juda tez | `ACC`. Eng katta tezlik = `ACC / DRAG` |
| Burilishga ulgurmayapsiz | `TURN` ni oshiring, masalan 2.2 dan 2.6 ga |
| Mashina juda ko'p sirpanadi | `GRIP` ni oshiring, masalan 4 dan 6 ga |
| Nitro sezilmayapti | `NITRO_POWER` ni oshiring |
| Orqadagi o'yinchi yetib ololmayapti | `updateNitro` dagi 9 ni oshiring |

Bittadan o'zgartiring va har safar sinab ko'ring. 1-bosqich testlari aniq sonlarni kutadi (350, 140, 472.5), shuning uchun `ACC`, `DRAG` yoki `NITRO_POWER` o'zgarsa, testdagi sonlarni ham yangilang.

---

## 7-bosqich: yangiliklar

Branch: `core/7-yangiliklar`. Bu bosqich eski kodni buzmaydi: `setBot` va `setTrack` chaqirilmasa, o'yin avvalgidek ikki kishilik va birinchi trassada bo'ladi.

### 7.1. Trassalar

Fayl: `core/track.cpp`, `SHAPES` ro'yxati.

| Raqam | Nomi | Xususiyati | Qiyin bot vaqti |
|---|---|---|---|
| 0 | Vodiy | Birinchi trassa, o'rtacha | 52 soniya |
| 1 | Tezkor halqa | Keng va tez burilishlar, nitro va havo izi uchun | 43 soniya |
| 2 | Ilon izi | Ketma-ket chap-o'ng burilishlar | 50 soniya |

Yangi trassa qo'shish uchun ro'yxatga nom va 18 ta nuqta yozasiz, `trackCount()` o'zi ko'payadi. Keyin `./build/test_core 7 7` ni ishga tushiring. U yo'l oynadan chiqmasligini, ustma-ust tushmasligini, burilish juda keskin emasligini va bot marraga yetishini tekshiradi. "3 ta trassa bor" testidagi sonni ham yangilang.

### 7.2. Havo izi

Fayl: `core/car.cpp`, `inDraft`. Raqibning ortida 150 pikselgacha, u bilan bir chiziqda ketayotgan mashinaning gazi 1.12 marta kuchayadi: eng katta tezlik 350 o'rniga 392. Ikkala mashina ham 200 dan tez yurishi va orqadagisi yo'lda bo'lishi kerak. Holat `c.drafting` da turadi.

### 7.3. Statistika

| Maydon | Qiymati |
|---|---|
| `c.lapTimes[k]` | `k + 1`-aylana vaqti, soniya. Tugamagan bo'lsa 0 |
| `c.topSpeed` | Poygadagi eng katta tezlik, piksel/soniya. Ekranda 0.6 ga ko'paytiriladi |

### 7.4. Kompyuter raqib

Fayl: `core/bot.cpp`. `botInput` 2-mashina uchun tugmalarni "bosadi" va oddiy `PlayerInput` qaytaradi. Qolgan hamma narsa odamniki bilan bir xil, botda yashirin tezlik yoki tekin nitro yo'q.

1. Oldindagi burilishlarga qarab xavfsiz tezlikni hisoblaydi va o'z vaqtida tormozlaydi.
2. Sekin raqibni quvib o'tadi: tomonni bir marta tanlaydi va o'tib bo'lguncha o'zgartirmaydi.
3. Devorga tiqilsa, orqaga yurib chiqadi. Chiziqni o'tkazib yuborsa, qaytib kesadi.

Darajalar `skillOf` ichida, har biri bitta qator: eng katta tezlik, burilishdagi jasorat, nitro, ichki yo'lak, quvib o'tish. Bot juda kuchli yoki kuchsiz tuyulsa, shu sonlarni o'zgartiring.

### 7.5. Front end nimani ulaydi

Hamma sozlama faqat menyuda ishlaydi, boshqa holatda chaqirilsa, e'tiborga olinmaydi. `handleMenuKeys` ning `State::Menu` qismiga:

```cpp
            if (IsKeyPressed(KEY_B)) game.setBot((Bot)(((int)game.data().bot + 1) % 4));
            if (IsKeyPressed(KEY_T)) game.setTrack((game.data().track + 1) % trackCount());
```

- **Menyu.** Tanlangan trassa va raqibni yozing: `trackName(d.track)` va `d.bot`. Buning uchun `drawMenu` ga `const GameData& d` ham berilishi kerak. Trassaning o'zi orqada darhol almashadi, `drawTrack` ni o'zgartirish shart emas.
- **Ism.** `d.bot != Bot::Off` bo'lsa, "2-O'YINCHI" o'rniga "KOMPYUTER".
- **Rekord.** Rekordni har trassa uchun alohida saqlang va bot haydagan 2-mashinani hisobga olmang.
- **Havo izi.** `c.drafting` bo'lsa, mashina ortida oq chiziqlar chizish mumkin.

### Tayyor belgisi

- `./build/test_core` (raqamsiz) da 131 ta testning hammasi `OK`. Faqat shu bosqich: `./build/test_core 7 7`.

---

## Poyga qadamining to'liq tartibi

Hamma bosqich tugagach, `updateRace` ishlarni shu tartibda bajaradi:

| Tartib | Ish | Bosqich |
|---|---|---|
| 1 | Kim oldinda: `leader` | 3 |
| 2 | Har mashina uchun `prev = pos` va `onRoad` | 1 |
| 3 | Bot yoqilgan bo'lsa `botInput`, keyin havo izi: `drafting` | 7 |
| 4 | `moveCar`, keyin `updateNitro` va `NitroOn` | 1, 5 |
| 5 | `collide` va `Hit` | 2 |
| 6 | `hitWalls` | 2 |
| 7 | `topSpeed`, `checkLine`, `Lap` va `Finish` | 3, 7 |
| 8 | Teskari yo'nalish: `wrongWay` | 3 |
| 9 | `raceTime += dt` | 1 |
| 10 | 15 soniyalik muddat va `finishRace` | 4 |

`checkLine` to'qnashuv va devordan keyin turadi. Shunda turtilib chiziqdan o'tgan mashina ham hisobga olinadi.

## Ko'p uchraydigan xatolar

- **`prev` ni unutish.** U harakatdan oldin yozilmasa, chiziq hech qachon kesilmaydi va aylana oshmaydi.
- **Butun sonli bo'lish.** `1 / 2` natijasi 0. Kasr kerak bo'lsa, `1.0f / 2` yozing.
- **Haqiqiy vaqtni ishlatish.** `core/` ichida soat yoki kadr vaqti yo'q, faqat `dt` bor. Aks holda o'yin har kompyuterda har xil ishlaydi.
- **Gradus va radian.** `std::cos`, `std::sin` va `std::atan2` radian bilan ishlaydi.
- **Holat almashgandan keyin davom etish.** `finishRace()` dan keyin shu qadamda boshqa hisob qilmang.

## Pull Request oldidan

- [ ] `./build/test_core N` da (N = bosqich raqami) hammasi `OK`
- [ ] Yig'ishda ogohlantirish (warning) chiqmaydi
- [ ] Faqat `core/` va `tests/` o'zgargan
- [ ] `types.h`, `track.h` yoki `game.h` ning `public` qismi o'zgargan bo'lsa, front end dasturchi bilan kelishilgan
