#include "AVLFrequencyTracker.h"
#include "SplayFrequencyTracker.h"

#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/catch_all.hpp>
#include <catch2/internal/catch_stdstreams.hpp>

#include <cstddef>
#include <iomanip>
#include <string>
#include <vector>

struct Observation {
    double frequencyHz;
    double shiftHz;
    double adjustmentDb;
};

std::vector<Observation> generateObservations(std::size_t inputCount) {
    std::vector<Observation> observations;
    observations.reserve(inputCount);

    for (std::size_t index = 0; index < inputCount; ++index) {
        if (index % 97 == 0) {
            double frequencyHz = 60.0 * (1 + (index / 97) % 3);
            observations.push_back({frequencyHz, 30.0, 6.0});
        } else if (index % 97 == 1) {
            observations.push_back({130.0, 12.0, 0.0});
        } else {
            double frequencyHz = 20.0 + ((index * 7919) % 1800) / 10.0;
            double shiftHz = (static_cast<int>((index * 37) % 201) - 100) / 20.0;
            double adjustmentDb = (static_cast<int>((index * 13) % 70) - 35) / 10.0;
            observations.push_back({frequencyHz, shiftHz, adjustmentDb});
        }
    }

    return observations;
}

void addObservations(FrequencyTracker *tracker, std::vector<Observation> *observations) {
    for (Observation observation : *observations)
        tracker->recordFrequency(observation.frequencyHz, observation.shiftHz, observation.adjustmentDb);
}

double accessTopFrequencies(FrequencyTracker *tracker, std::size_t topCount) {
    std::vector<FrequencyNode> top = tracker->getTopFrequencies(topCount);
    double checksum = 0.0;
    for (FrequencyNode node : top)
        checksum += node.getScore();
    return checksum;
}

void printTopFrequencies(std::string name, std::vector<FrequencyNode> nodes) {
    Catch::cout() << name << " top frequencies:\n";
    for (FrequencyNode node : nodes) {
        FrequencyEntry entry = node.getEntry();
        Catch::cout() << std::fixed << std::setprecision(1)
                      << "  " << entry.frequencyHz << " Hz"
                      << ", shift " << entry.shiftHz << " Hz"
                      << ", adjustment " << entry.adjustmentDb << " dB"
                      << ", score " << node.getScore()
                      << ", occurrences " << entry.occurrences << '\n';
    }
}

TEST_CASE("mains artifacts are discounted in the shared score", "[score]") {
    FrequencyNode mains60(60.0, 1, 20.0, 0.0);
    FrequencyNode mains120(120.0, 1, 20.0, 0.0);
    FrequencyNode mains180(180.0, 1, 20.0, 0.0);
    FrequencyNode nearby(63.0, 1, 20.0, 0.0);
    FrequencyNode adjusted(130.0, 1, 3.0, -3.0);

    REQUIRE(mains60.getScore() < nearby.getScore());
    REQUIRE(mains120.getScore() < nearby.getScore());
    REQUIRE(mains180.getScore() < nearby.getScore());
    REQUIRE(adjusted.getScore() == Catch::Approx(1.5).epsilon(0.01));
}

TEST_CASE("AVL and splay frequency tracker benchmark", "[benchmark]") {
    std::vector<std::size_t> inputCounts;
    inputCounts.push_back(100);
    inputCounts.push_back(1000);
    inputCounts.push_back(10000);
    inputCounts.push_back(50000);
    inputCounts.push_back(100000);

    for (std::size_t inputCount : inputCounts) {
        std::size_t topCount = 10;
        std::vector<Observation> observations = generateObservations(inputCount);

        Catch::cout() << "Input count: " << inputCount << '\n';

        BENCHMARK("AVL insert/update " + std::to_string(inputCount)) {
            AVLFrequencyTracker tracker;
            addObservations(&tracker, &observations);
            return tracker.size();
        };

        BENCHMARK("Splay insert/update " + std::to_string(inputCount)) {
            SplayFrequencyTracker tracker;
            addObservations(&tracker, &observations);
            return tracker.size();
        };

        AVLFrequencyTracker avlTracker;
        SplayFrequencyTracker splayTracker;
        addObservations(&avlTracker, &observations);
        addObservations(&splayTracker, &observations);

        BENCHMARK("AVL top-frequency access " + std::to_string(inputCount)) {
            return accessTopFrequencies(&avlTracker, topCount);
        };

        BENCHMARK("Splay top-frequency access " + std::to_string(inputCount)) {
            return accessTopFrequencies(&splayTracker, topCount);
        };

        std::vector<FrequencyNode> avlTop = avlTracker.getTopFrequencies(topCount);
        std::vector<FrequencyNode> splayTop = splayTracker.getTopFrequencies(topCount);
        REQUIRE(avlTracker.size() == splayTracker.size());
        REQUIRE(avlTop.size() == splayTop.size());
        for (std::size_t index = 0; index < avlTop.size(); ++index)
            REQUIRE(avlTop[index].compareTo(&splayTop[index]) == 0);

        printTopFrequencies("AVL", avlTop);
        printTopFrequencies("Splay", splayTop);
    }
}
