#ifndef MESSAGE_H
#define MESSAGE_H

#include <string>
#include <ctime>
using namespace std;

class Message {
public:
    string sender;
    string text;
    time_t timestamp;

    Message(string s="", string t="");

    string getTime() const;
};

#endif