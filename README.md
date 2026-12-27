# moshina-poyga
komputer uchun ixcham o'yin .

Bitta kompyuterda ikki kishi o'ynaydigan, tepadan ko'rinadigan poyga: 5 aylana, taxminan 1 daqiqa.

## Yuklab olish

### [⬇ MoshinaPoyga.exe ni yuklab olish](https://github.com/Abduaziz2004/moshina-poyga/releases/latest/download/MoshinaPoyga.exe)

Windows 10 yoki 11 (64-bit) uchun bitta fayl. O'rnatish ham, internet ham kerak emas: yuklab oling va ikki marta bosing.

Fayl imzolanmagani uchun Windows birinchi ochishda "Windows protected your PC" deb ogohlantirishi mumkin. O'yinni shu sahifadan yuklagan bo'lsangiz, **More info → Run anyway** ni bosing. Eski versiyalar: [Releases](https://github.com/Abduaziz2004/moshina-poyga/releases).

![Poyga](docs/poyga.png)

## Kim nima qiladi

| Dasturchi | Papka | Qo'llanma |
|---|---|---|
| Back end: mashina harakati, to'qnashuv, aylana, g'olib | `core/` | [BACKEND.md](BACKEND.md) |
| Front end: oyna, chizish, tugmalar, menyu, ovoz | `ui/` | [FRONTEND.md](FRONTEND.md) |

## O'yin qoidalari

| Amal | 1-o'yinchi (qizil) | 2-o'yinchi (ko'k) |
|---|---|---|
| Gaz | W | Yuqori strelka |
| Tormoz, keyin orqaga | S | Pastki strelka |
| Chapga | A | Chap strelka |
| O'ngga | D | O'ng strelka |
| Nitro | Space | Enter |

- Marra chizig'ini 5 aylanadan keyin birinchi kesgan yutadi. Ikkinchisiga yana 15 soniya beriladi.
- O'tda mashina sekinlashadi, nitro ishlamaydi.
- Nitro zaxirasi tugasa, tugmani qo'yib yuborib, qayta bosish kerak.
- Raqib ortidan yaqin yursangiz, havo izi mashinangizni tezlashtiradi.
- Esc pauza qiladi. Revanshda start joylari almashadi va g'alabalar hisobi saqlanadi.

## O'rnatish

### Linux Mint yoki Ubuntu

```bash
sudo apt update
sudo apt install git cmake build-essential
git clone https://github.com/Abduaziz2004/moshina-poyga.git
cd moshina-poyga
```

### Windows

1. [Git](https://git-scm.com) ni o'rnating.
2. [Visual Studio Community](https://visualstudio.microsoft.com) ni o'rnating va "Desktop development with C++" ni belgilang.
3. Start menyusidan "Developer PowerShell" ni ochib, repo'ni yuklab oling:

```powershell
git clone https://github.com/Abduaziz2004/moshina-poyga.git
cd moshina-poyga
```

raylib kutubxonasini alohida o'rnatmaysiz, u birinchi yig'ishda internetdan o'zi yuklanadi (2-3 MB).

## Yig'ish va ishga tushirish

```bash
cmake -B build
cmake --build build --config Release
```

Birinchi buyruq bir marta kerak. Kodni o'zgartirgandan keyin faqat ikkinchisini qaytarasiz.

| Dastur | Nima | Linux | Windows |
|---|---|---|---|
| `MoshinaPoyga` | Haqiqiy o'yin | `./build/MoshinaPoyga` | `.\build\MoshinaPoyga.exe` |
| `SoxtaPoyga` | Soxta mantiqli o'yin, front end uchun | `./build/SoxtaPoyga` | `.\build\SoxtaPoyga.exe` |
| `test_core` | Back end testlari | `./build/test_core 1` | `.\build\test_core.exe 1` |

## `.exe` yig'ish

`.exe` ni GitHub o'zi yig'adi: har Pull Request'da testlar ishlaydi, `.exe` yig'iladi va ochib ko'riladi. Yangi versiya chiqarish uchun `main` da teg qo'yasiz, bir necha daqiqadan keyin yuqoridagi yuklab olish havolasi yangi faylni beradi:

```bash
git switch main && git pull
git tag v1.1
git push origin v1.1
```

O'z kompyuteringizda, Linux'da turib ham yig'sa bo'ladi. Buning uchun bir marta qo'shimcha paket o'rnatiladi (taxminan 150 MB yuklanadi):

```bash
sudo apt install g++-mingw-w64-x86-64
cmake -B build-win -DCMAKE_TOOLCHAIN_FILE=cmake/mingw-w64.cmake
cmake --build build-win
```

Tayyor fayl: `build-win/MoshinaPoyga.exe`. Yonida boshqa fayl kerak emas.

## Papkalar

```text
moshina-poyga/
  README.md            shu fayl
  BACKEND.md           back end dasturchi uchun qo'llanma
  FRONTEND.md          front end dasturchi uchun qo'llanma
  CMakeLists.txt       yig'ish sozlamasi
  cmake/               Linux'da .exe yig'ish sozlamasi
  .github/workflows/   GitHub'da avtomatik sinash va .exe yig'ish
  core/                o'yin mantig'i (raylib ishlatilmaydi)
    types.h            kelishuv: umumiy turlar
    track.h  track.cpp trassa
    car.h  car.cpp     harakat, aylana, nitro
    collision.h  .cpp  to'qnashuv va devor
    bot.h  bot.cpp     kompyuter raqib
    game.h  game.cpp   holatlar va poyga qadami
  ui/                  ekran, tugmalar, ovoz
    main.cpp           asosiy sikl (tayyor)
    fake_game.cpp      soxta mantiq (tayyor)
    input  draw  hud  menu  sound  save
  tests/test_core.cpp  back end testlari (tayyor)
  docs/                rasmlar
  assets/              keyinroq qo'shiladigan rasm va ovozlar
```

## Bosqichlar

0-bosqich, ya'ni skelet, tayyor. Keyingi bosqich faqat oldingisi `main` ga qo'shilgandan keyin boshlanadi.

| Bosqich | Back end | Front end | Tayyor belgisi |
|---|---|---|---|
| 1 | Mashina harakati | Trassa, mashinalar, 1-o'yinchi tugmalari | Bitta mashina trassani aylanib chiqadi |
| 2 | To'qnashuv va devor | 2-o'yinchi tugmalari, tezlik va nitro | Ikki kishi birga yuradi va turtishadi |
| 3 | Aylana hisobi | Aylana, vaqt, o'rin, ogohlantirish | 5 aylana to'g'ri hisoblanadi |
| 4 | Sanoq, pauza, marra, revansh | Menyu, sanoq, pauza, natija | Menyudan natijagacha o'ynaladi |
| 5 | Nitro va chidamlilik | Ovoz, rekord, bezak | `test_core 5` da hammasi `OK`, ovozlar ishlaydi |
| 6 | Sozlash | Sozlash | `.exe` boshqa kompyuterda ochiladi, v1.0 chiqadi |
| 7 | 3 ta trassa, havo izi, statistika, kompyuter raqib | Ularni menyuga ulash: [BACKEND.md](BACKEND.md), 7.5 | Yolg'iz o'yinchi botga qarshi o'ynaydi |

## Git tartibi

Har bosqich uchun alohida branch ochasiz, `main` ga to'g'ridan-to'g'ri yozmaysiz:

```bash
git switch main
git pull
git switch -c core/1-harakat
# kod yozasiz, yig'asiz, sinaysiz
git add .
git commit -m "Mashina harakati qo'shildi"
git push -u origin core/1-harakat
```

Keyin GitHub'da Pull Request ochasiz. Sherigingiz kodni o'qiydi, o'z kompyuterida sinaydi va `main` ga qo'shadi. Shundan keyin ikkovingiz `git switch main` va `git pull` qilasiz.

- Har kim o'z papkasida ishlaydi. Boshqa papkada xato ko'rsangiz, o'zingiz tuzatmay, Issue oching.
- `core/types.h`, `core/track.h` va `core/game.h` ikkovingizning kelishuvingiz. Ularni avval gaplashib, keyin alohida Pull Request bilan o'zgartirasiz.
- Branch 1-3 kundan uzoq turmasin, aks holda konflikt ko'payadi.
