#ifndef FREQUENCYTRACKER_H
#define FREQUENCYTRACKER_H

#include "FrequencyNode.h"

#include <cstddef>
#include <memory>
#include <unordered_map>
#include <vector>

class FrequencyTracker {
public:
    virtual ~FrequencyTracker();

    void recordFrequency(double frequencyHz, double shiftHz, double adjustmentDb);
    std::vector<FrequencyNode> getTopFrequencies(std::size_t limit);
    std::size_t size();

protected:
    virtual void insertNode(FrequencyNode *node) = 0;
    virtual void removeNode(FrequencyNode *node) = 0;
    virtual std::vector<FrequencyNode *> getTopNodes(std::size_t limit) = 0;

private:
    std::unordered_map<double, std::unique_ptr<FrequencyNode>> nodesByFrequency;
};

#endif
