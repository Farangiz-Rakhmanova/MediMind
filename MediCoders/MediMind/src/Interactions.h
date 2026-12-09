//  Interactions.h contains "do not combine" list and functions that check the user's medicines.

#ifndef INTERACTIONS_H
#define INTERACTIONS_H

#include "Medication.h"

#include <string>
#include <vector>

struct InteractionRule {
    std::string drugA;      
    std::string drugB;      
    std::string reason;     
};


std::vector<std::string> findInteractions(const std::string& newName,
                                          const std::vector<Medication>& meds,
                                          int skipId);


std::vector<std::string> checkAllPairs(const std::vector<Medication>& meds);

int interactionRuleCount();

#endif
