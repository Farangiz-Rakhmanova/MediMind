// MediMind.cpp contains loading/saving data, managing medications and combination warnings.

#include "MediMind.h"
#include "InputUtils.h"
#include "Interactions.h"
#include "Storage.h"
#include "TimeUtils.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

static const string MEDS_FILE = "data/medications.csv";
static const string LOG_FILE  = "data/dose_log.csv";
static const int MAX_TIMES_PER_DAY = 6;
static const int MAX_NAME_LENGTH = 20;     

MediMind::MediMind() {
    nextId = 1;
}

void MediMind::loadData() {
    int badMedLines = 0;
    int badLogLines = 0;
    bool foundMeds = loadMedications(MEDS_FILE, meds, badMedLines);
    loadDoseLog(LOG_FILE, doseLog, badLogLines);

    nextId = 1;
    for (const Medication& med : meds) {
        if (med.id >= nextId) nextId = med.id + 1;
    }

    if (!foundMeds) {
        cout << "No saved data found. Starting with an empty list." << endl;
    } else {
        cout << "Loaded " << meds.size() << " medication(s) and "
             << doseLog.size() << " dose record(s)." << endl;
    }
    if (badMedLines + badLogLines > 0) {
        cout << "  [!] " << (badMedLines + badLogLines)
             << " damaged line(s) in the data files were skipped." << endl;
    }
}

void MediMind::saveData() {
    bool ok1 = saveMedications(MEDS_FILE, meds);
    bool ok2 = saveDoseLog(LOG_FILE, doseLog);
    if (!ok1 || !ok2) {
        cout << "  [!] Warning: data could not be saved to the 'data' folder." << endl;
    }
}


int MediMind::findMedIndexById(int id) const {
    for (size_t i = 0; i < meds.size(); i++) {
        if (meds[i].id == id) return static_cast<int>(i);
    }
    return -1;
}

bool MediMind::nameExists(const string& name, int skipId) const {
    for (const Medication& med : meds) {
        if (med.id != skipId && toLower(med.name) == toLower(name)) return true;
    }
    return false;
}

vector<int> MediMind::readDoseTimes() const {
    int count = readInt("How many times per day? (1-" + to_string(MAX_TIMES_PER_DAY) + "): ",
                        1, MAX_TIMES_PER_DAY);
    vector<int> times;
    while (static_cast<int>(times.size()) < count) {
        int number = static_cast<int>(times.size()) + 1;
        int t = readTime("  Time #" + to_string(number) + " (HH:MM, 24-hour): ");

        if (find(times.begin(), times.end(), t) != times.end()) {
            cout << "  [!] You already entered " << minutesToTime(t) << ". Enter a different time.\n";
            continue;
        }
        times.push_back(t);
    }
    sort(times.begin(), times.end());
    return times;
}

bool MediMind::confirmInteractions(const string& name, int skipId) const {
    vector<string> warnings = findInteractions(name, meds, skipId);
    if (warnings.empty()) return true;

    cout << "\n";
    printLine('!');
    cout << "  COMBINATION WARNING\n";
    for (const string& w : warnings) {
        cout << "  - " << w << "\n";
    }
    cout << "  Please talk to a doctor or pharmacist before combining these.\n";
    printLine('!');
    return readYesNo("Save it anyway? (y/n): ");
}

void MediMind::printMedicationTable() const {
    cout << left << setw(5) << "ID" << setw(22) << "Name" << setw(14) << "Dose"
         << setw(22) << "Times" << "Notes\n";
    printLine();
    for (const Medication& med : meds) {
        string timesText;
        for (size_t i = 0; i < med.times.size(); i++) {
            if (i > 0) timesText += " ";
            timesText += minutesToTime(med.times[i]);
        }
        cout << left << setw(5) << med.id << setw(22) << med.name << setw(14) << med.dose
             << setw(22) << timesText << med.notes << "\n";
    }
}


//  Menu 1: Add medication
void MediMind::addMedication() {
    cout << "\n=== ADD MEDICATION ===\n";

    Medication med;
    while (true) {
        med.name = readText("Medicine name: ", false, MAX_NAME_LENGTH);
        if (!nameExists(med.name, 0)) break;
        cout << "  [!] \"" << med.name << "\" is already in your list. Use menu 2 to edit it.\n";
    }
    med.dose = readText("Dose (e.g. 500 mg, 1 tablet): ", false, 12);
    med.times = readDoseTimes();
    med.notes = readText("Notes (optional, press Enter to skip): ", true, 40);
    med.startDate = todayDate();

    if (!confirmInteractions(med.name, 0)) {
        cout << "  Medicine was NOT added.\n";
        waitForEnter();
        return;
    }

    med.id = nextId;
    nextId++;
    meds.push_back(med);
    saveData();

    cout << "\n  [OK] " << med.name << " was added with ID " << med.id << " ("
         << med.times.size() << " dose(s) per day).\n";
    waitForEnter();
}


//  Menu 2: View / Edit / Delete medications
void MediMind::viewEditDelete() {
    while (true) {
        cout << "\n=== MY MEDICATIONS ===\n";
        if (meds.empty()) {
            cout << "  Your list is empty. Use menu 1 to add a medicine.\n";
            waitForEnter();
            return;
        }
        printMedicationTable();
        printLine();
        cout << " 1. Edit a medication\n";
        cout << " 2. Delete a medication\n";
        cout << " 0. Back to main menu\n";
        int choice = readInt("Your choice: ", 0, 2);
        if (choice == 0) return;

        int id = readInt("Enter the medication ID (0 = cancel): ", 0, 1000000);
        if (id == 0) continue;
        int index = findMedIndexById(id);
        if (index == -1) {
            cout << "  [!] There is no medication with ID " << id << ".\n";
            continue;
        }

        if (choice == 1) editMedication(index);
        else deleteMedication(index);
    }
}

void MediMind::editMedication(int index) {
    Medication med = meds[index];
    bool changed = false;

    while (true) {
        cout << "\n--- Editing: " << med.name << " ---\n";
        cout << " 1. Name   : " << med.name << "\n";
        cout << " 2. Dose   : " << med.dose << "\n";
        cout << " 3. Times  : ";
        for (int t : med.times) cout << minutesToTime(t) << " ";
        cout << "\n";
        cout << " 4. Notes  : " << med.notes << "\n";
        cout << " 0. Finish editing\n";
        int field = readInt("Which field do you want to change? ", 0, 4);

        if (field == 0) break;
        if (field == 1) {
            string newName = readText("New name: ", false, MAX_NAME_LENGTH);
            if (nameExists(newName, med.id)) {
                cout << "  [!] Another medicine already has this name.\n";
            } else if (confirmInteractions(newName, med.id)) {
                med.name = newName;
                changed = true;
            }
        } else if (field == 2) {
            med.dose = readText("New dose: ", false, 12);
            changed = true;
        } else if (field == 3) {
            med.times = readDoseTimes();
            changed = true;
        } else {
            med.notes = readText("New notes (Enter = empty): ", true, 40);
            changed = true;
        }
    }

    if (changed) {
        meds[index] = med;
        saveData();
        cout << "  [OK] Changes saved.\n";
    } else {
        cout << "  No changes were made.\n";
    }
}

void MediMind::deleteMedication(int index) {
    string name = meds[index].name;
    if (!readYesNo("Delete \"" + name + "\" and its dose history? (y/n): ")) {
        cout << "  Deleting cancelled.\n";
        return;
    }

    int id = meds[index].id;
    meds.erase(meds.begin() + index);

    vector<DoseRecord> remaining;
    for (const DoseRecord& record : doseLog) {
        if (record.medId != id) remaining.push_back(record);
    }
    doseLog = remaining;

    saveData();
    cout << "  [OK] " << name << " was deleted.\n";
}


//  Menu 5: Check medicine combinations
void MediMind::checkCombinations() {
    cout << "\n=== CHECK MEDICINE COMBINATIONS ===\n";
    cout << "Checking " << meds.size() << " medicine(s) against " << interactionRuleCount()
         << " known dangerous combinations...\n\n";

    vector<string> warnings = checkAllPairs(meds);
    if (warnings.empty()) {
        cout << "  [OK] No dangerous combinations found in your list.\n";
    } else {
        cout << "  Found " << warnings.size() << " warning(s):\n";
        for (const string& w : warnings) {
            cout << "  [!] " << w << "\n";
        }
        cout << "\n  Please talk to a doctor or pharmacist about these medicines.\n";
    }
    cout << "\n  Note: this is a small built-in list and does not replace medical advice.\n";
    waitForEnter();
}
