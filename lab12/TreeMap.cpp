#include "TreeMap.h"

namespace SplayTree {

Tree::Node::Node(string k, string v) : key(k), value(v), left(NULL), right(NULL) {}

Tree::Tree() : root(NULL) {}

Tree::~Tree() {
    clear(root);
}

Tree::Node *Tree::rotateRight(Node *n) {
    Node *x = n->left;
    n->left = x->right;
    x->right = n;
    return x;
}

Tree::Node *Tree::rotateLeft(Node *n) {
    Node *x = n->right;
    n->right = x->left;
    x->left = n;
    return x;
}

Tree::Node *Tree::splay(Node *n, string key) {
    if (!n || n->key == key)
        return n;
    if (key < n->key) {
        if (!n->left)
            return n;
        if (key < n->left->key) {
            n->left->left = splay(n->left->left, key);
            n = rotateRight(n);
        } else if (key > n->left->key) {
            n->left->right = splay(n->left->right, key);
            if (n->left->right)
                n->left = rotateLeft(n->left);
        }
        return n->left ? rotateRight(n) : n;
    }
    if (!n->right)
        return n;
    if (key > n->right->key) {
        n->right->right = splay(n->right->right, key);
        n = rotateLeft(n);
    } else if (key < n->right->key) {
        n->right->left = splay(n->right->left, key);
        if (n->right->left)
            n->right = rotateRight(n->right);
    }
    return n->right ? rotateLeft(n) : n;
}

void Tree::clear(Node *n) {
    if (n) {
        clear(n->left);
        clear(n->right);
        delete n;
    }
}

void Tree::insert(string key, string value) {
    if (!root) {
        root = new Node(key, value);
        return;
    }
    root = splay(root, key);
    if (root->key == key) {
        root->value = value;
        return;
    }
    Node *n = new Node(key, value);
    if (key < root->key) {
        n->left = root->left;
        n->right = root;
        root->left = NULL;
    } else {
        n->right = root->right;
        n->left = root;
        root->right = NULL;
    }
    root = n;
}

string Tree::get(string key) {
    if (!root)
        return "";
    root = splay(root, key);
    return root->key == key ? root->value : "";
}

void Tree::erase(string key) {
    if (!root)
        return;
    root = splay(root, key);
    if (root->key != key)
        return;
    Node *n = root;
    if (!root->left)
        root = root->right;
    else {
        root = splay(root->left, key);
        root->right = n->right;
    }
    delete n;
}

}

void TreeMap::insert(string key, string value) {
    tree.insert(key, value);
}

string TreeMap::get(string key) {
    return tree.get(key);
}

void TreeMap::erase(string key) {
    tree.erase(key);
}
