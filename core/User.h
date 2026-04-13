#ifndef USER_H
#define USER_H

#include <string>
#include <map>
#include <queue>
#include "../ds/Trie.h"
#include "Contact.h"
#include "Message.h"

using namespace std;

class User {
public:
    string username;
    string password;
    string phone;
    string about;
    map<string, Contact> contacts;
    queue<Message> inbox;

    Trie trie;   // 🔥 for autocomplete

    User();
    User(string u, string p);

    void addContact(string name, string phone);
    void showContacts();

    bool hasContact(string name);
    Contact* getContact(string name);

    void receiveMessage(Message m);
    void readInbox();

    // 🔥 SEARCH FUNCTION
    void searchContact(string prefix);
    void deleteContact(string name);
    void showProfile();
    void editProfile();
    void editContact(string oldName, string newName);
};

#endif