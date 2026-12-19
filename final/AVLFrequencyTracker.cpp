#include "AVLFrequencyTracker.h"

AVLFrequencyTracker::AVLFrequencyTracker()
{
    root = 0;
}

int AVLFrequencyTracker::getHeight(TreeNode *current) {
    if (current == 0)
        return 0;
    return current->height;
}

AVLFrequencyTracker::TreeNode *AVLFrequencyTracker::rotateLeft(TreeNode *current) {
    TreeNode *newRoot = current->right;
    TreeNode *middle = newRoot->left;
    newRoot->left = current;
    current->right = middle;
    current->height = 1 + (getHeight(current->left) > getHeight(current->right) ? getHeight(current->left) : getHeight(current->right));
    newRoot->height = 1 + (getHeight(newRoot->left) > getHeight(newRoot->right) ? getHeight(newRoot->left) : getHeight(newRoot->right));
    return newRoot;
}

AVLFrequencyTracker::TreeNode *AVLFrequencyTracker::rotateRight(TreeNode *current) {
    TreeNode *newRoot = current->left;
    TreeNode *middle = newRoot->right;
    newRoot->right = current;
    current->left = middle;
    current->height = 1 + (getHeight(current->left) > getHeight(current->right) ? getHeight(current->left) : getHeight(current->right));
    newRoot->height = 1 + (getHeight(newRoot->left) > getHeight(newRoot->right) ? getHeight(newRoot->left) : getHeight(newRoot->right));
    return newRoot;
}

AVLFrequencyTracker::TreeNode *AVLFrequencyTracker::balance(TreeNode *current) {
    if (current == 0)
        return current;

    int leftHeight = getHeight(current->left);
    int rightHeight = getHeight(current->right);
    current->height = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
    int balanceFactor = leftHeight - rightHeight;

    if (balanceFactor > 1) {
        if (getHeight(current->left->left) < getHeight(current->left->right))
            current->left = rotateLeft(current->left);
        return rotateRight(current);
    }

    if (balanceFactor < -1) {
        if (getHeight(current->right->right) < getHeight(current->right->left))
            current->right = rotateRight(current->right);
        return rotateLeft(current);
    }

    return current;
}

AVLFrequencyTracker::TreeNode *AVLFrequencyTracker::insert(TreeNode *current, FrequencyNode *node) {
    if (current == 0) {
        auto found = treeNodes.find(node);
        if (found == treeNodes.end()) {
            std::unique_ptr<TreeNode> created(new TreeNode);
            found = treeNodes.emplace(node, std::move(created)).first;
        }
        TreeNode *created = found->second.get();
        created->frequencyNode = node;
        created->left = 0;
        created->right = 0;
        created->height = 1;
        return created;
    }

    if (node->compareTo(current->frequencyNode) < 0)
        current->left = insert(current->left, node);
    else if (node->compareTo(current->frequencyNode) > 0)
        current->right = insert(current->right, node);

    return balance(current);
}

AVLFrequencyTracker::TreeNode *AVLFrequencyTracker::findMinimum(TreeNode *current) {
    while (current->left != 0)
        current = current->left;
    return current;
}

AVLFrequencyTracker::TreeNode *AVLFrequencyTracker::remove(TreeNode *current, FrequencyNode *node) {
    if (current == 0)
        return current;

    int comparison = node->compareTo(current->frequencyNode);
    if (comparison < 0)
        current->left = remove(current->left, node);
    else if (comparison > 0)
        current->right = remove(current->right, node);
    else {
        if (current->left == 0 || current->right == 0) {
            TreeNode *child = current->left != 0 ? current->left : current->right;
            current->left = 0;
            current->right = 0;
            return child;
        }

        TreeNode *successor = findMinimum(current->right);
        current->right = remove(current->right, successor->frequencyNode);
        successor->left = current->left;
        successor->right = current->right;
        current->left = 0;
        current->right = 0;
        return balance(successor);
    }

    return balance(current);
}

void AVLFrequencyTracker::insertNode(FrequencyNode *node) {
    root = insert(root, node);
}

void AVLFrequencyTracker::removeNode(FrequencyNode *node) {
    root = remove(root, node);
}

void AVLFrequencyTracker::collectTop(TreeNode *current, std::size_t limit, std::vector<FrequencyNode *> &nodes) {
    if (current == 0 || nodes.size() >= limit)
        return;
    collectTop(current->left, limit, nodes);
    if (nodes.size() < limit)
        nodes.push_back(current->frequencyNode);
    collectTop(current->right, limit, nodes);
}

std::vector<FrequencyNode *> AVLFrequencyTracker::getTopNodes(std::size_t limit) {
    std::vector<FrequencyNode *> nodes;
    collectTop(root, limit, nodes);
    return nodes;
}
