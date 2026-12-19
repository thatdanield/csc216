#ifndef AVLFREQUENCYTRACKER_H
#define AVLFREQUENCYTRACKER_H

#include "FrequencyTracker.h"

#include <memory>
#include <unordered_map>

class AVLFrequencyTracker : public FrequencyTracker {
public:
    AVLFrequencyTracker();

protected:
    void insertNode(FrequencyNode *node);
    void removeNode(FrequencyNode *node);
    std::vector<FrequencyNode *> getTopNodes(std::size_t limit);

private:
    struct TreeNode {
        FrequencyNode *frequencyNode;
        TreeNode *left;
        TreeNode *right;
        int height;
    };

    TreeNode *root;
    std::unordered_map<FrequencyNode *, std::unique_ptr<TreeNode>> treeNodes;

    TreeNode *insert(TreeNode *current, FrequencyNode *node);
    TreeNode *remove(TreeNode *current, FrequencyNode *node);
    TreeNode *balance(TreeNode *current);
    TreeNode *rotateLeft(TreeNode *current);
    TreeNode *rotateRight(TreeNode *current);
    TreeNode *findMinimum(TreeNode *current);
    int getHeight(TreeNode *current);
    void collectTop(TreeNode *current, std::size_t limit, std::vector<FrequencyNode *> &nodes);
};

#endif
