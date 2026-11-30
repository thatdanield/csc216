#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

map<char, int> frequencies;
map<char, string> codes;

void makeHuffmanTable(string input) {
    frequencies.clear();
    codes.clear();
    for (int i = 0; i < input.size(); i++)
        frequencies[input[i]]++;
    vector<string> groups;
    vector<int> counts;
    for (map<char, int>::iterator item = frequencies.begin();
         item != frequencies.end(); item++)
    {
        groups.push_back(string(1, item->first));
        counts.push_back(item->second);
        codes[item->first] = "";
    }

    while (groups.size() > 1) {
        int first = 0;
        int second = 1;
        if (counts[second] < counts[first]) {
            int temp = first;
            first = second;
            second = temp;
        }
        for (int i = 2; i < groups.size(); i++) {
            if (counts[i] < counts[first]) {
                second = first;
                first = i;
            } else if (counts[i] < counts[second]) {
                second = i;
            }
        }
        for (int i = 0; i < groups[first].size(); i++) {
            char symbol = groups[first][i];
            codes[symbol] = "0" + codes[symbol];
        }
        for (int i = 0; i < groups[second].size(); i++) {
            char symbol = groups[second][i];
            codes[symbol] = "1" + codes[symbol];
        }
        string merged = groups[first] + groups[second];
        int mergedCount = counts[first] + counts[second];
        if (first > second) {
            int temp = first;
            first = second;
            second = temp;
        }
        groups.erase(groups.begin() + second);
        counts.erase(counts.begin() + second);
        groups.erase(groups.begin() + first);
        counts.erase(counts.begin() + first);
        groups.push_back(merged);
        counts.push_back(mergedCount);
    }
    if (codes.size() == 1) codes.begin()->second = "0";
}

string compressString(string input) {
    makeHuffmanTable(input);
    string compressed;
    for (int i = 0; i < input.size(); i++)
        compressed += codes[input[i]];
    return compressed;
}

string decompressString(string input) {
    map<string, char> symbols;
    for (map<char, string>::iterator item = codes.begin(); item != codes.end(); item++)
        symbols[item->second] = item->first;

    string decompressed;
    string code;
    for (int i = 0; i < input.size(); i++) {
        code += input[i];
        if (symbols.count(code) > 0) {
            decompressed += symbols[code];
            code = "";
        }
    }
    return decompressed;
}

int main() {
    string input;
    cout << "Enter a string: ";
    getline(cin, input);
    string compressed = compressString(input);
    string decompressed = decompressString(compressed);
    ofstream outputFile("huffman_table.txt");
    cout << "\nSymbol\tFrequency\tHuffman code\n";
    outputFile << "Symbol\tFrequency\tHuffman code\n";
    for (map<char, int>::iterator item = frequencies.begin();
         item != frequencies.end(); item++)
    {
        string symbol = item->first == ' ' ? "<space>" : string(1, item->first);
        cout << symbol << '\t' << item->second << '\t'
                  << codes[item->first] << '\n';
        outputFile << symbol << '\t' << item->second << '\t'
                   << codes[item->first] << '\n';
    }
    cout << "\nCompressed string:\n" << compressed
              << "\n\nDecompressed string:\n" << decompressed
              << "\n\nTable written to huffman_table.txt\n";
    return 0;
}
