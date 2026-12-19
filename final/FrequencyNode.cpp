#include "FrequencyNode.h"

#include <cmath>

FrequencyNode::FrequencyNode(double frequencyHz, std::size_t occurrences, double shiftHz, double adjustmentDb)
{
    entry.frequencyHz = frequencyHz;
    entry.occurrences = occurrences;
    entry.shiftHz = shiftHz;
    entry.adjustmentDb = adjustmentDb;
    entry.score = calculateScore();
}

FrequencyEntry FrequencyNode::getEntry() {
    return entry;
}

double FrequencyNode::getScore() {
    return entry.score;
}

void FrequencyNode::update(double shiftHz, double adjustmentDb) {
    entry.occurrences++;
    entry.shiftHz = shiftHz;
    entry.adjustmentDb = adjustmentDb;
    entry.score = calculateScore();
}

double FrequencyNode::calculateScore() {
    double nearestMainsDistance = std::abs(entry.frequencyHz - 60.0);
    double distanceTo120Hz = std::abs(entry.frequencyHz - 120.0);
    double distanceTo180Hz = std::abs(entry.frequencyHz - 180.0);
    if (distanceTo120Hz < nearestMainsDistance)
        nearestMainsDistance = distanceTo120Hz;
    if (distanceTo180Hz < nearestMainsDistance)
        nearestMainsDistance = distanceTo180Hz;

    double distanceInWidths = nearestMainsDistance / 1.5;
    double mainsDiscountDb = -12.0 * std::exp(-0.5 * distanceInWidths * distanceInWidths);
    double adjustmentFactor = std::pow(10.0, (entry.adjustmentDb + mainsDiscountDb) / 10.0);
    return std::abs(entry.shiftHz * adjustmentFactor);
}

int FrequencyNode::compareTo(FrequencyNode *other) {
    if (entry.score > other->entry.score)
        return -1;
    if (entry.score < other->entry.score)
        return 1;
    if (entry.frequencyHz < other->entry.frequencyHz)
        return -1;
    if (entry.frequencyHz > other->entry.frequencyHz)
        return 1;
    if (entry.shiftHz < other->entry.shiftHz)
        return -1;
    if (entry.shiftHz > other->entry.shiftHz)
        return 1;
    return 0;
}
