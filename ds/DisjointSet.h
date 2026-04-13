#ifndef DISJOINTSET_H
#define DISJOINTSET_H

#include <vector>
using namespace std;

class DisjointSet {
private:
    vector<int> parent, rank;

public:
    DisjointSet(int n);

    int find(int x);
    void unite(int x, int y);
};

#endif