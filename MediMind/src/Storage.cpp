//  Storage.cpp contains file handling with ifstream and ofstream.

//  Safe saving: we first write a temporary file (.tmp). Only if
//  that worked, the old file is copied to a backup (.bak) and the
//  temporary file is renamed to the real name. So a crash while
//  saving never destroys the old data.

#include "Storage.h"
#include "InputUtils.h"
#include "TimeUtils.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;
namespace fs = std::filesystem;


static vector<string> splitText(const string& line, char delimiter) {
    vector<string> parts;
    string current;
    for (char c : line) {
        if (c == delimiter) {
            parts.push_back(current);
            current = "";
        } else {
            current += c;
        }
    }
    parts.push_back(current);
    return parts;
}


static bool openForReading(const string& path, ifstream& in) {
    in.open(path);
    if (in.is_open()) return true;

    in.clear();
    in.open(path + ".bak");
    if (in.is_open()) {
        cout << "  [i] " << path << " not found - loading the backup copy.\n";
        return true;
    }
    return false;
}

static bool safeWriteFile(const string& path, const string& content) {
    string tempPath = path + ".tmp";
    string backupPath = path + ".bak";
    try {
        fs::path folder = fs::path(path).parent_path();
        if (!folder.empty()) fs::create_directories(folder);   

        ofstream out(tempPath);
        if (!out.is_open()) return false;
        out << content;
        out.close();
        if (out.fail()) return false;

        if (fs::exists(path)) {
            fs::copy_file(path, backupPath, fs::copy_options::overwrite_existing);
            fs::remove(path);
        }
        fs::rename(tempPath, path);
        return true;
    } catch (const fs::filesystem_error& error) {
        cout << "  [!] File error: " << error.what() << "\n";
        return false;
    }
}


bool loadMedications(const string& path, vector<Medication>& meds, int& skippedLines) {
    meds.clear();
    skippedLines = 0;

    ifstream in;
    if (!openForReading(path, in)) return false;

    string line;
    getline(in, line);                      
    while (getline(in, line)) {
        line = trim(line);
        if (line.empty()) continue;

        vector<string> fields = splitText(line, ',');
        try {
            if (fields.size() != 6) throw runtime_error("wrong number of fields");

            Medication med;
            med.id = stoi(fields[0]);        
            med.name = fields[1];
            med.dose = fields[2];
            med.startDate = fields[4];
            med.notes = fields[5];

            for (const string& timeText : splitText(fields[3], ';')) {
                int minutes;
                if (!parseTime(timeText, minutes)) throw runtime_error("bad time");
                med.times.push_back(minutes);
            }
            if (med.id <= 0 || med.name.empty() || med.times.empty()) throw runtime_error("missing data");

            meds.push_back(med);
        } catch (const exception&) {
            skippedLines++;                  
        }
    }
    return true;
}

bool saveMedications(const string& path, const vector<Medication>& meds) {
    ostringstream out;                       
    out << "id,name,dose,times,startDate,notes\n";
    for (const Medication& med : meds) {
        out << med.id << "," << med.name << "," << med.dose << ",";
        for (size_t i = 0; i < med.times.size(); i++) {
            if (i > 0) out << ";";
            out << minutesToTime(med.times[i]);
        }
        out << "," << med.startDate << "," << med.notes << "\n";
    }
    return safeWriteFile(path, out.str());
}



bool loadDoseLog(const string& path, vector<DoseRecord>& log, int& skippedLines) {
    log.clear();
    skippedLines = 0;

    ifstream in;
    if (!openForReading(path, in)) return false;

    string line;
    getline(in, line);                       
    while (getline(in, line)) {
        line = trim(line);
        if (line.empty()) continue;

        vector<string> fields = splitText(line, ',');
        try {
            if (fields.size() != 5) throw runtime_error("wrong number of fields");

            DoseRecord record;
            record.date = fields[0];
            record.medId = stoi(fields[1]);
            if (!parseTime(fields[2], record.time)) throw runtime_error("bad time");
            if (fields[3] != "T" && fields[3] != "M") throw runtime_error("bad status");
            record.status = fields[3][0];
            record.loggedAt = fields[4];

            log.push_back(record);
        } catch (const exception&) {
            skippedLines++;
        }
    }
    return true;
}

bool saveDoseLog(const string& path, const vector<DoseRecord>& log) {
    ostringstream out;
    out << "date,medId,time,status,loggedAt\n";
    for (const DoseRecord& record : log) {
        out << record.date << "," << record.medId << "," << minutesToTime(record.time) << ","
            << record.status << "," << record.loggedAt << "\n";
    }
    return safeWriteFile(path, out.str());
}
