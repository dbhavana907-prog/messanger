#ifndef CLI_H
#define CLI_H

#include "../core/ChatSystem.h"
#include <string>
using namespace std;

class CLI {
private:
    ChatSystem& system;

    void manageContacts();
    void manageChats();
    void manageGroups();
    void accountSettings();

public:
    CLI(ChatSystem& sys);
    void start();
    void userMenu();
};

#endif