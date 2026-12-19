#include "SplayFrequencyTracker.h"

#include <stack>
#include <vector>

SplayFrequencyTracker::SplayFrequencyTracker()
{
    root = 0;
}

void SplayFrequencyTracker::rotateLeft(TreeNode *current) {
    TreeNode *newRoot = current->right;
    current->right = newRoot->left;
    if (newRoot->left != 0)
        newRoot->left->parent = current;
    newRoot->parent = current->parent;
    if (current->parent == 0)
        root = newRoot;
    else if (current == current->parent->left)
        current->parent->left = newRoot;
    else
        current->parent->right = newRoot;
    newRoot->left = current;
    current->parent = newRoot;
}

void SplayFrequencyTracker::rotateRight(TreeNode *current) {
    TreeNode *newRoot = current->left;
    current->left = newRoot->right;
    if (newRoot->right != 0)
        newRoot->right->parent = current;
    newRoot->parent = current->parent;
    if (current->parent == 0)
        root = newRoot;
    else if (current == current->parent->right)
        current->parent->right = newRoot;
    else
        current->parent->left = newRoot;
    newRoot->right = current;
    current->parent = newRoot;
}

void SplayFrequencyTracker::splay(TreeNode *current) {
    while (current->parent != 0) {
        TreeNode *parent = current->parent;
        TreeNode *grandparent = parent->parent;
        if (grandparent == 0) {
            if (current == parent->left)
                rotateRight(parent);
            else
                rotateLeft(parent);
        } else if (current == parent->left && parent == grandparent->left) {
            rotateRight(grandparent);
            rotateRight(parent);
        } else if (current == parent->right && parent == grandparent->right) {
            rotateLeft(grandparent);
            rotateLeft(parent);
        } else if (current == parent->right && parent == grandparent->left) {
            rotateLeft(parent);
            rotateRight(grandparent);
        } else {
            rotateRight(parent);
            rotateLeft(grandparent);
        }
    }
}

SplayFrequencyTracker::TreeNode *SplayFrequencyTracker::findNode(FrequencyNode *node) {
    TreeNode *current = root;
    while (current != 0) {
        int comparison = node->compareTo(current->frequencyNode);
        if (comparison == 0)
            return current;
        if (comparison < 0)
            current = current->left;
        else
            current = current->right;
    }
    return 0;
}

void SplayFrequencyTracker::insertNode(FrequencyNode *node) {
    TreeNode *parent = 0;
    TreeNode *current = root;
    while (current != 0) {
        parent = current;
        if (node->compareTo(current->frequencyNode) < 0)
            current = current->left;
        else
            current = current->right;
    }

    auto found = treeNodes.find(node);
    if (found == treeNodes.end()) {
        std::unique_ptr<TreeNode> created(new TreeNode);
        found = treeNodes.emplace(node, std::move(created)).first;
    }
    TreeNode *created = found->second.get();
    created->frequencyNode = node;
    created->left = 0;
    created->right = 0;
    created->parent = parent;

    if (parent == 0)
        root = created;
    else if (node->compareTo(parent->frequencyNode) < 0)
        parent->left = created;
    else
        parent->right = created;

    splay(created);
}

void SplayFrequencyTracker::removeNode(FrequencyNode *node) {
    TreeNode *removed = findNode(node);
    splay(removed);

    TreeNode *leftTree = root->left;
    TreeNode *rightTree = root->right;
    if (leftTree != 0)
        leftTree->parent = 0;
    if (rightTree != 0)
        rightTree->parent = 0;
    root->left = 0;
    root->right = 0;
    root->parent = 0;
    root = 0;

    if (leftTree == 0)
        root = rightTree;
    else {
        root = leftTree;
        TreeNode *maximum = leftTree;
        while (maximum->right != 0)
            maximum = maximum->right;
        splay(maximum);
        root->right = rightTree;
        if (rightTree != 0)
            rightTree->parent = root;
    }
}

void SplayFrequencyTracker::collectTop(TreeNode *current, std::size_t limit, std::vector<FrequencyNode *> &nodes) {
    std::stack<TreeNode *> pending;
    while ((current != 0 || !pending.empty()) && nodes.size() < limit) {
        while (current != 0) {
            pending.push(current);
            current = current->left;
        }
        current = pending.top();
        pending.pop();
        nodes.push_back(current->frequencyNode);
        current = current->right;
    }
}

std::vector<FrequencyNode *> SplayFrequencyTracker::getTopNodes(std::size_t limit) {
    std::vector<FrequencyNode *> nodes;
    collectTop(root, limit, nodes);
    return nodes;
}
