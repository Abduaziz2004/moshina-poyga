#include "save.h"
#include <cstdlib>
#include <filesystem>
#include <fstream>

Record loadRecord() {
    // TODO (5-bosqich): rekordni fayldan o'qish. FRONTEND.md, "5.2. Rekord"
    return {};
}

void saveRecord(const Record& r) {
    // TODO (5-bosqich): rekordni faylga yozish
    (void)r;
}

bool updateRecord(Record& r, const GameData& d) {
    // TODO (5-bosqich): yangi natija yaxshiroq bo'lsa, yangilash
    (void)r, (void)d;
    return false;
}
