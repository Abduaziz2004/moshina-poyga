#include "save.h"
#include <cstdlib>
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

// Rekord foydalanuvchining sozlamalar papkasida turadi. FRONTEND.md, "5.2. Rekord"
static fs::path recordPath() {
    const char* appdata = std::getenv("APPDATA");    // Windows
    const char* home = std::getenv("HOME");          // Linux
    fs::path dir = appdata ? fs::path(appdata) : home ? fs::path(home) / ".local/share" : fs::path(".");
    return dir / "MoshinaPoyga" / RECORD_FILE;
}

Record loadRecord() {
    std::ifstream file(recordPath());
    Record r;
    if (!(file >> r.bestLap >> r.bestRace) || r.bestLap <= 0 || r.bestRace <= 0) return {};
    return r;
}

void saveRecord(const Record& r) {
    fs::path path = recordPath();
    std::error_code error;
    fs::create_directories(path.parent_path(), error);
    std::ofstream file(path);
    file << r.bestLap << "\n" << r.bestRace << "\n";
}

bool updateRecord(Record& r, const GameData& d) {
    bool better = false;
    for (const Car& c : d.cars) {
        if (c.bestLap < r.bestLap) r.bestLap = c.bestLap, better = true;
        if (c.finishTime >= 0 && c.finishTime < r.bestRace) r.bestRace = c.finishTime, better = true;
    }
    if (better) saveRecord(r);
    return better;
}
