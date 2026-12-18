#ifndef TREEMAP_H
#define TREEMAP_H

#include <string>

using namespace std;

namespace SplayTree {
class Tree {
    struct Node {
        string key, value;
        Node *left, *right;
        Node(string k, string v);
    };

    Node *root;

    Node *rotateRight(Node *n);
    Node *rotateLeft(Node *n);
    Node *splay(Node *n, string key);
    void clear(Node *n);

    Tree(Tree &other);
    Tree &operator=(Tree &other);

public:
    Tree();
    ~Tree();
    void insert(string key, string value);
    string get(string key);
    void erase(string key);
};
}

class TreeMap {
    SplayTree::Tree tree;

public:
    void insert(string key, string value);
    string get(string key);
    void erase(string key);
};

#endif
