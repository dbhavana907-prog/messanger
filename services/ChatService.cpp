#include "ChatService.h"
#include <fstream>
#include <sstream>

void ChatService::saveMessage(string sender, string receiver, string text) {

    ofstream file("data/messages.txt", ios::app);

    file << sender << "|" << receiver << "|" << text << "\n";

    file.close();
}

vector<string> ChatService::loadChat(string u1, string u2) {

    vector<string> chat;

    ifstream file("data/messages.txt");
    string line;

    while (getline(file, line)) {

        stringstream ss(line);
        string s, r, msg;

        getline(ss, s, '|');
        getline(ss, r, '|');
        getline(ss, msg);

        if ((s == u1 && r == u2) || (s == u2 && r == u1)) {
            chat.push_back(s + ": " + msg);
        }
    }

    return chat;
}

string ChatService::getBotReply(string msg) {
    return bot.getReply(msg);
}