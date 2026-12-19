#ifndef FREQUENCYNODE_H
#define FREQUENCYNODE_H

#include <cstddef>

struct FrequencyEntry {
    double frequencyHz;
    std::size_t occurrences;
    double shiftHz;
    double adjustmentDb;
    double score;
};

class FrequencyTracker;

class FrequencyNode {
public:
    FrequencyNode(double frequencyHz, std::size_t occurrences, double shiftHz, double adjustmentDb);

    FrequencyEntry getEntry();
    double getScore();
    int compareTo(FrequencyNode *other);

private:
    friend class FrequencyTracker;

    FrequencyEntry entry;

    void update(double shiftHz, double adjustmentDb);
    double calculateScore();
};

#endif
