#pragma once
#include "../core/types.h"

// Rekord fayli nomi. SoxtaPoyga alohida faylga yozadi, haqiqiy rekord buzilmaydi.
#ifdef SOXTA
const char* const RECORD_FILE = "record-soxta.txt";
#else
const char* const RECORD_FILE = "record.txt";
#endif

struct Record {
    float bestLap = NO_TIME;     // eng yaxshi aylana, soniya
    float bestRace = NO_TIME;    // eng yaxshi poyga, soniya
};

Record loadRecord();                                   // 5-bosqich
void saveRecord(const Record& r);                      // 5-bosqich
bool updateRecord(Record& r, const GameData& d);       // 5-bosqich: yangi rekord bo'lsa true
