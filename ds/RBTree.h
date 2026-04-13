#ifndef RBTREE_H
#define RBTREE_H

#include <string>
using namespace std;

enum Color { RED, BLACK };

struct RBNode {
    string key;
    Color color;
    RBNode *left, *right, *parent;

    RBNode(string k);
};

class RBTree {
private:
    RBNode* root;

    void leftRotate(RBNode* x);
    void rightRotate(RBNode* y);
    void fixInsert(RBNode* k);
    void inorder(RBNode* node);

public:
    RBTree();

    void insert(string key);
    void display();
};

#endif