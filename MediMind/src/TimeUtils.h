//  TimeUtils.h contains helper functions for dates and times.
// All parts of project related to defining and reading the time and date from computer were made using AI assistance.
// This is mainly because we haven't worked with cctype and ctime libraries before,
// but we wanted our project to be more detailed and advanced. 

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
