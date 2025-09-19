#include <iostream>
#include <fstream> //用来读取文件
#include <vector>
#include <cstring>
#include <bitset>
#include <algorithm>
#define MAX_INT 1000

using  namespace std;

// 定义HuffmanNode结构体
typedef struct{
    char data; // 存储字符数据
    int weight; // 存储字符数据的权值
    int parent, lchild, rchild;//存储双亲，孩子结点在哈夫曼表中的序列位置
}HTNode, *HuffmanTree; //动态分配数组存储哈夫曼树，HTNode重点表示结点，HuffmanTree重点表示哈夫曼树本体
typedef char * *HuffmanCode; //动态分配数组存储哈夫曼编码表

struct HCData {//创建一个结构体用于读取HCode.data文件
    char character;
    char *code;
};

struct HTData{//创建一个结构体用于读取HuffmanTree.data文件
    int weight;
    int parent, lchild, rchild;
};

//计算文件中共统计了多少个字符即文件的行数
int CountDataLines(const char *filename) {
    ifstream inputFile(filename); // 打开文件
    if (!inputFile) {
        cerr << "无法打开文件" << endl;
        return -1;
    }
    int lineCount = 0; // 字符统计
    string line;
    while (getline(inputFile, line)) {
        if (!line.empty()) { // 如果行非空，则字符数加一
            lineCount++;
        }
    }
    inputFile.close(); // 关闭文件
    return lineCount;
}

bool ReadingHCode(const char *HCode, HuffmanTree &HT, HuffmanCode &HC, int len){//读取HCode.data文件，建立哈夫曼编码表
    ifstream inputFile(HCode); // 打开文件
    if (!inputFile) {
        cerr << "无法打开文件" << endl;
        return {};
    }
    HT = (HuffmanTree) malloc((2*len)*sizeof(HTNode));//动态分配哈夫曼树和哈夫曼编码所用空间
    HC = (HuffmanCode) malloc((len+1)* sizeof(HCode));//HT和HC为o号单元，头结点，未使用
    char character;
    char *code = (char *) malloc(len*sizeof(char)); ;
    vector<HCData> charData; // 存储字符和编码的二维数组
    int i = 0;
    while (inputFile >> character >> code) {
        charData.push_back({ character, code });
        HT[i+1].data = charData[i].character;
        HC[i+1] = charData[i].code;
        i++;
    }
    HT[1].data = ' ';
    inputFile.close(); // 关闭文件
    return true;
}

bool ReadingHuffmanTree(const char *HTree, HuffmanTree &HT,int len) {//读取HuffmanTree.data文件，建立哈夫曼树
    ifstream inputFile(HTree); // 打开文件
    if (!inputFile) {
        cerr << "无法打开文件" << endl;
        return false;
    }
    int parent, lchild, rchild, weight;
    vector<HTData> charData; // 存储字符和编码的二维数组
    int i = 0;
    while (inputFile >> weight >> parent >> lchild >> rchild) {//读取数据，建立哈夫曼树
        charData.push_back({weight, parent, lchild, rchild});
        HT[i + 1].weight = charData[i].weight;
        HT[i + 1].parent = charData[i].parent;
        HT[i + 1].lchild = charData[i].lchild;
        HT[i + 1].rchild = charData[i].rchild;
        i++;
    }
    inputFile.close(); // 关闭文件
    return true;
}

int Number(const char *CodeFile){
    int number = 0;
    ifstream infile(CodeFile,ios::in); //以输入方式打开文件
    //判断是否打开成功
    if(!infile) {
        cerr<< "无法打开文件" <<endl;
        exit(1);
    }
    char c;
    infile>>noskipws;
    while(!infile.eof()){
        infile>>c;
        while( (c!='\t') && (c!='\n') ){
            number++;
            if (infile >> c) {// 字符读取成功
            }
            else {
                break;// 字符读取失败
            }
        }
    }
    infile.close();
    return number;
}

bool DeCoding(const char *CodeFile, HuffmanTree HT, HuffmanCode HC, int length, int number){
    ifstream inputFile(CodeFile); // 打开文件
    if (!inputFile) {
        cerr << "无法打开文件" << endl;
        return false;
    }
    char c;
    char code[number];//从文件中读取编码存入字符数组中
    //不忽略空白符，也不忽略每行最后那个'\n'
    int len = 0;
    inputFile>>noskipws;
    while(!inputFile.eof()){
        inputFile>>c;
        while( (c!='\t') && (c!='\n') ){
            code[len]=c;
            len++;
            if (inputFile >> c) {// 字符读取成功
            }
            else {
                break;// 字符读取失败
            }
        }
    }
    int index = length,ct = 0,j = 0;
    char ch;
    ch = code[0];
    char* res = (char*)malloc(sizeof(char)*MAX_INT);
    while(true){
        //当字符为0时向左走
        if(ch == '0'){
            index = HT[index].lchild;

        }
            //为1则向右走
        else if(ch == '1'){
            index = HT[index].rchild;
        }
        //直到遍历到叶子节点
        if(HT[index].lchild == 0 || HT[index].rchild == 0){
            //此时的字符值即为这一段密文的密码字符
            res[ct] = HT[index].data;
            ct++;
            //回到根结点
            index = length;
        }
        //记录当前遍历密文的位置
        j++;
        ch = code[j];
        //当走完时直接及解码完成 退出循环
        if(j == (int)strlen(code))
            break;
    }
    ofstream outputFile("D:\\study\\Huffman\\DeCoding\\Textfile.txt"); // 打开需要存储数据的文件
    if (!outputFile) {
        cerr << "无法打开文件" << endl;
    }
    for(int i =0; i<ct; i++){
        outputFile << res[i];// 向文件中写入数据
    }
    outputFile.close(); // 关闭文件输出流
    return true;
}

int main() {
    HuffmanTree HT;
    HuffmanCode HC;
    int len = CountDataLines("D:\\study\\Huffman\\EnCoding\\HCode.data");//统计的字符总数
    int length = CountDataLines("D:\\study\\Huffman\\EnCoding\\HuffmanTree.data");//统计哈夫曼树的长度
    int number = Number("D:\\study\\Huffman\\DeCoding\\CodeFile.data");//统计译码文件中共有多少个字符
    ReadingHCode("D:\\study\\Huffman\\EnCoding\\HCode.data", HT, HC, len);//读取HCode文件。建立哈夫曼编码表，并初步建立哈夫曼树的数据项
    ReadingHuffmanTree("D:\\study\\Huffman\\EnCoding\\HuffmanTree.data", HT, len);//读取HuffmanTree文件，建立完整哈夫曼树
    DeCoding("D:\\study\\Huffman\\DeCoding\\CodeFile.data", HT, HC, length,number);//读取文件，进行解码操作
    return 0;
}
