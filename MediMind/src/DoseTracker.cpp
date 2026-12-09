// DoseTracker.cpp contains today's schedule, logging doses as taken or missed, and adherence report.

#include "MediMind.h"
#include "InputUtils.h"
#include "TimeUtils.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

static const string REPORT_FILE = "data/weekly_report.txt";
static const int REPORT_DAYS = 7;

int MediMind::findRecordIndex(const string& date, int medId, int time) const {
    for (size_t i = 0; i < doseLog.size(); i++) {
        if (doseLog[i].date == date && doseLog[i].medId == medId && doseLog[i].time == time) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

vector<ScheduleItem> MediMind::buildTodayList() const {
    vector<ScheduleItem> items;
    for (size_t i = 0; i < meds.size(); i++) {
        for (int t : meds[i].times) {
            ScheduleItem item;
            item.medIndex = static_cast<int>(i);
            item.time = t;
            items.push_back(item);
        }
    }

    sort(items.begin(), items.end(), [this](const ScheduleItem& a, const ScheduleItem& b) {
        if (a.time != b.time) return a.time < b.time;
        return meds[a.medIndex].name < meds[b.medIndex].name;
    });
    return items;
}

string MediMind::doseStatusText(const Medication& med, int time, int nowMinutes) const {
    int r = findRecordIndex(todayDate(), med.id, time);
    if (r != -1) {
        if (doseLog[r].status == 'T') return "TAKEN at " + doseLog[r].loggedAt;
        return "MISSED";
    }
    if (nowMinutes > time + 60 && med.startDate == todayDate()) return "not logged";
    if (nowMinutes > time + 60) return "OVERDUE!";     
    if (nowMinutes >= time - 30) return "DUE NOW";     
    return "upcoming";
}

static string makeBar(double percent, int width) {
    int filled = static_cast<int>(percent / 100.0 * width + 0.5);
    return "[" + string(filled, '#') + string(width - filled, '-') + "]";
}

static string ratingText(double percent) {
    if (percent >= 80) return "GOOD";
    if (percent >= 50) return "FAIR";
    return "POOR";
}


void MediMind::printTodayStatus() const {
    if (meds.empty()) {
        cout << " No medications yet. Choose 1 to add your first medicine.\n";
        return;
    }

    int now = currentMinutes();
    string today = todayDate();
    int total = 0, taken = 0, overdue = 0;
    int nextTime = -1;
    string nextName;

    vector<ScheduleItem> items = buildTodayList();
    for (const ScheduleItem& item : items) {
        const Medication& med = meds[item.medIndex];
        total++;
        int r = findRecordIndex(today, med.id, item.time);
        if (r != -1) {
            if (doseLog[r].status == 'T') taken++;
        } else if (now > item.time + 60) {
            if (med.startDate != today) overdue++;     
        } else if (nextTime == -1) {
            nextTime = item.time;            
            nextName = med.name + " " + med.dose;
        }
    }

    cout << " Medications: " << meds.size() << "   |   Doses taken today: "
         << taken << " of " << total << "\n";
    if (nextTime != -1 && nextTime <= now) {
        cout << " TAKE NOW: " << nextName << " (planned for " << minutesToTime(nextTime) << ")\n";
    } else if (nextTime != -1) {
        cout << " NEXT DOSE: " << nextName << " at " << minutesToTime(nextTime)
             << " (in " << durationText(nextTime - now) << ")\n";
    } else {
        cout << " No more doses planned for today.\n";
    }
    if (overdue > 0) {
        cout << " REMINDER: " << overdue << " dose(s) overdue! Open menu 3 to log them.\n";
    }
}


//  Menu 3: Today's schedule and log doses
void MediMind::printTodayTable(const vector<ScheduleItem>& items) const {
    int now = currentMinutes();
    cout << left << setw(5) << "#" << setw(8) << "Time" << setw(22) << "Medicine"
         << setw(14) << "Dose" << "Status\n";
    printLine();
    for (size_t i = 0; i < items.size(); i++) {
        const Medication& med = meds[items[i].medIndex];
        cout << left << setw(5) << (i + 1) << setw(8) << minutesToTime(items[i].time)
             << setw(22) << med.name << setw(14) << med.dose
             << doseStatusText(med, items[i].time, now) << "\n";
    }
}

void MediMind::todaySchedule() {
    while (true) {
        cout << "\n=== TODAY'S SCHEDULE ===   " << todayLongText()
             << "   Now: " << minutesToTime(currentMinutes()) << "\n";
        if (meds.empty()) {
            cout << "  No medications yet. Use menu 1 to add one.\n";
            waitForEnter();
            return;
        }

        vector<ScheduleItem> items = buildTodayList();
        printTodayTable(items);
        printLine();
        cout << " 1. Mark a dose as TAKEN\n";
        cout << " 2. Mark a dose as MISSED\n";
        cout << " 3. Clear a mark (undo a mistake)\n";
        cout << " 0. Back to main menu\n";
        int choice = readInt("Your choice: ", 0, 3);

        if (choice == 0) return;
        if (choice == 1) markDose(items, 'T');
        else if (choice == 2) markDose(items, 'M');
        else clearDose(items);
    }
}

void MediMind::markDose(const vector<ScheduleItem>& items, char newStatus) {
    int number = readInt("Enter the dose number # (0 = cancel): ", 0, static_cast<int>(items.size()));
    if (number == 0) return;

    const ScheduleItem& item = items[number - 1];
    const Medication& med = meds[item.medIndex];
    string today = todayDate();
    int now = currentMinutes();
    string label = med.name + " (" + minutesToTime(item.time) + ")";
    int r = findRecordIndex(today, med.id, item.time);

    if (newStatus == 'T') {
        if (r != -1 && doseLog[r].status == 'T') {
            cout << "\n  [!] DOUBLE DOSE WARNING: " << label << " was already taken at "
                 << doseLog[r].loggedAt << ".\n      Do not take it again. Nothing was changed.\n";
            return;
        }
        if (item.time - now > 60) {
            string question = "  This dose is planned for " + minutesToTime(item.time) + " (in "
                            + durationText(item.time - now) + "). Mark it as taken now? (y/n): ";
            if (!readYesNo(question)) {
                cout << "  Nothing was changed.\n";
                return;
            }
        }
    } else {
        if (r != -1 && doseLog[r].status == 'M') {
            cout << "  [i] " << label << " is already marked as missed.\n";
            return;
        }
        if (r != -1 && !readYesNo("  This dose is marked as TAKEN. Change it to MISSED? (y/n): ")) {
            cout << "  Nothing was changed.\n";
            return;
        }
       
        if (r == -1 && item.time > now) {
            string question = "  This dose is planned for " + minutesToTime(item.time) + " (in "
                            + durationText(item.time - now) + "). Mark it as missed already? (y/n): ";
            if (!readYesNo(question)) {
                cout << "  Nothing was changed.\n";
                return;
            }
        }
    }

    if (r == -1) {                      
        DoseRecord record;
        record.date = today;
        record.medId = med.id;
        record.time = item.time;
        record.status = newStatus;
        record.loggedAt = minutesToTime(now);
        doseLog.push_back(record);
    } else {                            
        doseLog[r].status = newStatus;
        doseLog[r].loggedAt = minutesToTime(now);
    }
    saveData();
    cout << "  [OK] " << label << " marked as " << (newStatus == 'T' ? "TAKEN" : "MISSED") << ".\n";
}

void MediMind::clearDose(const vector<ScheduleItem>& items) {
    int number = readInt("Enter the dose number # to clear (0 = cancel): ", 0, static_cast<int>(items.size()));
    if (number == 0) return;

    const ScheduleItem& item = items[number - 1];
    const Medication& med = meds[item.medIndex];
    string label = med.name + " (" + minutesToTime(item.time) + ")";
    int r = findRecordIndex(todayDate(), med.id, item.time);

    if (r == -1) {
        cout << "  [i] " << label << " is not marked yet. Nothing to clear.\n";
        return;
    }
    if (!readYesNo("  Clear the mark of " + label + "? (y/n): ")) {
        cout << "  Nothing was changed.\n";
        return;
    }
    doseLog.erase(doseLog.begin() + r);
    saveData();
    cout << "  [OK] The mark of " << label << " was cleared.\n";
}


//  Menu 4: Weekly adherence report
void MediMind::countDoses(const Medication& med, int daysAgo, int& expected, int& taken) const {
    string date = dateDaysAgo(daysAgo);
    if (date < med.startDate) return;      

    int now = currentMinutes();
    for (int t : med.times) {
        int r = findRecordIndex(date, med.id, t);
        if (r == -1 && daysAgo == 0 && t > now) continue;
        if (r == -1 && date == med.startDate) continue;
        expected++;
        if (r != -1 && doseLog[r].status == 'T') taken++;
    }
}

void MediMind::printWeeklyReport(ostream& out) const {
    out << "WEEKLY ADHERENCE REPORT - MediMind\n";
    out << "Period: " << dateDaysAgo(REPORT_DAYS - 1) << " to " << todayDate() << " (last 7 days)\n";
    out << string(78, '=') << "\n";
    out << left << setw(20) << "Medicine" << right << setw(9) << "Expected" << setw(7) << "Taken"
        << setw(8) << "Missed" << setw(10) << "Percent" << "  Progress" << "\n";
    out << string(78, '-') << "\n";
    out << fixed << setprecision(1);

    int totalExpected = 0, totalTaken = 0;
    double lowestPercent = 101;
    string lowestName;

    for (const Medication& med : meds) {
        int expected = 0, taken = 0;
        for (int d = REPORT_DAYS - 1; d >= 0; d--) {
            countDoses(med, d, expected, taken);
        }
        totalExpected += expected;
        totalTaken += taken;

        out << left << setw(20) << med.name;
        if (expected == 0) {
            out << "   no doses due yet\n";
            continue;
        }
        double percent = 100.0 * taken / expected;
        out << right << setw(9) << expected << setw(7) << taken << setw(8) << (expected - taken)
            << setw(9) << percent << "%  " << makeBar(percent, 20) << " " << ratingText(percent) << "\n";

        if (percent < lowestPercent) {          
            lowestPercent = percent;
            lowestName = med.name;
        }
    }

    out << string(78, '-') << "\n";
    out << left << setw(20) << "TOTAL";
    if (totalExpected > 0) {
        double totalPercent = 100.0 * totalTaken / totalExpected;
        out << right << setw(9) << totalExpected << setw(7) << totalTaken
            << setw(8) << (totalExpected - totalTaken) << setw(9) << totalPercent << "%  "
            << makeBar(totalPercent, 20) << " " << ratingText(totalPercent) << "\n";
    } else {
        out << "   no doses due yet\n";
    }

    // Day-by-day overview for all medicines together
    out << "\nDay by day:\n";
    for (int d = REPORT_DAYS - 1; d >= 0; d--) {
        int dayExpected = 0, dayTaken = 0;
        for (const Medication& med : meds) {
            countDoses(med, d, dayExpected, dayTaken);
        }
        out << "  " << weekdayDaysAgo(d) << " " << dateDaysAgo(d) << "  ";
        if (dayExpected == 0) {
            out << "-\n";
        } else {
            out << dayTaken << "/" << dayExpected << " taken  " << makeBar(100.0 * dayTaken / dayExpected, 10)
                << (d == 0 ? "  (today, so far)" : "") << "\n";
        }
    }

    out << "\nGOOD = 80% or more, FAIR = 50-79%, POOR = below 50%.\n";
    out << "Doses that were not logged are counted as missed.\n";
    if (lowestPercent < 80) {
        out << "Needs attention: " << lowestName << " (" << lowestPercent << "% taken).\n";
    }
}

void MediMind::weeklyReport() {
    cout << "\n";
    if (meds.empty()) {
        cout << "=== WEEKLY REPORT ===\n  No medications yet. Use menu 1 to add one first.\n";
        waitForEnter();
        return;
    }

    printWeeklyReport(cout);
    cout << "\n";
    if (readYesNo("Save this report to " + REPORT_FILE + "? (y/n): ")) {
        ofstream file(REPORT_FILE);
        if (file.is_open()) {
            printWeeklyReport(file);
            cout << "  [OK] Report saved to " << REPORT_FILE << "\n";
        } else {
            cout << "  [!] Could not create the report file.\n";
        }
    }
    waitForEnter();
}
