#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

const char *kDefaultFrequencyFile = "data/output/DataFile.data";
const char *kDefaultPlainTextFile = "data/input/ToBeTran.data";
const char *kDefaultTreeOutput = "data/output/HuffmanTree.data";
const char *kDefaultCodeOutput = "data/output/HCode.data";
const char *kDefaultEncodedOutput = "data/output/Code.txt";

struct Frequency {
    int symbol = 0;
    unsigned long long weight = 0;
};

struct Node {
    int symbol = -1;
    unsigned long long weight = 0;
    int parent = 0;
    int left = 0;
    int right = 0;
};

void printUsage(const char *program) {
    std::cerr << "Usage: " << program
              << " [frequency_file] [plain_text_file] [tree_output] [code_output] [encoded_output]\n";
}

std::vector<Frequency> readFrequencies(const std::string &path) {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("Unable to open frequency file: " + path);
    }

    std::vector<Frequency> frequencies;
    int symbol = 0;
    unsigned long long weight = 0;
    while (input >> symbol >> weight) {
        if (symbol < 0 || symbol > 255) {
            throw std::runtime_error("Invalid symbol value in frequency file: " + std::to_string(symbol));
        }
        if (weight == 0) {
            throw std::runtime_error("Frequency weight must be positive for symbol: " + std::to_string(symbol));
        }
        frequencies.push_back({symbol, weight});
    }

    if (frequencies.empty()) {
        throw std::runtime_error("Frequency file contains no symbols: " + path);
    }

    std::sort(frequencies.begin(), frequencies.end(), [](const Frequency &a, const Frequency &b) {
        return a.symbol < b.symbol;
    });
    return frequencies;
}

void selectTwoMin(const std::vector<Node> &nodes, int last, int &first, int &second) {
    first = 0;
    second = 0;
    for (int i = 1; i <= last; ++i) {
        if (nodes[i].parent != 0) {
            continue;
        }
        if (first == 0 || nodes[i].weight < nodes[first].weight ||
            (nodes[i].weight == nodes[first].weight && i < first)) {
            second = first;
            first = i;
        } else if (second == 0 || nodes[i].weight < nodes[second].weight ||
                   (nodes[i].weight == nodes[second].weight && i < second)) {
            second = i;
        }
    }

    if (first == 0 || second == 0) {
        throw std::runtime_error("Unable to select two Huffman nodes");
    }
}

std::vector<Node> buildTree(const std::vector<Frequency> &frequencies) {
    const int leafCount = static_cast<int>(frequencies.size());
    const int nodeCount = leafCount == 1 ? 1 : 2 * leafCount - 1;
    std::vector<Node> nodes(nodeCount + 1);

    for (int i = 1; i <= leafCount; ++i) {
        nodes[i].symbol = frequencies[i - 1].symbol;
        nodes[i].weight = frequencies[i - 1].weight;
    }

    for (int i = leafCount + 1; i <= nodeCount; ++i) {
        int first = 0;
        int second = 0;
        selectTwoMin(nodes, i - 1, first, second);
        nodes[first].parent = i;
        nodes[second].parent = i;
        nodes[i].left = first;
        nodes[i].right = second;
        nodes[i].weight = nodes[first].weight + nodes[second].weight;
    }

    return nodes;
}

std::map<int, std::string> buildCodes(const std::vector<Node> &nodes, int leafCount) {
    std::map<int, std::string> codes;
    if (leafCount == 1) {
        codes[nodes[1].symbol] = "0";
        return codes;
    }

    for (int i = 1; i <= leafCount; ++i) {
        std::string code;
        for (int child = i, parent = nodes[child].parent; parent != 0;
             child = parent, parent = nodes[parent].parent) {
            code.push_back(nodes[parent].left == child ? '0' : '1');
        }
        std::reverse(code.begin(), code.end());
        codes[nodes[i].symbol] = code;
    }
    return codes;
}

void writeTree(const std::string &path, const std::vector<Node> &nodes) {
    std::ofstream output(path);
    if (!output) {
        throw std::runtime_error("Unable to open Huffman tree output file: " + path);
    }

    for (std::size_t i = 1; i < nodes.size(); ++i) {
        output << nodes[i].symbol << ' ' << nodes[i].weight << ' ' << nodes[i].parent << ' '
               << nodes[i].left << ' ' << nodes[i].right << '\n';
    }
}

void writeCodes(const std::string &path, const std::map<int, std::string> &codes) {
    std::ofstream output(path);
    if (!output) {
        throw std::runtime_error("Unable to open Huffman code output file: " + path);
    }

    for (const auto &entry : codes) {
        output << entry.first << ' ' << entry.second << '\n';
    }
}

void encodeFile(const std::string &plainPath, const std::string &encodedPath,
                const std::map<int, std::string> &codes) {
    std::ifstream input(plainPath, std::ios::binary);
    if (!input) {
        throw std::runtime_error("Unable to open plain text file: " + plainPath);
    }

    std::ofstream output(encodedPath);
    if (!output) {
        throw std::runtime_error("Unable to open encoded output file: " + encodedPath);
    }

    char ch = 0;
    while (input.get(ch)) {
        const int symbol = static_cast<unsigned char>(ch);
        const auto found = codes.find(symbol);
        if (found == codes.end()) {
            throw std::runtime_error("No Huffman code for symbol: " + std::to_string(symbol));
        }
        output << found->second;
    }
}

}  // namespace

int main(int argc, char *argv[]) {
    if (argc > 6) {
        printUsage(argv[0]);
        return 1;
    }

    const std::string frequencyPath = argc >= 2 ? argv[1] : kDefaultFrequencyFile;
    const std::string plainPath = argc >= 3 ? argv[2] : kDefaultPlainTextFile;
    const std::string treePath = argc >= 4 ? argv[3] : kDefaultTreeOutput;
    const std::string codePath = argc >= 5 ? argv[4] : kDefaultCodeOutput;
    const std::string encodedPath = argc >= 6 ? argv[5] : kDefaultEncodedOutput;

    try {
        const std::vector<Frequency> frequencies = readFrequencies(frequencyPath);
        const std::vector<Node> nodes = buildTree(frequencies);
        const std::map<int, std::string> codes = buildCodes(nodes, static_cast<int>(frequencies.size()));
        writeTree(treePath, nodes);
        writeCodes(codePath, codes);
        encodeFile(plainPath, encodedPath, codes);
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    return 0;
}
