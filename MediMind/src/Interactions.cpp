//Provided 12 ruled combination warning list isn't 100% accurate, this list was created only as an example 
//for this project particularly, and all names of medications, their containing and dangerous combinations
//were taken from internet sources and AI(Claude) recommendations. If this program is introduced to real users one day, 
//combination lists should be created by the help of medical specialists.

#include "Interactions.h"
#include "InputUtils.h"

#include <string>
#include <vector>

using namespace std;

static const InteractionRule RULES[] = {
    {"warfarin",     "aspirin",        "higher risk of serious bleeding"},
    {"warfarin",     "ibuprofen",      "higher risk of serious bleeding"},
    {"warfarin",     "naproxen",       "higher risk of serious bleeding"},
    {"aspirin",      "ibuprofen",      "ibuprofen can block the heart-protecting effect of aspirin; stomach bleeding risk"},
    {"ibuprofen",    "naproxen",       "two painkillers of the same type (NSAIDs): stomach and kidney damage"},
    {"clopidogrel",  "omeprazole",     "omeprazole can make clopidogrel work less well"},
    {"simvastatin",  "clarithromycin", "risk of serious muscle damage"},
    {"sildenafil",   "nitroglycerin",  "dangerous drop in blood pressure"},
    {"tramadol",     "sertraline",     "risk of serotonin syndrome"},
    {"tramadol",     "fluoxetine",     "risk of serotonin syndrome"},
    {"lisinopril",   "spironolactone", "potassium level in the blood can become too high"},
    {"methotrexate", "trimethoprim",   "can seriously damage blood cells"}
};

static const int RULE_COUNT = sizeof(RULES) / sizeof(RULES[0]);

int interactionRuleCount() {
    return RULE_COUNT;
}


static bool nameContains(const string& medName, const string& drug) {
    return toLower(medName).find(drug) != string::npos;
}

static bool pairMatchesRule(const string& name1, const string& name2, const InteractionRule& rule) {
    bool sameOrder     = nameContains(name1, rule.drugA) && nameContains(name2, rule.drugB);
    bool oppositeOrder = nameContains(name1, rule.drugB) && nameContains(name2, rule.drugA);
    return sameOrder || oppositeOrder;
}

vector<string> findInteractions(const string& newName, const vector<Medication>& meds, int skipId) {
    vector<string> warnings;
    for (const Medication& med : meds) {
        if (med.id == skipId) continue;
        for (int r = 0; r < RULE_COUNT; r++) {
            if (pairMatchesRule(newName, med.name, RULES[r])) {
                warnings.push_back(newName + " + " + med.name + ": " + RULES[r].reason);
            }
        }
    }
    return warnings;
}

vector<string> checkAllPairs(const vector<Medication>& meds) {
    vector<string> warnings;
    for (size_t i = 0; i < meds.size(); i++) {
        for (size_t j = i + 1; j < meds.size(); j++) {
            for (int r = 0; r < RULE_COUNT; r++) {
                if (pairMatchesRule(meds[i].name, meds[j].name, RULES[r])) {
                    warnings.push_back(meds[i].name + " + " + meds[j].name + ": " + RULES[r].reason);
                }
            }
        }
    }
    return warnings;
}
