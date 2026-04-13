#ifndef CONTACT_H
#define CONTACT_H

#include <string>
#include <vector>
#include "Message.h"
using namespace std;

class Contact {
public:
    string name;
    string phone;

    vector<Message> messages;

    Contact();
    Contact(string n, string p);

    void addMessage(Message m);
    vector<Message> getMessages();
};

#endif