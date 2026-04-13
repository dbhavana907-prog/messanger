#include "ChatBot.h"
#include <algorithm>

string ChatBot::getReply(string msg) {

    // lowercase
    transform(msg.begin(), msg.end(), msg.begin(), ::tolower);

    // greetings
    if (msg.find("hi") != string::npos || msg.find("hello") != string::npos)
        return "Hey there!  How can I help you today?";

    // emotions
    if (msg.find("sad") != string::npos || msg.find("depressed") != string::npos)
        return "I'm really sorry you're feeling this way. I'm here to listen ";

    if (msg.find("happy") != string::npos)
        return "That's awesome!  What made your day good?";

    // questions
    if (msg.find("how are you") != string::npos)
        return "I'm just a bot, but I'm doing great!  What about you?";

    // help
    if (msg.find("help") != string::npos)
        return "Sure! You can ask me anything or just chat with me ";

    // studies
    if (msg.find("exam") != string::npos || msg.find("study") != string::npos)
        return "Stay consistent and take breaks. You got this! ";

    // fallback (AI feel)
    return "Hmm... that's interesting  Tell me more about it!";
}