#include "FrequencyDataset.h"

FrequencyDataset::FrequencyDataset(std::size_t inputCount)
{
    inputs.reserve(inputCount);

    for (std::size_t index = 0; index < inputCount; ++index) {
        if (index % 97 == 0) {
            double frequencyHz = 60.0 * (1 + (index / 97) % 3);
            inputs.push_back({frequencyHz, 30.0, 6.0});
        } else if (index % 97 == 1) {
            inputs.push_back({130.0, 12.0, 0.0});
        } else {
            double frequencyHz = 20.0 + ((index * 7919) % inputCount) * (180.0 / inputCount);
            double shiftHz = (static_cast<int>((index * 37) % 201) - 100) / 20.0;
            double adjustmentDb = (static_cast<int>((index * 13) % 70) - 35) / 10.0;
            inputs.push_back({frequencyHz, shiftHz, adjustmentDb});
        }
    }
}

std::vector<FrequencyInput> FrequencyDataset::getInputs() {
    return inputs;
}

std::size_t FrequencyDataset::size() {
    return inputs.size();
}
