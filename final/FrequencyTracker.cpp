#include "FrequencyTracker.h"

#include <utility>

FrequencyTracker::~FrequencyTracker() {}

void FrequencyTracker::recordFrequency(double frequencyHz, double shiftHz, double adjustmentDb) {
    auto found = nodesByFrequency.find(frequencyHz);
    if (found != nodesByFrequency.end()) {
        FrequencyNode *node = found->second.get();
        removeNode(node);
        node->update(shiftHz, adjustmentDb);
        insertNode(node);
        return;
    }

    std::unique_ptr<FrequencyNode> node(new FrequencyNode(frequencyHz, 1, shiftHz, adjustmentDb));
    FrequencyNode *nodePointer = node.get();
    nodesByFrequency.emplace(frequencyHz, std::move(node));
    insertNode(nodePointer);
}

std::vector<FrequencyNode> FrequencyTracker::getTopFrequencies(std::size_t limit) {
    std::vector<FrequencyNode *> topNodes = getTopNodes(limit);
    std::vector<FrequencyNode> topFrequencies;
    topFrequencies.reserve(topNodes.size());
    for (FrequencyNode *node : topNodes)
        topFrequencies.push_back(*node);
    return topFrequencies;
}

std::size_t FrequencyTracker::size() {
    return nodesByFrequency.size();
}
