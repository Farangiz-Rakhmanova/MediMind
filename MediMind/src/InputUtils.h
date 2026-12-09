//  InputUtils.h contains safe input functions.

#ifndef INPUT_UTILS_H
#define INPUT_UTILS_H

#include <string>

int readInt(const std::string& prompt, int minValue, int maxValue);
std::string readText(const std::string& prompt, bool allowEmpty = false, int maxLength = 30);
int readTime(const std::string& prompt);          // returns minutes after midnight
bool readYesNo(const std::string& prompt);
void waitForEnter();

std::string trim(const std::string& text);        // removes spaces at both ends
std::string toLower(std::string text);            // "Aspirin" -> "aspirin"
void printLine(char symbol = '-', int length = 64);

#endif
