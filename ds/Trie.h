#ifndef TRIE_H
#define TRIE_H

#include <string>
#include <vector>
using namespace std;

struct TrieNode {
    TrieNode* child[26];
    bool isEnd;
    string word;

    TrieNode();
};

class Trie {
private:
    TrieNode* root;

    void dfs(TrieNode* node, vector<string>& res);

public:
    Trie();

    void insert(string word);
    vector<string> autocomplete(string prefix);
};

#endif