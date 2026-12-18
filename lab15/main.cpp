#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <vector>

#include <catch2/catch_test_macros.hpp>

using namespace std;

// Returns the shortest distance between two nodes, or -1 when no path exists.
// A matrix entry of 0 means there is no edge; positive entries are edge weights.
int dijkstraShortestPath(const vector<vector<int>>& adjacencyMatrix,
                         int start,
                         int destination) {
    int nodeCount = adjacencyMatrix.size();
    bool invalidArguments =
        adjacencyMatrix.size() > numeric_limits<int>::max() ||
        start < 0 ||
        destination < 0 ||
        start >= nodeCount ||
        destination >= nodeCount ||
        [&adjacencyMatrix]() {
            for (const vector<int>& row : adjacencyMatrix) {
                if (row.size() != adjacencyMatrix.size())
                    return true;
                for (int weight : row)
                    if (weight < 0)
                        return true;
            }
            return false;
        }();

    if (invalidArguments)
        return -1;

    int infinity = numeric_limits<int>::max();
    vector<int> distances(nodeCount, infinity);
    vector<bool> visited(nodeCount, false);
    vector<bool> reachable(nodeCount, false);
    distances[start] = 0;
    reachable[start] = true;

    for (int iteration = 0; iteration < nodeCount; ++iteration) {
        int current = -1;
        for (int node = 0; node < nodeCount; ++node)
            if (!visited[node] && reachable[node] && (current == -1 || distances[node] < distances[current]))
                current = node;

        if (current == -1)
            break;
        if (current == destination)
            return distances[current];

        visited[current] = true;
        for (int neighbor = 0; neighbor < nodeCount; ++neighbor) {
            int weight = adjacencyMatrix[current][neighbor];
            if (weight > 0 && !visited[neighbor] && distances[current] <= infinity - weight) {
                int candidate = distances[current] + weight;
                if (!reachable[neighbor] || candidate < distances[neighbor]) {
                    distances[neighbor] = candidate;
                    reachable[neighbor] = true;
                }
            }
        }
    }

    return -1;
}

int referenceShortestDistance(const vector<vector<int>>& graph, int start, int destination) {
    int nodeCount = graph.size();
    int infinity = numeric_limits<int>::max();
    vector<vector<int>> distances(nodeCount, vector<int>(nodeCount, infinity));

    for (int node = 0; node < nodeCount; ++node) {
        distances[node][node] = 0;
        for (int neighbor = 0; neighbor < nodeCount; ++neighbor)
            if (graph[node][neighbor] > 0)
                distances[node][neighbor] = graph[node][neighbor];
    }

    for (int through = 0; through < nodeCount; ++through)
        for (int from = 0; from < nodeCount; ++from)
            for (int to = 0; to < nodeCount; ++to)
                if (distances[from][through] != infinity &&
                    distances[through][to] != infinity &&
                    distances[from][through] <= infinity - distances[through][to])
                    distances[from][to] = min(
                        distances[from][to],
                        distances[from][through] + distances[through][to]
                    );

    return distances[start][destination] == infinity ? -1 : distances[start][destination];
}

TEST_CASE("Dijkstra finds shortest distances", "[dijkstra]") {
    SECTION("chooses a cheaper multi-edge path over a direct edge") {
        vector<vector<int>> graph = {
            {0, 4, 1, 10},
            {0, 0, 0, 2},
            {0, 1, 0, 5},
            {0, 0, 0, 0}
        };
        REQUIRE(dijkstraShortestPath(graph, 0, 3) == 4);
    }

    SECTION("handles direction, cycles, and competing paths") {
        vector<vector<int>> graph = {
            {0, 2, 8, 0},
            {0, 0, 1, 7},
            {0, 3, 0, 2},
            {0, 0, 0, 0}
        };
        REQUIRE(dijkstraShortestPath(graph, 0, 3) == 5);
        REQUIRE(dijkstraShortestPath(graph, 3, 0) == -1);
    }

    SECTION("returns zero when source and destination are identical") {
        REQUIRE(dijkstraShortestPath({{0}}, 0, 0) == 0);
    }

    SECTION("handles isolated and disconnected nodes") {
        vector<vector<int>> graph = {
            {0, 3, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        };
        REQUIRE(dijkstraShortestPath(graph, 0, 2) == -1);
        REQUIRE(dijkstraShortestPath(graph, 3, 3) == 0);
    }

    SECTION("treats zero entries as missing edges") {
        vector<vector<int>> graph = {{0, 0, 4}, {0, 0, 1}, {0, 0, 0}};
        REQUIRE(dijkstraShortestPath(graph, 0, 1) == -1);
        REQUIRE(dijkstraShortestPath(graph, 0, 2) == 4);
    }

    SECTION("handles maximum int distance and prevents overflowing paths") {
        int largest = numeric_limits<int>::max();
        REQUIRE(dijkstraShortestPath({{0, largest}, {0, 0}}, 0, 1) == largest);
        REQUIRE(dijkstraShortestPath({{0, largest, 0}, {0, 0, 1}, {0, 0, 0}}, 0, 2) == -1);
    }
}

TEST_CASE("Dijkstra rejects invalid inputs with -1", "[dijkstra][invalid]") {
    SECTION("rejects negative and out-of-range node indexes") {
        vector<vector<int>> graph = {{0, 1}, {0, 0}};
        REQUIRE(dijkstraShortestPath(graph, -1, 1) == -1);
        REQUIRE(dijkstraShortestPath(graph, 0, -1) == -1);
        REQUIRE(dijkstraShortestPath(graph, 2, 1) == -1);
        REQUIRE(dijkstraShortestPath(graph, 0, 2) == -1);
    }

    SECTION("rejects nonsquare matrices") {
        REQUIRE(dijkstraShortestPath({{0, 1}, {0}}, 0, 1) == -1);
        REQUIRE(dijkstraShortestPath({{0}}, 0, 0) == 0);
        REQUIRE(dijkstraShortestPath({}, 0, 0) == -1);
    }

    SECTION("rejects negative edge weights") {
        REQUIRE(dijkstraShortestPath({{0, -1}, {0, 0}}, 0, 1) == -1);
        REQUIRE(dijkstraShortestPath({{0, 1}, {-2, 0}}, 0, 1) == -1);
    }
}

TEST_CASE("Dijkstra matches Floyd-Warshall on generated graphs", "[dijkstra][generated]") {
    mt19937 generator(216);
    uniform_int_distribution<int> weightDistribution(0, 20);

    for (int graphNumber = 0; graphNumber < 50; ++graphNumber) {
        int nodeCount = 1 + graphNumber % 9;
        vector<vector<int>> graph(nodeCount, vector<int>(nodeCount, 0));
        for (int from = 0; from < nodeCount; ++from)
            for (int to = 0; to < nodeCount; ++to)
                if (from != to)
                    graph[from][to] = weightDistribution(generator);

        for (int start = 0; start < nodeCount; ++start) {
            for (int destination = 0; destination < nodeCount; ++destination) {
                INFO("graph " << graphNumber << ", start " << start << ", destination " << destination);
                REQUIRE(
                    dijkstraShortestPath(graph, start, destination) ==
                    referenceShortestDistance(graph, start, destination)
                );
            }
        }
    }
}

void benchmarkGraph(const string& label, const vector<vector<int>>& graph, int expectedDistance) {
    int iterations = 100;
    int totalDistance = 0;
    chrono::steady_clock::time_point startTime = chrono::steady_clock::now();
    for (int iteration = 0; iteration < iterations; ++iteration)
        totalDistance += dijkstraShortestPath(graph, 0, graph.size() - 1);
    chrono::steady_clock::time_point endTime = chrono::steady_clock::now();

    REQUIRE(totalDistance == expectedDistance * iterations);
    double microsecondsPerRun =
        chrono::duration<double, micro>(endTime - startTime).count() / iterations;
    cout << label << ": " << fixed << setprecision(2) << microsecondsPerRun << " us/run\n";
}

TEST_CASE("Dijkstra performance", "[benchmark]") {
    for (int nodeCount : {100, 200, 400}) {
        vector<vector<int>> sparseGraph(nodeCount, vector<int>(nodeCount, 0));
        for (int node = 0; node < nodeCount - 1; ++node)
            sparseGraph[node][node + 1] = 1;

        vector<vector<int>> denseGraph(nodeCount, vector<int>(nodeCount, 1));
        for (int node = 0; node < nodeCount; ++node)
            denseGraph[node][node] = 0;

        benchmarkGraph("sparse matrix, " + to_string(nodeCount) + " nodes",
                       sparseGraph,
                       nodeCount - 1);
        benchmarkGraph("dense matrix, " + to_string(nodeCount) + " nodes",
                       denseGraph,
                       1);
    }
}
