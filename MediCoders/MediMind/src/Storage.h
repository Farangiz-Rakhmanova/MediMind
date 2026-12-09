//  Storage.h saving and loading data in CSV text files.

#ifndef STORAGE_H
#define STORAGE_H

#include "Medication.h"

#include <string>
#include <vector>


bool loadMedications(const std::string& path, std::vector<Medication>& meds, int& skippedLines);
bool loadDoseLog(const std::string& path, std::vector<DoseRecord>& log, int& skippedLines);


bool saveMedications(const std::string& path, const std::vector<Medication>& meds);
bool saveDoseLog(const std::string& path, const std::vector<DoseRecord>& log);

#endif
