#include<iostream>
#include<fstream>
#include<queue>
#include<unordered_map>
#include<bitset>
using namespace std;

// 函数用于统计字符频率并输出到DataFile.data文件中
void countChar(const string& wordFile) {
    ifstream inputFile(wordFile);
    unordered_map<char, int> frequencyMap;

    if (inputFile.is_open()) {
        char c;
        while (inputFile.get(c)) {
            if (frequencyMap.find(c) != frequencyMap.end()) {
                frequencyMap[c]++;
            }
            else
            {
                frequencyMap[c] = 1;
            }
        }
        inputFile.close();
        ofstream outputFile("D:\\study\\Huffman\\count\\DataFile.data", ios_base::app);
        char character;
        for (int i = 32; i <= 122; i++) {
            if (i == 32) {
                character = static_cast<char>(i);
                string sp = "#";
                outputFile << sp << "  " << frequencyMap[character] << endl;
            }
            else {
                character = static_cast<char>(i);
                if (frequencyMap.find(character) != frequencyMap.end()) {
                    outputFile << character << "  " << frequencyMap[character] << endl;
                }
            }
        }
        outputFile.close();
    } else {
        cout << "Unable to open file: " << wordFile << endl;
    }
}

int main() {
    string wordFile = "D:\\study\\Huffman\\count\\Words.txt";
    countChar(wordFile);
    cout << "用#来表示空格" << endl;
    return 0;
}