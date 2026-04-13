#include "TimeUtils.h"

string TimeUtils::getCurrentTime() {
    time_t now = time(0);
    return formatTime(now);
}

string TimeUtils::formatTime(time_t t) {
    char buf[30];
    tm* timeinfo = localtime(&t);

    strftime(buf, 30, "%d-%m-%Y %H:%M", timeinfo);

    return string(buf);
}