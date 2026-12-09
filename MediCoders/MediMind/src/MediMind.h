//  MediMind.h declares the main class: its data and its functions.

#ifndef MEDIMIND_H
#define MEDIMIND_H

#include "Medication.h"

#include <ostream>
#include <string>
#include <vector>

class MediMind {
public:
    MediMind();

    void loadData();
    void saveData();

    void addMedication();          
    void viewEditDelete();         
    void todaySchedule();          
    void weeklyReport();           
    void checkCombinations();      

    void printTodayStatus() const;

private:
    std::vector<Medication> meds;      
    std::vector<DoseRecord> doseLog;   
    int nextId;                        

    // helpers in MediMind.cpp 
    int findMedIndexById(int id) const;
    bool nameExists(const std::string& name, int skipId) const;
    std::vector<int> readDoseTimes() const;
    bool confirmInteractions(const std::string& name, int skipId) const;
    void printMedicationTable() const;
    void editMedication(int index);
    void deleteMedication(int index);

    // helpers in DoseTracker.cpp 
    std::vector<ScheduleItem> buildTodayList() const;
    int findRecordIndex(const std::string& date, int medId, int time) const;
    std::string doseStatusText(const Medication& med, int time, int nowMinutes) const;
    void printTodayTable(const std::vector<ScheduleItem>& items) const;
    void markDose(const std::vector<ScheduleItem>& items, char newStatus);
    void clearDose(const std::vector<ScheduleItem>& items);
    void countDoses(const Medication& med, int daysAgo, int& expected, int& taken) const;
    void printWeeklyReport(std::ostream& out) const;
};

#endif
