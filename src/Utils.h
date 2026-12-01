#ifndef UTILS_H
#define UTILS_H

#include <iosfwd>

const int TEXT_SIZE = 121;
const int ROOM_SIZE = 81;
const int FIELD_SIZE = 256;
const int CSV_COLUMNS = 11;
const int MAX_ITEMS = 1000;
const int MAX_QUANTITY = 1000000;
const long long MAX_PRICE_CENTS = 100000000;

void copyText(char* destination, const char* source, int capacity);
bool validText(const char* text, int capacity, bool allowEmpty = false);
bool parseInt(const char* text, int minimum, int maximum, int& result);
bool parseMoney(const char* text, long long& cents);
void printMoney(std::ostream& out, long long cents);
const char* normalizeBuilding(const char* text);
int buildingRank(const char* text);
const char* buildingAt(int index);
bool readText(const char* prompt, char* result, int capacity, bool allowEmpty = false);
bool readInt(const char* prompt, int minimum, int maximum, int& result);
bool readMoney(const char* prompt, long long& cents);
bool readBuilding(char* result);

#endif
