#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

class Graph {
private:
    unordered_map<string, vector<string>> adj;

public:
    void addEdge(string u, string v);

    vector<string> getFriends(string user);

    vector<string> bfs(string start);

    bool areConnected(string u, string v);
};

#endif