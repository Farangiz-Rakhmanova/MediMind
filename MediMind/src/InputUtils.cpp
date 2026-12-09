// InputUtils.cpp contains input validation with cin.fail(), cin.clear(), cin.ignore(), getline().

#include "InputUtils.h"
#include "TimeUtils.h"

#include <cctype>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

static void handleEndOfInput() {
    cout << "\n\nInput was closed. Your data is saved. Goodbye!\n";
    exit(0);
}

string trim(const string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

string toLower(string text) {
    for (char& c : text) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return text;
}

void printLine(char symbol, int length) {
    cout << string(length, symbol) << "\n";
}

int readInt(const string& prompt, int minValue, int maxValue) {
    while (true) {
        cout << prompt;
        int value;
        cin >> value;

        if (cin.fail()) {                       
            if (cin.eof()) handleEndOfInput();
            cin.clear();                        
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  
            cout << "  [!] Invalid input. Please enter a whole number.\n";
            continue;
        }

        string rest;
        getline(cin, rest);
        if (!trim(rest).empty()) {
            cout << "  [!] Invalid input. Please enter only one whole number.\n";
            continue;
        }

        if (value < minValue || value > maxValue) {
            cout << "  [!] Please enter a number from " << minValue << " to " << maxValue << ".\n";
            continue;
        }
        return value;
    }
}

string readText(const string& prompt, bool allowEmpty, int maxLength) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) handleEndOfInput();
        line = trim(line);

        if (line.empty() && !allowEmpty) {
            cout << "  [!] This field cannot be empty.\n";
            continue;
        }
        if (line.find(',') != string::npos) {
            cout << "  [!] Please do not use commas (,).\n";
            continue;
        }
        if (static_cast<int>(line.size()) > maxLength) {
            cout << "  [!] Too long. Maximum " << maxLength << " characters.\n";
            continue;
        }
        return line;
    }
}

int readTime(const string& prompt) {
    while (true) {
        string text = readText(prompt);
        int minutes;
        if (parseTime(text, minutes)) return minutes;
        cout << "  [!] Invalid time. Use 24-hour format HH:MM, for example 08:00 or 21:30.\n";
    }
}

bool readYesNo(const string& prompt) {
    while (true) {
        string answer = toLower(readText(prompt));
        if (answer == "y" || answer == "yes") return true;
        if (answer == "n" || answer == "no") return false;
        cout << "  [!] Please answer y (yes) or n (no).\n";
    }
}

void waitForEnter() {
    cout << "\nPress Enter to continue...";
    string dummy;
    if (!getline(cin, dummy)) handleEndOfInput();
}
