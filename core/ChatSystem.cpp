#include "ChatSystem.h"

/* ================= CONSTRUCTOR ================= */

ChatSystem::ChatSystem() {
    currentUser = nullptr;
}

/* ================= SIGNUP ================= */

void ChatSystem::signup(string u, string p) {

    if (users.find(u) != users.end()) {
        cout << "User already exists\n";
        return;
    }

    users[u] = User(u, p);

    cout << "User created successfully\n";
}

/* ================= LOGIN ================= */

bool ChatSystem::login(string u, string p) {

    if (users.find(u) == users.end()) {
        cout << "User not found\n";
        return false;
    }

    if (users[u].password != p) {
        cout << "Wrong password\n";
        return false;
    }

    currentUser = &users[u];

    cout << "Logged in as " << u << endl;
    return true;
}

/* ================= LOGOUT ================= */

void ChatSystem::logout() {
    currentUser = nullptr;
}

/* ================= SEND MESSAGE ================= */

void ChatSystem::sendMessage(string to, string text) {

    if (!currentUser) {
        cout << "Login first\n";
        return;
    }

    // lowercase helper
    auto toLower = [](string s) {
        for (char &c : s) c = tolower(c);
        return s;
    };

    string input = toLower(to);

    // 🤖 AI chatbot
    if (input == "ai") {

        string reply = chatService.getBotReply(text);

        cout << "AI: " << reply << endl;

        chatService.saveMessage(currentUser->username, "AI", text);
        chatService.saveMessage("AI", currentUser->username, reply);

        return;
    }

    // 🔍 find user (case-insensitive + partial match)
    string bestUser = "";

    for (auto &p : users) {

        string uname = toLower(p.first);

        if (uname == input) {
            bestUser = p.first;
            break;
        }

        if (uname.find(input) != string::npos) {
            bestUser = p.first;
        }
    }

    if (bestUser == "") {
        cout << "User not found\n";
        return;
    }

    Message m(currentUser->username, text);

    users[bestUser].receiveMessage(m);

    chatService.saveMessage(currentUser->username, bestUser, text);

    cout << "Message sent to " << bestUser << endl;
}

/* ================= CHECK INBOX ================= */

void ChatSystem::checkInbox() {

    if (!currentUser) return;

    cout << "\n===== INBOX =====\n";

    currentUser->readInbox();
}

/* ================= VIEW CHAT ================= */

void ChatSystem::viewChat(string name) {

    if (!currentUser) return;

    // 🔹 check if group
    if (groups.find(name) != groups.end()) {

        cout << "\n===== GROUP CHAT: " << name << " =====\n";

        auto chat = chatService.loadChat(currentUser->username, name);

        if (chat.empty()) {
            cout << "No chat history\n";
            return;
        }

        for (auto &msg : chat) {

            // replace current user with "You"
            if (msg.find(currentUser->username + ":") == 0) {

                string formatted = msg;
                formatted.replace(0, currentUser->username.size(), "You");

                cout << formatted << endl;
            }
            else {
                cout << msg << endl;
            }
        }
    }

    // 🔹 else normal user chat
    else {

        cout << "\n===== CHAT WITH " << name << " =====\n";

        auto chat = chatService.loadChat(currentUser->username, name);

        if (chat.empty()) {
            cout << "No chat history\n";
            return;
        }

        for (auto &msg : chat) {

            if (msg.find(currentUser->username + ":") == 0) {

                string formatted = msg;
                formatted.replace(0, currentUser->username.size(), "You");

                cout << formatted << endl;
            }
            else {
                cout << msg << endl;
            }
        }
    }
}

/* ================= GET CURRENT USER ================= */

User* ChatSystem::getCurrentUser() {
    return currentUser;
}

/* ================= CREATE GROUP ================= */

void ChatSystem::createGroup(string groupName, vector<string> members) {

    if (!currentUser) {
        cout << "Login first\n";
        return;
    }

    if (groups.find(groupName) != groups.end()) {
        cout << "Group already exists\n";
        return;
    }

    groups[groupName] = members;

    groupAdmin[groupName] = currentUser->username;

    cout << "Group created with admin: "
         << currentUser->username << endl;
}

/* ================= SEND GROUP MESSAGE ================= */

void ChatSystem::sendGroupMessage(string groupName, string text) {

    if (!currentUser) {
        cout << "Login first\n";
        return;
    }

    if (groups.find(groupName) == groups.end()) {
        cout << "Group not found\n";
        return;
    }

    auto members = groups[groupName];

    for (auto &u : members) {

        if (u == currentUser->username)
            continue;

        Message m(currentUser->username + " (group)", text);

        users[u].receiveMessage(m);

        chatService.saveMessage(currentUser->username, groupName, text);
    }

    cout << "Message sent to group\n";
}

/* ================= ADD MEMBER ================= */

void ChatSystem::addMemberToGroup(string groupName, string member) {

    if (groups.find(groupName) == groups.end()) {
        cout << "Group not found\n";
        return;
    }

    if (groupAdmin[groupName] != currentUser->username) {
        cout << "Only admin can add members\n";
        return;
    }

    vector<string> &members = groups[groupName];

    for (auto &m : members) {
        if (m == member) {
            cout << "Member already exists\n";
            return;
        }
    }

    members.push_back(member);

    cout << member << " added to group\n";
}

/* ================= REMOVE MEMBER ================= */

void ChatSystem::removeMemberFromGroup(string groupName, string member) {

    if (groups.find(groupName) == groups.end()) {
        cout << "Group not found\n";
        return;
    }

    if (groupAdmin[groupName] != currentUser->username) {
        cout << "Only admin can remove members\n";
        return;
    }

    vector<string> &members = groups[groupName];

    for (auto it = members.begin(); it != members.end(); it++) {

        if (*it == member) {

            members.erase(it);

            cout << member << " removed from group\n";
            return;
        }
    }

    cout << "Member not found\n";
}

/* ================= SHOW GROUP MEMBERS ================= */

void ChatSystem::showGroupMembers(string groupName) {

    if (groups.find(groupName) == groups.end()) {
        cout << "Group not found\n";
        return;
    }

    cout << "Group: " << groupName << endl;
    cout << "Admin: " << groupAdmin[groupName] << endl;

    cout << "Members:\n";

    for (auto &m : groups[groupName]) {
        cout << "- " << m << endl;
    }
}

void ChatSystem::showCurrentUser() {

    if (!currentUser) {
        cout << "No user logged in\n";
        return;
    }

    cout << "\n===== CURRENT USER =====\n";
    cout << "Logged in as: " << currentUser->username << endl;
}