# huffman-coding-cpp

## 中文说明

### 项目简介

`huffman-coding-cpp` 是一个使用 C++ 实现的哈夫曼编码示例项目。项目保留了原始课程设计式的三阶段流程：先统计字符频率，再根据频率构建哈夫曼树并编码文本，最后根据哈夫曼树解码压缩后的 0/1 串。

哈夫曼编码是一种常见的变长前缀编码算法。出现频率高的字符会获得较短编码，出现频率低的字符会获得较长编码，因此适合用于讲解文本压缩、贪心算法、二叉树和文件处理。

### 功能特性

- 统计文本文件中每个字符的频率。
- 根据频率表构建哈夫曼树。
- 生成字符到哈夫曼编码的码表。
- 将普通文本编码为 0/1 字符串。
- 根据哈夫曼树将 0/1 字符串解码回原文。
- 使用相对路径和命令行参数，克隆仓库后不依赖固定本机目录。
- 提供 CMake 构建和 CTest 端到端验证。

### 目录结构

```text
huffman-coding-cpp/
  CMakeLists.txt              # 根目录 CMake 配置，构建三个可执行程序
  README.md                   # 中英文项目说明
  data/
    input/                    # 示例输入文件
      Words.txt               # 用于统计字符频率的样本文本
      ToBeTran.data           # 待编码的样本文本
      CodeFile.data           # 可选的旧版编码样例
    output/                   # 默认输出目录，生成文件不提交到 Git
      .gitkeep
  docs/
    workflow.md               # 更紧凑的运行流程说明
    superpowers/              # 本次仓库整理的设计和计划文档
  scripts/
    run_pipeline_test.py      # 端到端流水线测试
  src/
    count/main.cpp            # 频率统计程序
    encode/main.cpp           # 哈夫曼树构建和编码程序
    decode/main.cpp           # 解码程序
```

### 环境要求

- CMake 3.19 或更高版本。
- 支持 C++14 的 C++ 编译器。
- Python 3，用于运行 `scripts/run_pipeline_test.py` 和 CTest 流水线测试。

Windows 下如果系统没有把 CMake 加入 `PATH`，也可以使用 CLion 自带的 CMake。示例：

```powershell
& 'D:\CLion 2024.1.4\bin\cmake\win\x64\bin\cmake.exe' --version
```

### 构建方法

如果 `cmake` 已经在环境变量中：

```powershell
cmake -S . -B build
cmake --build build
```

如果使用 CLion 自带的 MinGW 工具链，可以显式指定生成器、make 程序和编译器：

```powershell
& 'D:\CLion 2024.1.4\bin\cmake\win\x64\bin\cmake.exe' -S . -B build -G 'MinGW Makefiles' `
  -DCMAKE_MAKE_PROGRAM='D:/CLion 2024.1.4/bin/mingw/bin/mingw32-make.exe' `
  -DCMAKE_CXX_COMPILER='D:/CLion 2024.1.4/bin/mingw/bin/g++.exe'

& 'D:\CLion 2024.1.4\bin\cmake\win\x64\bin\cmake.exe' --build build
```

构建完成后会生成三个可执行文件：

- `huffman_count`
- `huffman_encode`
- `huffman_decode`

在 Windows + MinGW 下会生成对应的 `.exe` 文件。

### 使用流程

完整流程分为三步。

#### 1. 统计字符频率

```powershell
.\build\huffman_count.exe data\input\Words.txt data\output\DataFile.data
```

参数说明：

```text
huffman_count [input_text] [output_frequency_file]
```

如果不传参数，默认读取 `data/input/Words.txt`，并写入 `data/output/DataFile.data`。

频率文件格式为：

```text
ASCII码 频率
```

例如空格会写成 `32 <count>`，字母 `a` 会写成 `97 <count>`。使用 ASCII 数值而不是直接写字符，是为了避免空格、换行、制表符等字符导致解析歧义。

#### 2. 构建哈夫曼树并编码文本

```powershell
.\build\huffman_encode.exe data\output\DataFile.data data\input\ToBeTran.data data\output\HuffmanTree.data data\output\HCode.data data\output\Code.txt
```

参数说明：

```text
huffman_encode [frequency_file] [plain_text_file] [tree_output] [code_output] [encoded_output]
```

如果不传参数，默认使用：

```text
data/output/DataFile.data
data/input/ToBeTran.data
data/output/HuffmanTree.data
data/output/HCode.data
data/output/Code.txt
```

输出文件：

- `HuffmanTree.data`：序列化后的哈夫曼树。
- `HCode.data`：字符 ASCII 码到哈夫曼编码的映射表。
- `Code.txt`：编码后的 0/1 字符串。

注意：`ToBeTran.data` 中出现的字符必须已经存在于频率表中。通常做法是让 `Words.txt` 覆盖待编码文本中可能出现的字符。

#### 3. 解码

```powershell
.\build\huffman_decode.exe data\output\HuffmanTree.data data\output\HCode.data data\output\Code.txt data\output\Textfile.txt
```

参数说明：

```text
huffman_decode [tree_file] [code_file] [encoded_file] [decoded_output]
```

如果不传参数，默认使用：

```text
data/output/HuffmanTree.data
data/output/HCode.data
data/output/Code.txt
data/output/Textfile.txt
```

解码结果会写入 `data/output/Textfile.txt`。

### 一键验证

构建完成后可以运行端到端测试：

```powershell
ctest --test-dir build --output-on-failure
```

如果本机没有把 `ctest` 加入 `PATH`，可以使用 CMake 同目录下的 `ctest.exe`：

```powershell
& 'D:\CLion 2024.1.4\bin\cmake\win\x64\bin\ctest.exe' --test-dir build --output-on-failure
```

测试会自动执行：

1. `huffman_count`
2. `huffman_encode`
3. `huffman_decode`
4. 对比解码结果与原始 `ToBeTran.data`

### 仓库重命名说明

建议 GitHub 仓库名使用 `huffman-coding-cpp`。如果你是仓库所有者，可以在 GitHub 页面进入：

```text
Settings -> General -> Repository name
```

将原来的 `Huffman` 改为 `huffman-coding-cpp`。GitHub 会自动为旧地址保留跳转，但本地仓库建议同步更新 remote：

```powershell
git remote set-url origin https://github.com/1317631973/huffman-coding-cpp.git
```

### 常见问题

**1. 为什么频率表和码表里是数字而不是字符？**

数字表示字符的 ASCII 码。这样可以稳定表示空格、换行等不可见字符，避免读取文件时产生歧义。

**2. 为什么 `data/output` 里的生成文件没有提交？**

这些文件可以由程序重新生成，属于构建/运行产物。仓库只保留 `.gitkeep` 让目录存在。

**3. 编码时报 `No Huffman code for symbol` 怎么办？**

说明待编码文本中有字符没有出现在频率表中。请重新生成频率表，或者确保 `Words.txt` 覆盖待编码文本的字符集合。

**4. Windows 下程序启动报缺少 DLL 怎么办？**

本项目在 MinGW 下会为三个可执行文件启用静态运行库链接，正常构建后不需要手动复制 MinGW DLL。如果仍然报错，请清空 `build` 后重新配置和构建。

### 后续改进

- 将三个程序整合为一个更完整的命令行工具。
- 增加单元测试。
- 支持真正的二进制压缩输出，而不是文本形式的 0/1 字符串。
- 支持 UTF-8 多字节字符级别的编码。
- 增加压缩率统计。

## English

### Overview

`huffman-coding-cpp` is a C++ Huffman coding example project. It keeps the original three-stage learning workflow: count character frequencies, build a Huffman tree and encode text, then decode the encoded bit string back to the original text.

Huffman coding is a variable-length prefix coding algorithm. More frequent characters receive shorter codes, while less frequent characters receive longer codes. It is useful for learning text compression, greedy algorithms, binary trees, and file processing.

### Features

- Count character frequencies from a text file.
- Build a Huffman tree from the frequency table.
- Generate a Huffman code table.
- Encode plain text into a `0`/`1` string.
- Decode the encoded string back to text.
- Use relative paths and command-line arguments instead of hard-coded local paths.
- Provide CMake build support and an end-to-end CTest pipeline.

### Project Structure

```text
huffman-coding-cpp/
  CMakeLists.txt
  README.md
  data/
    input/
      Words.txt
      ToBeTran.data
      CodeFile.data
    output/
      .gitkeep
  docs/
    workflow.md
    superpowers/
  scripts/
    run_pipeline_test.py
  src/
    count/main.cpp
    encode/main.cpp
    decode/main.cpp
```

### Requirements

- CMake 3.19 or newer.
- A C++ compiler with C++14 support.
- Python 3 for the pipeline test script and CTest integration.

### Build

If `cmake` is available in `PATH`:

```powershell
cmake -S . -B build
cmake --build build
```

With the CLion MinGW toolchain on Windows:

```powershell
& 'D:\CLion 2024.1.4\bin\cmake\win\x64\bin\cmake.exe' -S . -B build -G 'MinGW Makefiles' `
  -DCMAKE_MAKE_PROGRAM='D:/CLion 2024.1.4/bin/mingw/bin/mingw32-make.exe' `
  -DCMAKE_CXX_COMPILER='D:/CLion 2024.1.4/bin/mingw/bin/g++.exe'

& 'D:\CLion 2024.1.4\bin\cmake\win\x64\bin\cmake.exe' --build build
```

The build creates three executables:

- `huffman_count`
- `huffman_encode`
- `huffman_decode`

On Windows, the executable names end with `.exe`.

### Usage Workflow

#### 1. Count frequencies

```powershell
.\build\huffman_count.exe data\input\Words.txt data\output\DataFile.data
```

Usage:

```text
huffman_count [input_text] [output_frequency_file]
```

Without arguments, the program reads `data/input/Words.txt` and writes `data/output/DataFile.data`.

The frequency file uses this format:

```text
ASCII_CODE FREQUENCY
```

For example, space is written as `32 <count>`, and `a` is written as `97 <count>`.

#### 2. Build the Huffman tree and encode text

```powershell
.\build\huffman_encode.exe data\output\DataFile.data data\input\ToBeTran.data data\output\HuffmanTree.data data\output\HCode.data data\output\Code.txt
```

Usage:

```text
huffman_encode [frequency_file] [plain_text_file] [tree_output] [code_output] [encoded_output]
```

Default paths:

```text
data/output/DataFile.data
data/input/ToBeTran.data
data/output/HuffmanTree.data
data/output/HCode.data
data/output/Code.txt
```

Outputs:

- `HuffmanTree.data`: serialized Huffman tree.
- `HCode.data`: mapping from ASCII code to Huffman code.
- `Code.txt`: encoded `0`/`1` string.

The plain text file must only contain characters that exist in the frequency file.

#### 3. Decode

```powershell
.\build\huffman_decode.exe data\output\HuffmanTree.data data\output\HCode.data data\output\Code.txt data\output\Textfile.txt
```

Usage:

```text
huffman_decode [tree_file] [code_file] [encoded_file] [decoded_output]
```

Default paths:

```text
data/output/HuffmanTree.data
data/output/HCode.data
data/output/Code.txt
data/output/Textfile.txt
```

The decoded text is written to `data/output/Textfile.txt`.

### One-Command Verification

After building the project:

```powershell
ctest --test-dir build --output-on-failure
```

If `ctest` is not in `PATH`, use the `ctest.exe` shipped with CMake:

```powershell
& 'D:\CLion 2024.1.4\bin\cmake\win\x64\bin\ctest.exe' --test-dir build --output-on-failure
```

The test runs the full count -> encode -> decode pipeline and compares decoded text with `data/input/ToBeTran.data`.

### Repository Rename

The recommended GitHub repository name is `huffman-coding-cpp`. Repository owners can rename it from:

```text
Settings -> General -> Repository name
```

After renaming, update the local remote URL:

```powershell
git remote set-url origin https://github.com/1317631973/huffman-coding-cpp.git
```

### FAQ

**Why do data files store numeric character values?**

They are ASCII codes. Numeric serialization avoids ambiguity for whitespace characters such as spaces and newlines.

**Why are generated files under `data/output` ignored?**

They can be regenerated by running the pipeline, so they should not be committed.

**What does `No Huffman code for symbol` mean?**

The plain text contains a character that is missing from the frequency table. Regenerate the frequency table from text that covers the target character set.

### Future Improvements

- Merge the three executables into one command-line application.
- Add unit tests.
- Write real binary compressed output instead of text `0`/`1` output.
- Support UTF-8 character-level processing.
- Report compression statistics.
