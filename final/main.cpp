#include "AVLFrequencyTracker.h"
#include "FrequencyDataset.h"
#include "SplayFrequencyTracker.h"

#include <catch2/catch_all.hpp>
#include <catch2/internal/catch_stdstreams.hpp>

#include <chrono>
#include <cstddef>
#include <iomanip>
#include <vector>

void addObservations(FrequencyTracker *tracker, std::vector<FrequencyInput> *observations) {
    for (FrequencyInput observation : *observations)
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

double addAndMeasure(FrequencyTracker *tracker, std::vector<FrequencyInput> *observations) {
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    addObservations(tracker, observations);
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

double accessAndMeasure(FrequencyTracker *tracker, std::size_t topCount, std::vector<FrequencyNode> *top) {
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    *top = tracker->getTopFrequencies(topCount);
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

TEST_CASE("mains artifacts are discounted in the shared score", "[score]") {
    FrequencyNode mains60(60.0, 1, 20.0, 0.0);
    FrequencyNode mains120(120.0, 1, 20.0, 0.0);
    FrequencyNode mains180(180.0, 1, 20.0, 0.0);
    FrequencyNode nearby(63.0, 1, 20.0, 0.0);
    FrequencyNode adjusted(130.0, 1, 3.0, -3.0);
    FrequencyNode base23(23.0, 1, 0.0, 0.0);
    FrequencyNode base26(26.0, 1, 0.0, 0.0);
    FrequencyNode base52(52.0, 1, 0.0, 0.0);
    FrequencyNode base54(54.0, 1, 0.0, 0.0);
    FrequencyNode base86(86.0, 1, 0.0, 0.0);
    FrequencyNode base88(88.0, 1, 0.0, 0.0);
    FrequencyNode base130(130.0, 1, 0.0, 0.0);
    FrequencyNode base134(134.0, 1, 0.0, 0.0);
    FrequencyNode outside23(22.9, 1, 0.0, 0.0);
    FrequencyNode outside26(26.1, 1, 0.0, 0.0);

    REQUIRE(mains60.getScore() < nearby.getScore());
    REQUIRE(mains120.getScore() < nearby.getScore());
    REQUIRE(mains180.getScore() < nearby.getScore());
    REQUIRE(adjusted.getScore() == Catch::Approx(6.5).epsilon(0.01));
    REQUIRE(base23.getScore() == 5.0);
    REQUIRE(base26.getScore() == 5.0);
    REQUIRE(base52.getScore() == 5.0);
    REQUIRE(base54.getScore() == 5.0);
    REQUIRE(base86.getScore() == 5.0);
    REQUIRE(base88.getScore() == 5.0);
    REQUIRE(base130.getScore() == 5.0);
    REQUIRE(base134.getScore() == 5.0);
    REQUIRE(outside23.getScore() == 0.0);
    REQUIRE(outside26.getScore() == 0.0);
}

TEST_CASE("AVL and splay single-run scaling", "[trees]") {
    std::size_t topCount = 10;
    std::vector<std::size_t> inputCounts;
    inputCounts.push_back(100);
    inputCounts.push_back(1000);
    inputCounts.push_back(10000);
    inputCounts.push_back(50000);
    inputCounts.push_back(100000);
    double avlBaseInsert = 0.0;
    double splayBaseInsert = 0.0;
    double avlBaseAccess = 0.0;
    double splayBaseAccess = 0.0;

    for (std::size_t inputCount : inputCounts) {
        FrequencyDataset dataset(inputCount);
        std::vector<FrequencyInput> observations = dataset.getInputs();
        AVLFrequencyTracker avlTracker;
        SplayFrequencyTracker splayTracker;
        double avlInsertMilliseconds = addAndMeasure(&avlTracker, &observations);
        double splayInsertMilliseconds = addAndMeasure(&splayTracker, &observations);
        std::vector<FrequencyNode> avlTop;
        std::vector<FrequencyNode> splayTop;
        double avlAccessMilliseconds = accessAndMeasure(&avlTracker, topCount, &avlTop);
        double splayAccessMilliseconds = accessAndMeasure(&splayTracker, topCount, &splayTop);

        REQUIRE(dataset.size() == inputCount);
        REQUIRE(avlTracker.size() == splayTracker.size());
        REQUIRE(avlTop.size() == splayTop.size());
        for (std::size_t index = 0; index < avlTop.size(); ++index)
            REQUIRE(avlTop[index].compareTo(&splayTop[index]) == 0);

        if (inputCount == 100) {
            avlBaseInsert = avlInsertMilliseconds;
            splayBaseInsert = splayInsertMilliseconds;
            avlBaseAccess = avlAccessMilliseconds;
            splayBaseAccess = splayAccessMilliseconds;
        }

        Catch::cout() << "\nInputs: " << inputCount
                      << ", unique frequencies: " << avlTracker.size() << '\n'
                      << std::fixed << std::setprecision(3)
                      << "AVL: insert/update " << avlInsertMilliseconds << " ms ("
                      << avlInsertMilliseconds / avlBaseInsert << "x 100-input), top access "
                      << avlAccessMilliseconds << " ms (" << avlAccessMilliseconds / avlBaseAccess << "x)\n"
                      << "Splay: insert/update " << splayInsertMilliseconds << " ms ("
                      << splayInsertMilliseconds / splayBaseInsert << "x 100-input), top access "
                      << splayAccessMilliseconds << " ms (" << splayAccessMilliseconds / splayBaseAccess << "x)\n";
        printTopFrequencies("AVL", avlTop);
        printTopFrequencies("Splay", splayTop);
    }
}

void checkLargeDataset(std::size_t inputCount) {
    std::size_t topCount = 10;
    FrequencyDataset dataset(inputCount);
    std::vector<FrequencyInput> observations = dataset.getInputs();
    AVLFrequencyTracker avlTracker;
    SplayFrequencyTracker splayTracker;

    addObservations(&avlTracker, &observations);
    addObservations(&splayTracker, &observations);

    std::vector<FrequencyNode> avlTop = avlTracker.getTopFrequencies(topCount);
    std::vector<FrequencyNode> splayTop = splayTracker.getTopFrequencies(topCount);
    REQUIRE(dataset.size() == inputCount);
    REQUIRE(avlTracker.size() == splayTracker.size());
    REQUIRE(avlTop.size() == splayTop.size());
    for (std::size_t index = 0; index < avlTop.size(); ++index)
        REQUIRE(avlTop[index].compareTo(&splayTop[index]) == 0);

    Catch::cout() << "Completed " << inputCount << " inputs; unique frequencies: "
                  << avlTracker.size() << '\n';
    printTopFrequencies("AVL", avlTop);
    printTopFrequencies("Splay", splayTop);
}

TEST_CASE("AVL and splay handle one million inputs", "[large][million]") {
    checkLargeDataset(1000000);
}

TEST_CASE("AVL and splay handle ten million inputs", "[.ten-million]") {
    checkLargeDataset(10000000);
}
