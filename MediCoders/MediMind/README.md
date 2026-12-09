# MediMind – Medication Reminder and Tracker

**Team:** MediCoders  
**Course:** Computer Programming (4-CPR-10-386), School of Engineering, Fall 2026-2027

| Member | Student ID | Role |
|---|---|---|
| Farangiz Raxmanova | 260309 | Team Lead: menus, input validation, file storage |
| Zaynab Odilbekova | 260005 | Developer: schedule, dose log, report, warnings |

MediMind is a console program written in C++17 that helps people who take several medicines a day.
It keeps a list of medicines and their times, shows **today's schedule**, lets the user **mark each dose as taken or missed**,
warns about **double doses** and **dangerous medicine combinations**, and prints a **weekly adherence report**.
All data is saved in CSV files, so nothing is lost when the program is closed.

**Who it is for:** elderly people and patients with several medicines, and the family caregivers or home nurses who help them.

> MediMind is a student project. Its list of 12 combination rules is small and does **not** replace advice from a doctor or pharmacist.

---

## Features

| # | Menu option | What it does |
|---|---|---|
| 1 | Add medication | Name, dose, 1–6 times per day (HH:MM), optional notes. Checks for duplicate names and combination warnings before saving. |
| 2 | View / Edit / Delete | Table of all medicines. Edit any field, or delete a medicine together with its dose history (asks for confirmation). |
| 3 | Today's schedule and log doses | All doses of the day sorted by time, with status `TAKEN`, `MISSED`, `DUE NOW`, `OVERDUE!`, `upcoming`. Mark as taken / missed, or clear a mark. **Double-dose warning** if a dose is already taken. |
| 4 | Weekly adherence report | Expected / taken / missed doses and percentage for the last 7 days, per medicine and day by day, with progress bars and a GOOD / FAIR / POOR rating. Can be saved to `data/weekly_report.txt`. |
| 5 | Check medicine combinations | Checks every pair of the user's medicines against a built-in list of 12 dangerous combinations. |
| 0 | Save and Exit | Saves all data and closes the program. |

The main menu also shows the date and time, how many doses were taken today, the **next dose** and a **reminder** about overdue doses.

**Input checking:** every input is validated. Letters instead of numbers, numbers out of range, wrong time formats (`25:00`, `8am`),
empty fields, commas, too-long text, duplicate times and duplicate names are all rejected with a clear message, and the user is asked again.

**Safe saving:** data is written to a `.tmp` file first; then the old file is copied to `.bak` and the `.tmp` file is renamed.
If the main file is missing, the program loads the `.bak` copy. Damaged lines in the files are skipped and counted.

---

## Project structure

```
MediMind/
├── src/
│   ├── main.cpp            Main menu loop (enum class + switch)
│   ├── MediMind.h / .cpp   Main class: load/save, add, view, edit, delete, warnings
│   ├── DoseTracker.cpp     Today's schedule, dose logging, weekly report (MediMind methods)
│   ├── Medication.h        Structs: Medication, DoseRecord, ScheduleItem
│   ├── Interactions.h/.cpp "Do not combine" rule list and pair checks
│   ├── Storage.h / .cpp    CSV save and load, safe save, backup
│   ├── InputUtils.h / .cpp Validated input: numbers, text, time, yes/no
│   └── TimeUtils.h / .cpp  Real date and time, HH:MM <-> minutes
├── .vscode/                VS Code build and run tasks
└── README.md
```

The `data/` folder is created automatically when the program first saves. It is listed in `.gitignore`,
because it holds personal health data.

---

## How to compile and run

**Requirements:** a C++17 compiler (g++ 9 or newer, or clang++). Tested with Apple clang 17 on macOS and works with MinGW g++ on Windows.

### macOS / Linux

```bash
git clone https://github.com/Farangiz-Rakhmanova/MediMind.git
cd MediMind
g++ -std=c++17 -Wall -o medimind src/*.cpp
./medimind
```

### Windows (MinGW g++)

```bash
g++ -std=c++17 -Wall -o medimind.exe src/*.cpp
medimind.exe
```

### Visual Studio Code

Open the `MediMind` folder and press **Ctrl+Shift+B** (Cmd+Shift+B on Mac) to build with the task *Build MediMind*,
or run the task *Run MediMind* from **Terminal → Run Task**.

> Always run the program from the project folder (the folder that contains `src/`), because the data is saved in `./data/`.

---

## Sample input

Adding a medicine (user input after each prompt):

```
Enter your choice (0-5): 1
Medicine name: Spironolactone
Dose (e.g. 500 mg, 1 tablet): 25 mg
How many times per day? (1-6): 1
  Time #1 (HH:MM, 24-hour): 08:30
Notes (optional, press Enter to skip):
  COMBINATION WARNING
  - Spironolactone + Lisinopril: potassium level in the blood can become too high
Save it anyway? (y/n): y
  [OK] Spironolactone was added with ID 5 (1 dose(s) per day).
```

Data file format (`data/medications.csv`):

```
id,name,dose,times,startDate,notes
1,Metformin,500 mg,08:00;20:00,2026-12-01,take with meals
2,Lisinopril,10 mg,09:00,2026-12-01,for blood pressure
```

Dose log format (`data/dose_log.csv`, status `T` = taken, `M` = missed):

```
date,medId,time,status,loggedAt
2026-12-08,1,08:00,T,08:04
2026-12-08,3,13:00,M,14:30
```

---

## C++ concepts used

- **Control structures:** `while` loops, `for` loops, nested loops, `switch` on an `enum class`
- **Functions:** separate functions for every task, pass by reference (`int& expected`), default arguments
- **Arrays:** fixed array of structs for the interaction rules (`RULES[]`, size computed with `sizeof`)
- **Structures and classes:** `struct Medication`, `DoseRecord`, `ScheduleItem`, `InteractionRule`; `class MediMind` with private data
- **Strings:** `getline`, `find`, `substr`, case-insensitive comparison, trimming
- **Vectors and algorithms:** `std::vector`, `std::sort` with a lambda comparator, `std::find`
- **File handling:** `ifstream` / `ofstream`, CSV parsing, `std::filesystem` for safe saving and backups
- **Error handling:** `cin.fail()`, `cin.clear()`, `cin.ignore()`, `try` / `catch` for damaged file lines
- **Streams:** one `printWeeklyReport(std::ostream&)` function writes to the screen and to a file
- **Date and time:** `<ctime>` (`time`, `localtime`, `mktime`, `strftime`)

## Key algorithms

1. **Time as minutes:** `"08:30"` becomes `8 * 60 + 30 = 510`, so times can be compared and sorted.
2. **Schedule:** every (medicine, time) pair goes into one vector; `std::sort` orders it by time, then by name.
3. **Adherence:** `taken / expected * 100` over the last 7 days. Doses that were not logged count as missed; doses before the start date or later today are not counted.
4. **Combinations:** each pair `i < j` of medicines is compared with every rule in both orders (A + B or B + A); a rule matches when the medicine name contains the drug name.
5. **Safe save:** write `.tmp` → copy old file to `.bak` → rename `.tmp` to the real name.

## Future improvements

1. Real alarms and notifications in a mobile or desktop app
2. Several patient profiles for one caregiver
3. A professional drug database instead of our 12-rule list
4. Weekly report as a PDF to share with a doctor
5. Password protection for personal health data
