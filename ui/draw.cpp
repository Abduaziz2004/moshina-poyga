#include "draw.h"
#include <algorithm>
#include <cmath>
#include <vector>
#include "../core/track.h"

void drawTrack() {
    ClearBackground(Color{60, 121, 66, 255});
    // TODO (1-bosqich): yo'l, chetlari, o'rta chiziq va start chizig'i.
    // Qadamlar: FRONTEND.md, "1.2. drawTrack"
}

void drawCars(const GameData& d) {
    // TODO (1-bosqich): ikkala mashinani burchagi bilan chizish.
    // Qadamlar: FRONTEND.md, "1.3. drawCars"
    (void)d;
}

void updateSkids(const GameData& d, float dt) {
    // TODO (5-bosqich): sirpanish izlarini yig'ish va o'chirish. FRONTEND.md, "5.4. Sirpanish izi"
    (void)d, (void)dt;
}

void drawSkids() {
    // TODO (5-bosqich): izlarni chizish. FRONTEND.md, "5.4. Sirpanish izi"
}
