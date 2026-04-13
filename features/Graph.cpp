#include "Graph.h"
#include <queue>
#include <unordered_map>

void Graph::addEdge(string u, string v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
}

vector<string> Graph::getFriends(string user) {
    return adj[user];
}

vector<string> Graph::bfs(string start) {

    vector<string> result;
    unordered_map<string, bool> visited;

    queue<string> q;
    q.push(start);
    visited[start] = true;

    while(!q.empty()) {

        string cur = q.front();
        q.pop();

        result.push_back(cur);

        for(string nei : adj[cur]) {
            if(!visited[nei]) {
                visited[nei] = true;
                q.push(nei);
            }
        }
    }

    return result;
}

bool Graph::areConnected(string u, string v) {

    unordered_map<string, bool> visited;
    queue<string> q;

    q.push(u);
    visited[u] = true;

    while(!q.empty()) {

        string cur = q.front();
        q.pop();

        if(cur == v)
            return true;

        for(string nei : adj[cur]) {
            if(!visited[nei]) {
                visited[nei] = true;
                q.push(nei);
            }
        }
    }

    return false;
}