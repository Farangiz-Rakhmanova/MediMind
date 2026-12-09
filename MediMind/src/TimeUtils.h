//  TimeUtils.h contains helper functions for dates and times.

#ifndef TIME_UTILS_H
#define TIME_UTILS_H

#include <string>

std::string todayDate();                      
std::string dateDaysAgo(int days);            
std::string weekdayDaysAgo(int days);         
std::string todayLongText();                  
int currentMinutes();                         
std::string minutesToTime(int minutes);       
std::string durationText(int minutes);        
bool parseTime(const std::string& text, int& minutes);  

#endif
