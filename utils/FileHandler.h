#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <string>
#include <vector>
using namespace std;

class FileHandler {
public:

    // USER FILES
    static void saveUser(string username, string password);
    static vector<pair<string,string>> loadUsers();

    // MESSAGE FILES
    static void saveMessage(string sender, string receiver, string text);
    static vector<string> loadMessages(string username);
};

#endif