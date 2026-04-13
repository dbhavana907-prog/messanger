#ifndef SEARCHENGINE_H
#define SEARCHENGINE_H

#include <string>
#include <vector>
using namespace std;

class SearchEngine {
public:
    int editDistance(string a, string b);

    string suggest(string input, vector<string> words);
};

#endif