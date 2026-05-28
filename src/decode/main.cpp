#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

const char *kDefaultTreeFile = "data/output/HuffmanTree.data";
const char *kDefaultCodeFile = "data/output/HCode.data";
const char *kDefaultEncodedFile = "data/output/Code.txt";
const char *kDefaultDecodedOutput = "data/output/Textfile.txt";

struct Node {
    int symbol = -1;
    unsigned long long weight = 0;
    int parent = 0;
    int left = 0;
    int right = 0;
};

void printUsage(const char *program) {
    std::cerr << "Usage: " << program << " [tree_file] [code_file] [encoded_file] [decoded_output]\n";
}

std::vector<Node> readTree(const std::string &path) {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("Unable to open Huffman tree file: " + path);
    }

    std::vector<Node> nodes(1);
    Node node;
    while (input >> node.symbol >> node.weight >> node.parent >> node.left >> node.right) {
        if (node.symbol < -1 || node.symbol > 255) {
            throw std::runtime_error("Invalid symbol value in Huffman tree: " + std::to_string(node.symbol));
        }
        nodes.push_back(node);
    }

    if (nodes.size() <= 1) {
        throw std::runtime_error("Huffman tree file contains no nodes: " + path);
    }
    return nodes;
}

std::map<int, std::string> readCodes(const std::string &path) {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("Unable to open Huffman code file: " + path);
    }

    std::map<int, std::string> codes;
    int symbol = 0;
    std::string code;
    while (input >> symbol >> code) {
        codes[symbol] = code;
    }

    if (codes.empty()) {
        throw std::runtime_error("Huffman code file contains no codes: " + path);
    }
    return codes;
}

int findRoot(const std::vector<Node> &nodes) {
    int root = 0;
    for (std::size_t i = 1; i < nodes.size(); ++i) {
        if (nodes[i].parent == 0) {
            if (root != 0) {
                throw std::runtime_error("Huffman tree contains multiple roots");
            }
            root = static_cast<int>(i);
        }
    }

    if (root == 0) {
        throw std::runtime_error("Huffman tree has no root");
    }
    return root;
}

bool isLeaf(const Node &node) {
    return node.left == 0 && node.right == 0;
}

void decodeFile(const std::string &encodedPath, const std::string &decodedPath,
                const std::vector<Node> &nodes, int root) {
    std::ifstream input(encodedPath);
    if (!input) {
        throw std::runtime_error("Unable to open encoded file: " + encodedPath);
    }

    std::ofstream output(decodedPath, std::ios::binary);
    if (!output) {
        throw std::runtime_error("Unable to open decoded output file: " + decodedPath);
    }

    if (isLeaf(nodes[root])) {
        char bit = 0;
        while (input.get(bit)) {
            if (bit == '0' || bit == '1') {
                output.put(static_cast<char>(nodes[root].symbol));
            }
        }
        return;
    }

    int current = root;
    char bit = 0;
    while (input.get(bit)) {
        if (bit != '0' && bit != '1') {
            continue;
        }

        current = bit == '0' ? nodes[current].left : nodes[current].right;
        if (current <= 0 || current >= static_cast<int>(nodes.size())) {
            throw std::runtime_error("Encoded data does not match the Huffman tree");
        }

        if (isLeaf(nodes[current])) {
            output.put(static_cast<char>(nodes[current].symbol));
            current = root;
        }
    }

    if (current != root) {
        throw std::runtime_error("Encoded data ended in the middle of a Huffman code");
    }
}

}  // namespace

int main(int argc, char *argv[]) {
    if (argc > 5) {
        printUsage(argv[0]);
        return 1;
    }

    const std::string treePath = argc >= 2 ? argv[1] : kDefaultTreeFile;
    const std::string codePath = argc >= 3 ? argv[2] : kDefaultCodeFile;
    const std::string encodedPath = argc >= 4 ? argv[3] : kDefaultEncodedFile;
    const std::string decodedPath = argc >= 5 ? argv[4] : kDefaultDecodedOutput;

    try {
        const std::vector<Node> nodes = readTree(treePath);
        readCodes(codePath);
        const int root = findRoot(nodes);
        decodeFile(encodedPath, decodedPath, nodes, root);
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    return 0;
}
