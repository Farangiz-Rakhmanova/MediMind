//  InputUtils.h contains safe input functions.

#ifndef INPUT_UTILS_H
#define INPUT_UTILS_H

#include <string>

int readInt(const std::string& prompt, int minValue, int maxValue);
std::string readText(const std::string& prompt, bool allowEmpty = false, int maxLength = 30);
int readTime(const std::string& prompt);          
bool readYesNo(const std::string& prompt);
void waitForEnter();

std::string trim(const std::string& text);        
std::string toLower(std::string text);            
void printLine(char symbol = '-', int length = 64);

#endif
