// main.cpp contains program start and the main menu loop.

#include "InputUtils.h"
#include "MediMind.h"
#include "TimeUtils.h"

#include <iostream>
using namespace std;

enum class MenuOption {
    Exit = 0,
    AddMedication = 1,
    ManageMedications = 2,
    TodaySchedule = 3,
    WeeklyReport = 4,
    CheckCombinations = 5
};

void showMainMenu(const MediMind& app) {
    cout << " " << endl;
    printLine('=');
    cout << "        MediMind - Medication Reminder and Tracker" << endl;
    printLine('=');
    cout << " Today: " << todayLongText() << "      Time: " << minutesToTime(currentMinutes()) << endl;
    app.printTodayStatus();
    
    printLine();
    cout << " 1. Add medication" << endl;
    cout << " 2. View / Edit / Delete medications" << endl;
    cout << " 3. Today's schedule and log doses" << endl;
    cout << " 4. Weekly adherence report" << endl;
    cout << " 5. Check medicine combinations" << endl;
    cout << " 0. Save and Exit" << endl;
    printLine();
}

int main() {
    MediMind app;
    app.loadData();

    bool running = true;
    while (running) {
        showMainMenu(app);
        int choice = readInt("Enter your choice (0-5): ", 0, 5);
        MenuOption option = static_cast<MenuOption>(choice);

        switch (option) {
            case MenuOption::AddMedication:     app.addMedication();     break;
            case MenuOption::ManageMedications: app.viewEditDelete();    break;
            case MenuOption::TodaySchedule:     app.todaySchedule();     break;
            case MenuOption::WeeklyReport:      app.weeklyReport();      break;
            case MenuOption::CheckCombinations: app.checkCombinations(); break;
            case MenuOption::Exit:
                app.saveData();
                running = false;
                break;
        }
    }
    cout << " "<< endl;
    cout << "All data is saved! Goodbye for now!"<< endl;
    return 0;
}
