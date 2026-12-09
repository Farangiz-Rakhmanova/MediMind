// Medication.h contaions basic data structs used by the whole program.

#ifndef MEDICATION_H
#define MEDICATION_H

#include <string>
#include <vector>

struct Medication {
    int id = 0;                 
    std::string name;           
    std::string dose;           
    std::vector<int> times;     
    std::string startDate;     
    std::string notes;          
};

struct DoseRecord {
    std::string date;           
    int medId = 0;              
    int time = 0;               
    char status = 'T';          
    std::string loggedAt;      
};

struct ScheduleItem {
    int medIndex = 0;          
    int time = 0;               
};

#endif
