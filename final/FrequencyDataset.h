#ifndef FREQUENCYDATASET_H
#define FREQUENCYDATASET_H

#include <cstddef>
#include <vector>

struct FrequencyInput {
    double frequencyHz;
    double shiftHz;
    double adjustmentDb;
};

class FrequencyDataset {
public:
    FrequencyDataset(std::size_t inputCount);

    std::vector<FrequencyInput> getInputs();
    std::size_t size();

private:
    std::vector<FrequencyInput> inputs;
};

#endif
