# Workflow / 运行流程

## 中文

本项目包含三个程序：

1. `huffman_count`：统计字符频率。
2. `huffman_encode`：构建哈夫曼树、生成码表并编码文本。
3. `huffman_decode`：根据哈夫曼树解码。

### 构建

```powershell
cmake -S . -B build
cmake --build build
```

如果 Windows 环境中没有配置 CMake，可以使用 CLion 自带的 CMake 和 MinGW：

```powershell
& 'D:\CLion 2024.1.4\bin\cmake\win\x64\bin\cmake.exe' -S . -B build -G 'MinGW Makefiles' `
  -DCMAKE_MAKE_PROGRAM='D:/CLion 2024.1.4/bin/mingw/bin/mingw32-make.exe' `
  -DCMAKE_CXX_COMPILER='D:/CLion 2024.1.4/bin/mingw/bin/g++.exe'

& 'D:\CLion 2024.1.4\bin\cmake\win\x64\bin\cmake.exe' --build build
```

### 手动运行

```powershell
.\build\huffman_count.exe data\input\Words.txt data\output\DataFile.data

.\build\huffman_encode.exe data\output\DataFile.data data\input\ToBeTran.data data\output\HuffmanTree.data data\output\HCode.data data\output\Code.txt

.\build\huffman_decode.exe data\output\HuffmanTree.data data\output\HCode.data data\output\Code.txt data\output\Textfile.txt
```

### 自动验证

```powershell
ctest --test-dir build --output-on-failure
```

测试会在 `build/pipeline-test/output` 中生成临时输出，并检查解码结果是否等于 `data/input/ToBeTran.data`。

## English

This project contains three programs:

1. `huffman_count`: count character frequencies.
2. `huffman_encode`: build the Huffman tree, write the code table, and encode text.
3. `huffman_decode`: decode text using the serialized Huffman tree.

### Build

```powershell
cmake -S . -B build
cmake --build build
```

With the CLion CMake and MinGW toolchain on Windows:

```powershell
& 'D:\CLion 2024.1.4\bin\cmake\win\x64\bin\cmake.exe' -S . -B build -G 'MinGW Makefiles' `
  -DCMAKE_MAKE_PROGRAM='D:/CLion 2024.1.4/bin/mingw/bin/mingw32-make.exe' `
  -DCMAKE_CXX_COMPILER='D:/CLion 2024.1.4/bin/mingw/bin/g++.exe'

& 'D:\CLion 2024.1.4\bin\cmake\win\x64\bin\cmake.exe' --build build
```

### Manual Run

```powershell
.\build\huffman_count.exe data\input\Words.txt data\output\DataFile.data

.\build\huffman_encode.exe data\output\DataFile.data data\input\ToBeTran.data data\output\HuffmanTree.data data\output\HCode.data data\output\Code.txt

.\build\huffman_decode.exe data\output\HuffmanTree.data data\output\HCode.data data\output\Code.txt data\output\Textfile.txt
```

### Automated Verification

```powershell
ctest --test-dir build --output-on-failure
```

The test writes temporary files under `build/pipeline-test/output` and verifies that decoded text equals `data/input/ToBeTran.data`.
