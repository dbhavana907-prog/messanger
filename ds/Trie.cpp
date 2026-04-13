#include "Trie.h"
#include <cctype>

TrieNode::TrieNode() {
    isEnd = false;
    word = "";
    for (int i = 0; i < 26; i++)
        child[i] = nullptr;
}

Trie::Trie() {
    root = new TrieNode();
}

void Trie::insert(string word) {
    TrieNode* node = root;

    for (char c : word) {
        c = tolower(c);
        if (c < 'a' || c > 'z') continue;

        int idx = c - 'a';

        if (!node->child[idx])
            node->child[idx] = new TrieNode();

        node = node->child[idx];
    }

    node->isEnd = true;
    node->word = word;
}

void Trie::dfs(TrieNode* node, vector<string>& res) {
    if (!node) return;

    if (node->isEnd)
        res.push_back(node->word);

    for (int i = 0; i < 26; i++)
        dfs(node->child[i], res);
}

vector<string> Trie::autocomplete(string prefix) {
    TrieNode* node = root;

    for (char c : prefix) {
        c = tolower(c);
        if (c < 'a' || c > 'z') continue;

        int idx = c - 'a';

        if (!node->child[idx])
            return {};

        node = node->child[idx];
    }

    vector<string> res;
    dfs(node, res);
    return res;
}