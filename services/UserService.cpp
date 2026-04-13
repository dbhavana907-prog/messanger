#include "UserService.h"
#include <iostream>

UserService::UserService(unordered_map<string, User>* u) {
    users = u;
}

/* ================= SIGNUP ================= */

bool UserService::signup(string username, string password) {

    if (users->find(username) != users->end()) {
        cout << "User already exists\n";
        return false;
    }

    (*users)[username] = User(username, password);

    cout << "User created successfully\n";
    return true;
}

/* ================= LOGIN ================= */

User* UserService::login(string username, string password) {

    if (users->find(username) == users->end()) {
        cout << "User not found\n";
        return nullptr;
    }

    if ((*users)[username].password != password) {
        cout << "Wrong password\n";
        return nullptr;
    }

    cout << "Login successful\n";
    return &((*users)[username]);
}