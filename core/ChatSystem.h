#ifndef CHATSYSTEM_H
#define CHATSYSTEM_H

#include <unordered_map>
#include <map>
#include <vector>
#include <iostream>

#include "User.h"
#include "../services/ChatService.h"

using namespace std;

class ChatSystem {
private:
    unordered_map<string, User> users;
    User* currentUser;

    ChatService chatService;

    // 🔥 GROUP STORAGE
    map<string, vector<string>> groups;
    map<string, string> groupAdmin;

public:
    ChatSystem();

    // AUTH
    void signup(string u, string p);
    bool login(string u, string p);
    void logout();

    // INDIVIDUAL CHAT
    void sendMessage(string to, string text);
    void checkInbox();
    void viewChat(string otherUser);

    // 🔥 GROUP CHAT
    void createGroup(string groupName, vector<string> members);
    void sendGroupMessage(string groupName, string text);
    void addMemberToGroup(string groupName, string member);
    void removeMemberFromGroup(string groupName, string member);
    void showGroupMembers(string groupName);
    void showCurrentUser();
    User* getCurrentUser();
};

#endif