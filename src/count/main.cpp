#include <array>
#include <fstream>
#include <iostream>
#include <string>

namespace {

const char *kDefaultInput = "data/input/Words.txt";
const char *kDefaultOutput = "data/output/DataFile.data";

void printUsage(const char *program) {
    std::cerr << "Usage: " << program << " [input_text] [output_frequency_file]\n";
}

}  // namespace

int main(int argc, char *argv[]) {
    if (argc > 3) {
        printUsage(argv[0]);
        return 1;
    }

    const std::string inputPath = argc >= 2 ? argv[1] : kDefaultInput;
    const std::string outputPath = argc >= 3 ? argv[2] : kDefaultOutput;

    std::ifstream input(inputPath, std::ios::binary);
    if (!input) {
        std::cerr << "Unable to open input file: " << inputPath << '\n';
        return 1;
    }

    std::array<unsigned long long, 256> frequencies{};
    char ch = 0;
    while (input.get(ch)) {
        frequencies[static_cast<unsigned char>(ch)]++;
    }

    std::ofstream output(outputPath);
    if (!output) {
        std::cerr << "Unable to open output file: " << outputPath << '\n';
        return 1;
    }

    for (int symbol = 0; symbol < static_cast<int>(frequencies.size()); ++symbol) {
        if (frequencies[symbol] > 0) {
            output << symbol << ' ' << frequencies[symbol] << '\n';
        }
    }

    return 0;
}
