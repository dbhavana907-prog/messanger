#include "FileHandler.h"
#include <fstream>
#include <sstream>

/* ================= USERS ================= */

void FileHandler::saveUser(string username, string password) {
    ofstream file("data/users.txt", ios::app);

    file << username << " " << password << "\n";

    file.close();
}

vector<pair<string,string>> FileHandler::loadUsers() {
    vector<pair<string,string>> users;

    ifstream file("data/users.txt");

    string u, p;

    while (file >> u >> p) {
        users.push_back({u, p});
    }

    file.close();

    return users;
}

/* ================= MESSAGES ================= */

void FileHandler::saveMessage(string sender, string receiver, string text) {
    ofstream file("data/messages.txt", ios::app);

    file << sender << "|" << receiver << "|" << text << "\n";

    file.close();
}

vector<string> FileHandler::loadMessages(string username) {
    vector<string> res;

    ifstream file("data/messages.txt");

    string line;

    while (getline(file, line)) {

        stringstream ss(line);

        string sender, receiver, msg;

        getline(ss, sender, '|');
        getline(ss, receiver, '|');
        getline(ss, msg);

        if (receiver == username) {
            res.push_back("From " + sender + ": " + msg);
        }
    }

    file.close();

    return res;
}