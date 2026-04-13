#ifndef TIMEUTILS_H
#define TIMEUTILS_H

#include <string>
#include <ctime>
using namespace std;

class TimeUtils {
public:
    static string getCurrentTime();
    static string formatTime(time_t t);
};

#endif