#include "Message.h"
#include <sstream>

Message::Message(string s, string t) {
    sender = s;
    text = t;
    timestamp = time(0);
}

string Message::getTime() const {
    char buf[30];
    tm* t = localtime(&timestamp);
    strftime(buf, 30, "%d-%m-%Y %H:%M", t);
    return string(buf);
}