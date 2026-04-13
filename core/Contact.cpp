#include "Contact.h"

Contact::Contact() {}

Contact::Contact(string n, string p) {
    name = n;
    phone = p;
}

void Contact::addMessage(Message m) {
    messages.push_back(m);
}

vector<Message> Contact::getMessages() {
    return messages;
}