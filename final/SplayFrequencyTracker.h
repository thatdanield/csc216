#ifndef SPLAYFREQUENCYTRACKER_H
#define SPLAYFREQUENCYTRACKER_H

#include "FrequencyTracker.h"

#include <memory>
#include <unordered_map>

class SplayFrequencyTracker : public FrequencyTracker {
public:
    SplayFrequencyTracker();

protected:
    void insertNode(FrequencyNode *node);
    void removeNode(FrequencyNode *node);
    std::vector<FrequencyNode *> getTopNodes(std::size_t limit);

private:
    struct TreeNode {
        FrequencyNode *frequencyNode;
        TreeNode *left;
        TreeNode *right;
        TreeNode *parent;
    };

    TreeNode *root;
    std::unordered_map<FrequencyNode *, std::unique_ptr<TreeNode>> treeNodes;

    TreeNode *findNode(FrequencyNode *node);
    void rotateLeft(TreeNode *current);
    void rotateRight(TreeNode *current);
    void splay(TreeNode *current);
    void collectTop(TreeNode *current, std::size_t limit, std::vector<FrequencyNode *> &nodes);
};

#endif
