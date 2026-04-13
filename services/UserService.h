#ifndef USERSERVICE_H
#define USERSERVICE_H

#include "../core/User.h"
#include <unordered_map>
using namespace std;

class UserService {
private:
    unordered_map<string, User>* users;

public:
    UserService(unordered_map<string, User>* u);

    bool signup(string username, string password);
    User* login(string username, string password);
};

#endif