#include <iostream>
#include <fstream> //用来读取文件
#include <bitset>
#include <algorithm>
#include <cstring>
#include <vector>
const int MAX_CHARACTERS = 26;
using namespace std;

// 定义HuffmanNode结构体
typedef struct{
    char data; // 存储字符数据
    int weight; // 存储字符数据的权值
    int parent, lchild, rchild;
}HTNode, *HuffmanTree; //动态分配数组存储哈夫曼树，HTNode重点表示结点，HuffmanTree重点表示哈夫曼树本体
typedef char * *HuffmanCode; //动态分配数组存储哈夫曼编码表

struct CharData {
    char character;
    int weight;
};

// Select函数用于生成HuffmanTree
void Select(HuffmanTree &HT, int i, int &s1, int &s2) {
    int minWeight = numeric_limits<int>::max(); // 初始化最小权重为正无穷大
    s1 = s2 = 0;
    for (int j = 1; j <= i; ++j) {
        if (HT[j].parent == 0 && HT[j].weight < minWeight) {
            minWeight = HT[j].weight;
            s1 = j;
        }
    }
    minWeight = numeric_limits<int>::max();
    for (int j = 1; j <= i; ++j) {
        if (HT[j].parent == 0 && HT[j].weight < minWeight && j != s1) {
            minWeight = HT[j].weight;
            s2 = j;
        }
    }
}

//求哈夫曼树并输出
void buildHuffmanTree(HuffmanTree &HT, HuffmanCode &HC, const std::vector<char>& characters, const std::vector<int>& weights, int n){
    //w存放n个字符的权值（w>0）,构造哈夫曼树HT，并求出n个字符的哈夫曼编码HC
    if(n<=1) return;
    int m = 2 * n - 1;
    int i;
    int s1, s2;
    HTNode *p;
    const int *w = &weights[0];
    HT = (HuffmanTree)malloc((m+1)*sizeof(HTNode)); // 0号单元未用
    for ( p = HT + 1,  i = 1; i<= n; ++i, ++p, ++w){
        *p = { characters[i-1], *w,0,0,0};
    }
    for ( ; i<=m; ++i, ++p) *p = {0,0,0,0,0};
    for(i=n+1; i<=m; ++i){   //建立哈夫曼树
        //在HT[1...i-1]选择parent为0且weight最小的两个结点，其序号分别为s1和s2。
        Select(HT, i-1, s1, s2);
        HT[s1].parent = i; HT[s2].parent = i;
        HT[i].lchild = s1; HT[i].rchild = s2;
        HT[i].weight = HT[s1].weight + HT[s2].weight;
    }
    //输出哈夫曼树到HuffmanTree.data文件中
    ofstream outputFile("D:\\study\\Huffman\\EnCoding\\HuffmanTree.data"); // 打开需要存储数据的文件
    if (!outputFile) {
        cerr << "无法打开文件" << endl;
    }
    for(i =1; i<=m; i++){
        outputFile << HT[i].weight << " " << HT[i].parent << " " << HT[i].lchild << " " << HT[i].rchild << endl;// 向文件中写入数据
    }
    outputFile.close(); // 关闭文件输出流
}

//计算DataFile.data文件中共统计了多少个字符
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

//求哈夫曼编码并输出
void buildHuffmanCode(HuffmanTree HT, HuffmanCode &HC, int n){
    int i;
    int start = 0,c = 0,f = 0;
    HC = (HuffmanCode) malloc((n+1)* sizeof(char *));    //分配n个字符编码的头指针向量
    char *cd = (char *) malloc(n*sizeof(char));         //分配求编码的工作空间
    cd[n-1] = '\0';       //编码结束符
    for(i=1; i<=n; ++i){  //逐个字符求哈夫曼编码
        start = n-1;        //编码结束符位置
        for(c=i, f=HT[i].parent; f!=0; c=f, f=HT[f].parent)//从叶子到根逆向求编码
            if(HT[f].lchild == c) cd[--start] = '0';
            else cd[--start] = '1';
        HC[i] = (char *) malloc((n-start)* sizeof(char));//为第i个字符编码分配空间
        strcpy(HC[i], &cd[start]);    //从cd复制编码到HC
    }
    free(cd);//释放工作空间
    //输出哈夫曼编码到HCode.data文件中
    ofstream outputFile("D:\\study\\Huffman\\EnCoding\\HCode.data"); // 打开需要存储数据的文件
    if (!outputFile) {
        cerr << "无法打开文件" << endl;
    }
    for(i =1; i<=n; i++){
        outputFile << HT[i].data << " " << HC[i] << endl;// 向文件中写入数据
    }
    outputFile.close(); // 关闭文件输出流
}// HuffmanCoding

bool CompareChars(const CharData& char1, const CharData& char2) {
    return char1.character < char2.character;
}

vector<CharData> ReadCharDataFromFile(const char *filename) {
    ifstream inputFile(filename); // 打开文件
    if (!inputFile) {
        cerr << "无法打开文件" << endl;
        return {};
    }
    vector<CharData> charData; // 存储字符和权值的二维数组
    char character;
    int weight;
    while (inputFile >> character >> weight) {
        charData.push_back({ character, weight });
    }
    inputFile.close(); // 关闭文件
    sort(charData.begin(), charData.end(), CompareChars); // 按字符顺序排列二维数组
    return charData;
}

bool EnCoding(HuffmanTree HT, HuffmanCode HC ,int n, const char *filename){ // 对文件中文本进行编码操作
    string tag;
    ifstream infile(filename,ios::in); //以输入方式打开文件
    //判断是否打开成功
    if(!infile) {
        cerr<<"open error!"<<endl;
        exit(1);
    }
    char c;
    int len;
    char word[100];
    //从文件逐个读取字符存放到c中，最终放到word数组中
    len=0;
    //不忽略空白符，也不忽略每行最后那个'\n'
    infile>>noskipws;
    while(!infile.eof()){
        infile>>c;
        while( (c!='\t') && (c!='\n') ){
            word[len]=c;
            len++;
            if (infile >> c) {// 字符读取成功
            }
            else {
                break;// 字符读取失败
            }
        }
    }
    infile.close();
    HT[1].data = ' ';
    for (int i = 0; i < len; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (word[i] == HT[j].data)
            {
                cout << HC[j];//进行打印操作
                tag.append(HC[j]);//将字符存入tag便于译码操作
            }
        }
    }
    ofstream outputFile("D:\\study\\Huffman\\EnCoding\\Code.txt"); // 打开需要存储数据的文件
    if (!outputFile) {
        cerr << "无法打开文件" << endl;
    }
    for(int i =0; i<=tag.size(); i++){
        outputFile << tag[i];// 向文件中写入数据
    }
    outputFile.close(); // 关闭文件输出流
    return true;
}

int main(){
    HuffmanTree HT;
    HuffmanCode HC;
    int n;
    n = CountDataLines("D:\\study\\Huffman\\count\\Datafile.data"); //字符数总计
    vector<CharData> charData = ReadCharDataFromFile("D:\\study\\Huffman\\count\\Datafile.data"); // 从文件中读取字符和权值并将其存入一个二维数组中
    std::vector<char> character;
    std::vector<int> weight;
    for (const auto& data : charData) {
        character.push_back(data.character);
        weight.push_back(data.weight);
    }
    buildHuffmanTree(HT, HC, character,weight,n);
    buildHuffmanCode(HT, HC, n);
    EnCoding(HT, HC, n, "D:\\study\\Huffman\\EnCoding\\ToBeTran.data");
    return 0;
}