#ifndef CHATSERVICE_H
#define CHATSERVICE_H

#include "../core/Message.h"
#include "../features/ChatBot.h"
#include <vector>
#include <string>

class ChatService {
private:
    ChatBot bot;

public:
    void saveMessage(string sender, string receiver, string text);
    vector<string> loadChat(string user1, string user2);

    string getBotReply(string msg);
};

#endif