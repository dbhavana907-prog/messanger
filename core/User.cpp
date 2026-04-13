#include "User.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <cctype>
using namespace std;

/* ================= EDIT DISTANCE ================= */

int editDistance(string a, string b) {

    int m = a.size(), n = b.size();

    vector<vector<int>> dp(m+1, vector<int>(n+1));

    for (int i = 0; i <= m; i++) dp[i][0] = i;
    for (int j = 0; j <= n; j++) dp[0][j] = j;

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {

            if (a[i-1] == b[j-1])
                dp[i][j] = dp[i-1][j-1];
            else
                dp[i][j] = 1 + min({
                    dp[i-1][j],
                    dp[i][j-1],
                    dp[i-1][j-1]
                });
        }
    }

    return dp[m][n];
}

/* ================= LOWERCASE ================= */

string toLower(string s) {
    for (char &c : s)
        c = tolower(c);
    return s;
}

/* ================= CONSTRUCTORS ================= */

User::User() {}

User::User(string u, string p) {
    username = u;
    password = p;
    phone = "";
    about = "";
}

/* ================= CONTACT MANAGEMENT ================= */

void User::addContact(string name, string phone) {

    contacts[name] = Contact(name, phone);
    trie.insert(name);

    cout << "Contact added\n";
}

void User::showContacts() {

    if (contacts.empty()) {
        cout << "No contacts\n";
        return;
    }

    for (auto &p : contacts) {
        cout << p.second.name << " - " << p.second.phone << endl;
    }
}

bool User::hasContact(string name) {

    string input = toLower(name);

    for (auto &p : contacts) {
        if (toLower(p.first) == input)
            return true;
    }

    return false;
}

Contact* User::getContact(string name) {

    string input = toLower(name);

    for (auto &p : contacts) {
        if (toLower(p.first) == input)
            return &contacts[p.first];
    }

    return nullptr;
}

/* ================= MESSAGING ================= */

void User::receiveMessage(Message m) {
    inbox.push(m);
}

void User::readInbox() {

    while (!inbox.empty()) {

        Message m = inbox.front();
        inbox.pop();

        cout << "\nFrom: " << m.sender
             << "\nMsg: " << m.text
             << "\nTime: " << m.getTime()
             << "\n";
    }
}

/* ================= SEARCH CONTACT ================= */

void User::searchContact(string prefix) {

    prefix = toLower(prefix);

    if (prefix.empty()) {
        cout << "Enter valid prefix\n";
        return;
    }

    vector<pair<int, string>> ranked;

    for (auto &p : contacts) {

        string name = p.first;
        string lowerName = toLower(name);

        int score;

        if (lowerName.find(prefix) == 0) {
            score = 0;
        }
        else {
            if (abs((int)prefix.size() - (int)lowerName.size()) > 3)
                continue;

            score = editDistance(prefix, lowerName);
        }

        ranked.push_back({score, name});

        if (ranked.size() > 20) break;
    }

    if (ranked.empty()) {
        cout << "No matches found\n";
        return;
    }

    sort(ranked.begin(), ranked.end());

    cout << "Best matches:\n";

    int count = 0;

    for (auto &p : ranked) {

        if (p.first > 3) continue;

        cout << "-> " << p.second << endl;

        count++;

        if (count == 5) break;
    }

    if (count == 0)
        cout << "No matches found\n";
}

/* ================= DELETE CONTACT ================= */

void User::deleteContact(string name) {

    string input = toLower(name);

    for (auto it = contacts.begin(); it != contacts.end(); it++) {

        if (toLower(it->first) == input) {

            contacts.erase(it);

            cout << "Contact deleted\n";
            return;
        }
    }

    cout << "Contact not found\n";
}

/* ================= PROFILE ================= */
void User::showProfile() {

    cout << "\n===== MY PROFILE =====\n";

    cout << "Username: " << username << endl;

    if (phone.empty())
        cout << "Phone: Not set\n";
    else
        cout << "Phone: " << phone << endl;

    if (about.empty())
        cout << "About: Not set\n";
    else
        cout << "About: " << about << endl;
}

/* ================= EDIT CONTACT ================= */

void User::editContact(string oldName, string newName) {

    string oldLower = toLower(oldName);

    for (auto it = contacts.begin(); it != contacts.end(); it++) {

        if (toLower(it->first) == oldLower) {

            string phone = it->second.phone;

            contacts.erase(it);

            contacts[newName] = Contact(newName, phone);
            trie.insert(newName);   // keep autocomplete working

            cout << "Contact updated successfully\n";
            return;
        }
    }

    cout << "Contact not found\n";
}

void User::editProfile() {

    while (true) {

        cout << "\n===== EDIT PROFILE =====\n";
        cout << "1 Change Username\n";
        cout << "2 Change Phone\n";
        cout << "3 Change About\n";
        cout << "4 Back\n";
        cout << "Enter choice: ";

        string input;
        getline(cin, input);

        int choice;

        try {
            choice = stoi(input);
        } catch (...) {
            cout << "Invalid input\n";
            continue;
        }

        if (choice == 1) {

            string newName;
            cout << "Enter new username: ";
            getline(cin, newName);

            if (newName.empty()) {
                cout << "Invalid name\n";
                continue;
            }

            username = newName;
            cout << "Username updated\n";
        }

        else if (choice == 2) {

            string newPhone;
            cout << "Enter phone number: ";
            getline(cin, newPhone);

            phone = newPhone;
            cout << "Phone updated\n";
        }

        else if (choice == 3) {

            string newAbout;
            cout << "Enter about: ";
            getline(cin, newAbout);

            about = newAbout;
            cout << "About updated\n";
        }

        else if (choice == 4) {
            return;
        }

        else {
            cout << "Invalid choice\n";
        }
    }
}