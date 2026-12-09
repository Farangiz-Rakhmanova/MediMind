[README.md](https://github.com/user-attachments/files/36079905/README.md)
# MediMind – Medication Reminder and Tracker

MediMind is a console program in C++ that helps people who take several medicines everyday.
In this program you can add medicines and the times when you take them, and the it shows you what to take today,
lets you mark each dose as taken or missed, warns you about dangerous medicine combinations,
and shows you weekly report of how well you followed your schedule during last 7 days.


## How to compile and run?

You need a C++17 compiler (g++ or clang++).

In **macOS** or **Linux** you have to do following:

```bash
g++ -std=c++17 -Wall -o medimind src/*.cpp
./medimind
```

In **Windows** you have to do following:

```bash
g++ -std=c++17 -Wall -o medimind.exe src/*.cpp
medimind.exe
```

This project was done in **VS Code**, and when running there you have to open the `MediMind` folder and press **Cmd+Shift+B** or **Ctrl+Shift+B** to build.

You have to run the program particularly from the `MediMind` folder, because `data` folder is created there. 


## How it works?

### Main menu

When the program starts, it shows today's date and time(reads from computer), how many doses you have already taken today,
what medicine you should take now, and it also reminds if some doses are overdue.
You choose what to do by typing a number from 0 to 5.

<img width="940" height="482" alt="telegram-cloud-photo-size-2-5242502507194428393-y" src="https://github.com/user-attachments/assets/55c4ef95-59c8-4b01-902e-a3e33b35f071" />


### 1. Add medication

Type the name, the dose, how many times a day, the time of each dose and note(it is optional).

Sample input:

```
Medicine name: Zodak
Dose (e.g. 500 mg, 1 tablet): 1 tablet
How many times per day? (1-6): 1
  Time #1 (HH:MM, 24-hour): 16:00
Notes (optional, press Enter to skip): After lunch
```

<img width="820" height="332" alt="telegram-cloud-photo-size-2-5242502507194428396-y" src="https://github.com/user-attachments/assets/a30deb8e-3af9-470f-8f4e-364a653528a3" />


If you type something wrong (letters instead of a number, a time like `25:00` or `8am`, empty name, medicine that already exists),
the program tells you what is wrong and asks to type something again.

### 2. View / Edit / Delete medications

Shows all your medicines in a table. From here you can change a medicine or delete it.

<img width="1256" height="446" alt="telegram-cloud-photo-size-2-5242502507194428397-y" src="https://github.com/user-attachments/assets/576a6bcd-6654-4ae8-a86b-f1c120a65baf" />

### 3. Today's schedule

Shows every dose for today in time order. Each dose has a status: `TAKEN`, `MISSED`, `DUE NOW`, `OVERDUE!` or `upcoming`.
You can mark a dose as taken or missed, or undo a mistake. If you try to mark a dose that is already taken, the program warns you about a double dose.

<img width="986" height="594" alt="telegram-cloud-photo-size-2-5242502507194428398-y" src="https://github.com/user-attachments/assets/4aeff2f1-26a1-489e-b9cd-93b1e7d50924" />

### 4. Weekly adherence report

Shows your kind of progress in the last 7 days, for each medicine and for each day,
with a rating: GOOD (80% or more), FAIR (50–79%) or POOR (below 50%). Doses that were not marked count as missed.
If you want to download your report(here only txt file), program will save it like `weekly_report.txt` in your `data` folder.

<img width="1196" height="850" alt="telegram-cloud-photo-size-2-5242502507194428404-y" src="https://github.com/user-attachments/assets/5827c961-2bd8-40c6-9b54-26359a439920" />

### 5. Check medicine combinations

Checks all your medicines against a list of 12 dangerous combinations and shows a warning if it finds some combinations that should be avoided. Also, 
the same check is done when you add a new medicine and it matches combination list.

<img width="1280" height="280" alt="telegram-cloud-photo-size-2-5242502507194428405-y" src="https://github.com/user-attachments/assets/a3c1ca0a-e59e-4a27-85ef-56e5ddb75f0a" />

### 0. Save and Exit

Every time it closes program and saves all changes, so data is never lost or missed.

<img width="934" height="562" alt="telegram-cloud-photo-size-2-5242502507194428406-y" src="https://github.com/user-attachments/assets/89e3f636-8c94-4fb4-a44e-a9c6de4f8bca" />

## Where the data is saved?

The program creates a `data` folder the first time it saves. Inside it there are two CSV files.

**`medications.csv`** – it contains one line for each medicine. 

<img width="1046" height="438" alt="telegram-cloud-photo-size-2-5244754307008111745-y" src="https://github.com/user-attachments/assets/0f7a27dd-9ef1-43d4-9018-7232f82ee4bc" />



**`dose_log.csv`** – it adds one line every time you mark a dose. `T` means taken, `M` means missed,
and `loggedAt` is the time you marked it.

<img width="606" height="692" alt="telegram-cloud-photo-size-2-5244754307008111744-x" src="https://github.com/user-attachments/assets/5f1809df-5393-4300-9387-f57ddd92c18f" />

