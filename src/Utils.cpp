#include "Utils.h"
#include <iostream>
#include <iomanip>
#include <cstring>
#include <climits>

using namespace std;

// store building names without accents to keep CSV files consistent
static const char* BUILDINGS[] = {
    "Administracion", "Biblioteca", "Cafeteria-Lunch", "Ciencias Naturales",
    "Estudiantes", "Informatica", "Ingenieria"
};

void copyText(char* destination, const char* source, int capacity) {
    strncpy(destination, source, capacity - 1);
    destination[capacity - 1] = '\0';
}

bool validText(const char* text, int capacity, bool allowEmpty) {
    int length = static_cast<int>(strlen(text));
    bool hasContent = false;
    bool valid = length < capacity;
    for (int i = 0; i < length; i++) {
        unsigned char ch = static_cast<unsigned char>(text[i]);
        if (ch < 32 || ch == 127) {
            valid = false;
        }
        if (ch != ' ') {
            hasContent = true;
        }
    }
    return valid && (hasContent || (allowEmpty && length == 0));
}

bool parseInt(const char* text, int minimum, int maximum, int& result) {
    bool valid = text[0] != '\0';
    long long value = 0;
    for (int i = 0; text[i] != '\0' && valid; i++) {
        if (text[i] < '0' || text[i] > '9') {
            valid = false;
        } else {
            int digit = text[i] - '0';
            if (value > (static_cast<long long>(maximum) - digit) / 10) {
                valid = false;
            } else {
                value = value * 10 + digit;
            }
        }
    }
    valid = valid && value >= minimum && value <= maximum;
    if (valid) {
        result = static_cast<int>(value);
    }
    return valid;
}

bool parseMoney(const char* text, long long& cents) {
    long long dollars = 0;
    int fraction = 0;
    int decimals = 0;
    int digits = 0;
    bool dot = false;
    bool valid = text[0] != '\0';
    for (int i = 0; text[i] != '\0' && valid; i++) {
        char ch = text[i];
        if (ch == '.' && !dot && digits > 0) {
            dot = true;
        } else if (ch >= '0' && ch <= '9') {
            if (dot) {
                decimals++;
                if (decimals > 2) {
                    valid = false;
                } else {
                    fraction = fraction * 10 + ch - '0';
                }
            } else {
                dollars = dollars * 10 + ch - '0';
                digits++;
                if (dollars > MAX_PRICE_CENTS / 100) {
                    valid = false;
                }
            }
        } else {
            valid = false;
        }
    }
    if (decimals == 1) {
        fraction *= 10;
    }
    long long value = dollars * 100 + fraction;
    valid = valid && digits > 0 && (!dot || decimals > 0) && value <= MAX_PRICE_CENTS;
    if (valid) {
        cents = value;
    }
    return valid;
}

void printMoney(ostream& out, long long cents) {
    out << cents / 100 << '.' << setfill('0') << setw(2) << cents % 100 << setfill(' ');
}

const char* normalizeBuilding(const char* text) {
    const char* result = nullptr;
    for (int i = 0; i < 7; i++) {
        if (strcmp(text, BUILDINGS[i]) == 0) {
            result = BUILDINGS[i];
        }
    }
    if (strcmp(text, "Administración") == 0) result = BUILDINGS[0];
    if (strcmp(text, "Cafetería-Lunch") == 0) result = BUILDINGS[2];
    if (strcmp(text, "Informática") == 0) result = BUILDINGS[5];
    if (strcmp(text, "Ingeniería") == 0) result = BUILDINGS[6];
    return result;
}

int buildingRank(const char* text) {
    int result = -1;
    for (int i = 0; i < 7; i++) {
        if (strcmp(text, BUILDINGS[i]) == 0) result = i;
    }
    return result;
}

const char* buildingAt(int index) {
    return index >= 0 && index < 7 ? BUILDINGS[index] : "";
}

bool readText(const char* prompt, char* result, int capacity, bool allowEmpty) {
    bool done = false;
    bool available = true;
    char line[FIELD_SIZE];
    while (!done && available) {
        cout << prompt;
        cin.getline(line, FIELD_SIZE);
        if (cin.fail() && cin.eof()) {
            available = false;
        } else if (cin.fail()) {
            cin.clear();
            cin.ignore(INT_MAX, '\n');
            cout << "The input is too long. Try again.\n";
        } else if (!validText(line, capacity, allowEmpty)) {
            cout << "Enter valid text with up to " << capacity - 1 << " bytes";
            cout << (allowEmpty ? " (you can leave it blank).\n" : "; this field cannot be blank.\n");
        } else {
            copyText(result, line, capacity);
            done = true;
        }
    }
    return done;
}

bool readInt(const char* prompt, int minimum, int maximum, int& result) {
    char text[FIELD_SIZE];
    bool done = false;
    bool available = true;
    while (!done && available) {
        available = readText(prompt, text, FIELD_SIZE);
        if (available) {
            done = parseInt(text, minimum, maximum, result);
            if (!done) cout << "Enter a whole number from " << minimum << " to " << maximum << ".\n";
        }
    }
    return done;
}

bool readMoney(const char* prompt, long long& cents) {
    char text[FIELD_SIZE];
    bool done = false;
    bool available = true;
    while (!done && available) {
        available = readText(prompt, text, FIELD_SIZE);
        if (available) {
            done = parseMoney(text, cents);
            if (!done) cout << "Enter a price from 0 to 1000000 with up to two decimal places.\n";
        }
    }
    return done;
}

bool readBuilding(char* result) {
    int option = 0;
    for (int i = 0; i < 7; i++) cout << i + 1 << ". " << BUILDINGS[i] << '\n';
    bool valid = readInt("Building: ", 1, 7, option);
    if (valid) copyText(result, BUILDINGS[option - 1], TEXT_SIZE);
    return valid;
}
