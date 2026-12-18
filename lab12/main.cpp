#include "TreeMap.h"

#include <catch2/catch_test_macros.hpp>
#include <map>
#include <string>

TEST_CASE("A new map is empty") {
    TreeMap map;

    CHECK(map.get("missing") == "");
}

TEST_CASE("Inserted values can be retrieved") {
    TreeMap map;

    map.insert("name", "TreeMap");
    map.insert("language", "C++");

    CHECK(map.get("name") == "TreeMap");
    CHECK(map.get("language") == "C++");
}

TEST_CASE("Inserting a key again replaces its value") {
    TreeMap map;

    map.insert("color", "blue");
    map.insert("color", "green");

    CHECK(map.get("color") == "green");
}

TEST_CASE("Getting a missing key does not remove existing entries") {
    TreeMap map;

    map.insert("present", "value");

    CHECK(map.get("missing") == "");
    CHECK(map.get("present") == "value");
}

TEST_CASE("An empty key can be inserted and retrieved") {
    TreeMap map;

    map.insert("", "empty key");

    CHECK(map.get("") == "empty key");
}

TEST_CASE("Keys and values may contain spaces and punctuation") {
    TreeMap map;

    map.insert("first name", "Ada Lovelace");
    map.insert("path/to:value", "a value with spaces!");

    CHECK(map.get("first name") == "Ada Lovelace");
    CHECK(map.get("path/to:value") == "a value with spaces!");
}

TEST_CASE("Erasing an existing key removes it") {
    TreeMap map;

    map.insert("remove", "value");
    map.insert("keep", "other value");
    map.erase("remove");

    CHECK(map.get("remove") == "");
    CHECK(map.get("keep") == "other value");
}

TEST_CASE("Erasing a missing key leaves the map unchanged") {
    TreeMap map;

    map.insert("keep", "value");
    map.erase("missing");

    CHECK(map.get("keep") == "value");
}

TEST_CASE("A deleted key can be inserted again") {
    TreeMap map;

    map.insert("key", "old");
    map.erase("key");
    map.insert("key", "new");

    CHECK(map.get("key") == "new");
}

TEST_CASE("Erasing all entries leaves the map empty") {
    TreeMap map;

    map.insert("a", "1");
    map.insert("b", "2");
    map.insert("c", "3");
    map.erase("b");
    map.erase("a");
    map.erase("c");

    CHECK(map.get("a") == "");
    CHECK(map.get("b") == "");
    CHECK(map.get("c") == "");
}

TEST_CASE("Different map objects keep their values separate") {
    TreeMap first;
    TreeMap second;

    first.insert("key", "first value");
    second.insert("key", "second value");
    second.erase("key");

    CHECK(first.get("key") == "first value");
    CHECK(second.get("key") == "");
}

TEST_CASE("Many inserts, updates, lookups, and erases match std::map") {
    TreeMap actual;
    map<string, string> expected;

    for (int i = 0; i < 200; ++i) {
        string key = to_string((i * 73) % 211);
        string value = "value-" + to_string(i);
        actual.insert(key, value);
        expected[key] = value;
    }

    for (int i = 0; i < 211; ++i) {
        string key = to_string(i);
        auto found = expected.find(key);
        CHECK(actual.get(key) == (found == expected.end() ? "" : found->second));
    }

    for (int i = 0; i < 211; i += 2) {
        string key = to_string(i);
        actual.erase(key);
        expected.erase(key);
    }

    for (int i = 0; i < 211; ++i) {
        string key = to_string(i);
        auto found = expected.find(key);
        CHECK(actual.get(key) == (found == expected.end() ? "" : found->second));
    }
}
