#include "CLI.h"
#include <iostream>
using namespace std;

CLI::CLI(ChatSystem& sys) : system(sys) {}

/* ================= START ================= */

void CLI::start() {

    while (true) {

        cout << "\n===== SMART MESSENGER =====\n";
        cout << "1. Signup\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";

        string input;
        getline(cin, input);

        int choice;

        try {
            choice = stoi(input);
        } catch (...) {
            cout << "Invalid choice\n";
            continue;
        }

        if (choice == 1) {

            string u, p;

            cout << "Username: ";
            getline(cin, u);

            cout << "Password: ";
            getline(cin, p);

            system.signup(u, p);
        }

        else if (choice == 2) {

            string u, p;

            cout << "Username: ";
            getline(cin, u);

            cout << "Password: ";
            getline(cin, p);

            if (system.login(u, p)) {
                userMenu();
            }
        }

        else if (choice == 3) {
            cout << "Exiting...\n";
            break;
        }

        else {
            cout << "Invalid choice\n";
        }
    }
}

/* ================= USER MENU ================= */

void CLI::userMenu() {

    while (true) {

        cout << "\n===== USER MENU =====\n";
        cout << "1. MANAGE CONTACTS\n";
        cout << "2. MANAGE CHATS\n";
        cout << "3. MANAGE GROUPS\n";
        cout << "4. ACCOUNT SETTINGS\n";
        cout << "5. LOGOUT\n";
        cout << "Enter choice: ";

        string input;
        getline(cin, input);

        int choice;

        try {
            choice = stoi(input);
        } catch (...) {
            cout << "Invalid choice\n";
            continue;
        }

        if (choice == 1) {
            manageContacts();
        }

        else if (choice == 2) {
            manageChats();
        }

        else if (choice == 3) {
            manageGroups();
        }

        else if (choice == 4) {
            accountSettings();
        }

        else if (choice == 5) {
            system.logout();
            cout << "Logged out\n";
            return;
        }

        else {
            cout << "Invalid choice\n";
        }
    }
}

/* ================= MANAGE CONTACTS ================= */

void CLI::manageContacts() {

    while (true) {

        cout << "\n--- MANAGE CONTACTS ---\n";
        cout << "1. Add Contact\n";
        cout << "2. Show Contacts\n";
        cout << "3. Search Contact\n";
        cout << "4. Edit Contact\n";
        cout << "5. Delete Contact\n";
        cout << "6. Back to Main Menu\n";
        cout << "Enter choice: ";

        string input;
        getline(cin, input);

        int choice;

        try {
            choice = stoi(input);
        } catch (...) {
            cout << "Invalid choice\n";
            continue;
        }

        if (choice == 1) {

            string name, phone;

            cout << "Contact name: ";
            getline(cin, name);

            cout << "Phone: ";
            getline(cin, phone);

            system.getCurrentUser()->addContact(name, phone);
        }

        else if (choice == 2) {
            system.getCurrentUser()->showContacts();
        }

        else if (choice == 3) {

            string prefix;

            cout << "Search: ";
            getline(cin, prefix);

            system.getCurrentUser()->searchContact(prefix);
        }

        else if (choice == 4) {

            string oldName, newName;

            cout << "Enter existing contact name: ";
            getline(cin, oldName);

            cout << "Enter new name: ";
            getline(cin, newName);

            system.getCurrentUser()->editContact(oldName, newName);
        }

        else if (choice == 5) {

            string name;

            cout << "Enter contact name to delete: ";
            getline(cin, name);

            system.getCurrentUser()->deleteContact(name);
        }

        else if (choice == 6) {
            return;
        }

        else {
            cout << "Invalid choice\n";
        }
    }
}

/* ================= MANAGE CHATS ================= */

void CLI::manageChats() {

    while (true) {

        cout << "\n--- MANAGE CHATS ---\n";
        cout << "1. Send Message\n";
        cout << "2. Check Inbox\n";
        cout << "3. View Chat History\n";
        cout << "4. Back to Main Menu\n";
        cout << "Enter choice: ";

        string input;
        getline(cin, input);

        int choice;

        try {
            choice = stoi(input);
        } catch (...) {
            cout << "Invalid choice\n";
            continue;
        }

        if (choice == 1) {

            string to, msg;

            cout << "Send to: ";
            getline(cin, to);

            cout << "Message: ";
            getline(cin, msg);

            system.sendMessage(to, msg);
        }

        else if (choice == 2) {
            system.getCurrentUser()->readInbox();
        }

        else if (choice == 3) {

            cout << "\n--- VIEW CHAT HISTORY ---\n";
            cout << "1. View User Chat\n";
            cout << "2. View Group Chat\n";
            cout << "Enter choice: ";

            string chatInput;
            getline(cin, chatInput);

            if (chatInput == "1") {

                string username;

                cout << "Enter username: ";
                getline(cin, username);

                system.viewChat(username);
            }

            else if (chatInput == "2") {

                string groupName;

                cout << "Enter group name: ";
                getline(cin, groupName);

                system.viewChat(groupName);
            }

            else {
                cout << "Invalid choice\n";
            }
        }

        else if (choice == 4) {
            return;
        }

        else {
            cout << "Invalid choice\n";
        }
    }
}

/* ================= MANAGE GROUPS ================= */

void CLI::manageGroups() {

    while (true) {

        cout << "\n--- MANAGE GROUPS ---\n";
        cout << "1. Create Group\n";
        cout << "2. Send Group Message\n";
        cout << "3. Add Member to Group\n";
        cout << "4. Remove Member from Group\n";
        cout << "5. Show Group Members\n";
        cout << "6. Back to Main Menu\n";
        cout << "Enter choice: ";

        string input;
        getline(cin, input);

        int choice;

        try {
            choice = stoi(input);
        } catch (...) {
            cout << "Invalid choice\n";
            continue;
        }

        if (choice == 1) {

            string groupName;
            cout << "Group name: ";
            getline(cin, groupName);

            vector<string> members;
            string inputN;
            int n;

            cout << "Number of members: ";
            getline(cin, inputN);

            try {
                n = stoi(inputN);
            } catch (...) {
                cout << "Invalid number\n";
                continue;
            }

            for (int i = 0; i < n; i++) {
                string name;
                cout << "Member " << i + 1 << ": ";
                getline(cin, name);
                members.push_back(name);
            }

            system.createGroup(groupName, members);
        }

        else if (choice == 2) {

            string groupName, msg;

            cout << "Group name: ";
            getline(cin, groupName);

            cout << "Message: ";
            getline(cin, msg);

            system.sendGroupMessage(groupName, msg);
        }

        else if (choice == 3) {

            string groupName, member;

            cout << "Group name: ";
            getline(cin, groupName);

            cout << "Member name: ";
            getline(cin, member);

            system.addMemberToGroup(groupName, member);
        }

        else if (choice == 4) {

            string groupName, member;

            cout << "Group name: ";
            getline(cin, groupName);

            cout << "Member to remove: ";
            getline(cin, member);

            system.removeMemberFromGroup(groupName, member);
        }

        else if (choice == 5) {

            string groupName;

            cout << "Group name: ";
            getline(cin, groupName);

            system.showGroupMembers(groupName);
        }

        else if (choice == 6) {
            return;
        }

        else {
            cout << "Invalid choice\n";
        }
    }
}

/* ================= ACCOUNT SETTINGS ================= */

void CLI::accountSettings() {

    while (true) {

        cout << "\n--- ACCOUNT SETTINGS ---\n";
        cout << "1. View My Profile\n";
        cout << "2. Edit Profile\n";
        cout << "3. Show Logged-in User\n";
        cout << "4. Back to Main Menu\n";
        cout << "Enter choice: ";

        string input;
        getline(cin, input);

        int choice;

        try {
            choice = stoi(input);
        } catch (...) {
            cout << "Invalid choice\n";
            continue;
        }

        if (choice == 1) {
            system.getCurrentUser()->showProfile();
        }

        else if (choice == 2) {
            system.getCurrentUser()->editProfile();
        }

        else if (choice == 3) {
            system.showCurrentUser();
        }

        else if (choice == 4) {
            return;
        }

        else {
            cout << "Invalid choice\n";
        }
    }
}