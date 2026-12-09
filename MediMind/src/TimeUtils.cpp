//  TimeUtils.cpp reads the real date/time and converts between "HH:MM" text and minutes after midnight.
// All parts of project related to defining and reading the time and date from computer were made using AI(Claude) assistance.
// This is mainly because we haven't worked with cctype and ctime libraries before,
// but we wanted our project to be more detailed and advanced. 

#include "TimeUtils.h"

#include <cctype>
#include <ctime>
#include <string>
using namespace std;

static tm localDateDaysAgo(int days) {
    time_t now = time(nullptr);         
    
    tm t = *localtime(&now);            
    t.tm_mday -= days;                  
    t.tm_hour = 12;                     
    t.tm_isdst = -1;
    mktime(&t);                         
    return t;
}

string dateDaysAgo(int days) {
    tm t = localDateDaysAgo(days);
    char buffer[11];                    
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", &t);
    return string(buffer);
}

string todayDate() {
    return dateDaysAgo(0);
}

string weekdayDaysAgo(int days) {
    tm t = localDateDaysAgo(days);
    char buffer[8];
    strftime(buffer, sizeof(buffer), "%a", &t);
    return string(buffer);
}

string todayLongText() {
    tm t = localDateDaysAgo(0);
    char buffer[64];
    strftime(buffer, sizeof(buffer), "%A, %d %B %Y", &t);
    return string(buffer);
}

int currentMinutes() {
    time_t now = time(nullptr);
    tm t = *localtime(&now);
    return t.tm_hour * 60 + t.tm_min;
}

string minutesToTime(int minutes) {
    int hours = minutes / 60;
    int mins = minutes % 60;
    string result;
    if (hours < 10) result += "0";
    result += to_string(hours) + ":";
    if (mins < 10) result += "0";
    result += to_string(mins);
    return result;
}

string durationText(int minutes) {
    if (minutes < 60) return to_string(minutes) + " min";
    string result = to_string(minutes / 60) + " h";
    if (minutes % 60 != 0) result += " " + to_string(minutes % 60) + " min";
    return result;
}


bool parseTime(const string& text, int& minutes) {
    size_t colon = text.find(':');
    if (colon == string::npos) return false;

    string hourPart = text.substr(0, colon);
    string minutePart = text.substr(colon + 1);

    if (hourPart.empty() || hourPart.size() > 2 || minutePart.size() != 2) return false;
    for (char c : hourPart)   if (!isdigit(static_cast<unsigned char>(c))) return false;
    for (char c : minutePart) if (!isdigit(static_cast<unsigned char>(c))) return false;

    int h = stoi(hourPart);
    int m = stoi(minutePart);
    if (h > 23 || m > 59) return false;

    minutes = h * 60 + m;
    return true;
}
