# Huffman Coding Cpp Cleanup Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Reorganize the Huffman repository into a clean, reproducible C++ project named `huffman-coding-cpp` with bilingual documentation.

**Architecture:** Keep the original three-stage workflow as three executables: `huffman_count`, `huffman_encode`, and `huffman_decode`. Use command-line arguments and repository-relative sample data instead of hard-coded absolute paths. Verify the full pipeline with a Python end-to-end script and CTest.

**Tech Stack:** C++14, CMake 3.19+, Python 3 for the verification script, Git.

---

## File Structure

- Create `CMakeLists.txt`: root CMake project, executable targets, and CTest integration.
- Create `.gitignore`: ignore build directories, IDE files, binaries, and generated output.
- Create `README.md`: detailed Chinese and English documentation.
- Create `docs/workflow.md`: extended workflow notes in Chinese and English.
- Create `scripts/run_pipeline_test.py`: end-to-end verification script.
- Create `src/count/main.cpp`: character frequency counter.
- Create `src/encode/main.cpp`: Huffman tree/code builder and text encoder.
- Create `src/decode/main.cpp`: encoded text decoder.
- Create `data/input/Words.txt`: sample text for frequency counting.
- Create `data/input/ToBeTran.data`: sample plaintext for encoding.
- Create `data/input/CodeFile.data`: optional sample encoded data for manual decode experiments.
- Create `data/output/.gitkeep`: keep the generated-output directory in Git.
- Remove old tracked build, IDE, executable, and generated files under `count`, `EnCoding`, and `DeCoding`.

## Task 1: Add Failing End-To-End Test Harness

**Files:**
- Create: `scripts/run_pipeline_test.py`
- Create: `CMakeLists.txt`

- [ ] **Step 1: Add the pipeline test script**

Create `scripts/run_pipeline_test.py` with this behavior:

```python
from __future__ import annotations

import argparse
import os
import shutil
import subprocess
import sys
from pathlib import Path


def exe_name(name: str) -> str:
    return f"{name}.exe" if os.name == "nt" else name


def run(command: list[str], cwd: Path) -> None:
    print("RUN:", " ".join(command))
    subprocess.run(command, cwd=cwd, check=True)


def require_file(path: Path) -> None:
    if not path.exists():
        raise AssertionError(f"Expected file does not exist: {path}")
    if path.stat().st_size == 0:
        raise AssertionError(f"Expected file is empty: {path}")


def main() -> int:
    parser = argparse.ArgumentParser(description="Run the Huffman pipeline test.")
    parser.add_argument("--source-dir", required=True, type=Path)
    parser.add_argument("--build-dir", required=True, type=Path)
    args = parser.parse_args()

    source_dir = args.source_dir.resolve()
    build_dir = args.build_dir.resolve()
    runtime_dir = build_dir / "pipeline-test"
    if runtime_dir.exists():
        shutil.rmtree(runtime_dir)
    runtime_dir.mkdir(parents=True)

    input_dir = source_dir / "data" / "input"
    output_dir = runtime_dir / "output"
    output_dir.mkdir()

    count_bin = build_dir / exe_name("huffman_count")
    encode_bin = build_dir / exe_name("huffman_encode")
    decode_bin = build_dir / exe_name("huffman_decode")

    words = input_dir / "Words.txt"
    plain = input_dir / "ToBeTran.data"
    frequencies = output_dir / "DataFile.data"
    tree = output_dir / "HuffmanTree.data"
    codes = output_dir / "HCode.data"
    encoded = output_dir / "Code.txt"
    decoded = output_dir / "Textfile.txt"

    run([str(count_bin), str(words), str(frequencies)], source_dir)
    run([str(encode_bin), str(frequencies), str(plain), str(tree), str(codes), str(encoded)], source_dir)
    run([str(decode_bin), str(tree), str(codes), str(encoded), str(decoded)], source_dir)

    for path in [frequencies, tree, codes, encoded, decoded]:
        require_file(path)

    expected = plain.read_text(encoding="utf-8")
    actual = decoded.read_text(encoding="utf-8")
    if actual != expected:
        raise AssertionError(f"Decoded text mismatch. Expected {expected!r}, got {actual!r}")

    print("Pipeline test passed.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
```

- [ ] **Step 2: Add root CMake test hook**

Create `CMakeLists.txt` with targets pointing at the future source files and a CTest pipeline test:

```cmake
cmake_minimum_required(VERSION 3.19)
project(huffman_coding_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(huffman_count src/count/main.cpp)
add_executable(huffman_encode src/encode/main.cpp)
add_executable(huffman_decode src/decode/main.cpp)

enable_testing()
find_package(Python3 COMPONENTS Interpreter)
if(Python3_Interpreter_FOUND)
    add_test(
        NAME huffman_pipeline
        COMMAND ${Python3_EXECUTABLE}
            ${CMAKE_SOURCE_DIR}/scripts/run_pipeline_test.py
            --source-dir ${CMAKE_SOURCE_DIR}
            --build-dir ${CMAKE_BINARY_DIR}
    )
endif()
```

- [ ] **Step 3: Verify RED**

Run:

```powershell
cmake -S . -B build
```

Expected: configure fails because `src/count/main.cpp`, `src/encode/main.cpp`, and `src/decode/main.cpp` do not exist yet. This proves the test/build harness is ahead of the implementation.

## Task 2: Reorganize Data And Ignore Generated Files

**Files:**
- Create: `.gitignore`
- Create: `data/input/Words.txt`
- Create: `data/input/ToBeTran.data`
- Create: `data/input/CodeFile.data`
- Create: `data/output/.gitkeep`

- [ ] **Step 1: Add `.gitignore`**

```gitignore
# Build output
build/
cmake-build-*/
CMakeFiles/
CMakeCache.txt
cmake_install.cmake
Makefile
*.cbp

# Compiled binaries
*.exe
*.dll
*.so
*.dylib
*.o
*.obj

# IDE files
.idea/
.vscode/

# Generated Huffman outputs
data/output/*
!data/output/.gitkeep

# Local scratch files
*.log
*.tmp
```

- [ ] **Step 2: Move sample input data**

Create `data/input/Words.txt` with the current contents of `count/Words.txt`.

Create `data/input/ToBeTran.data` with the current contents of `EnCoding/ToBeTran.data`.

Create `data/input/CodeFile.data` with the current contents of `DeCoding/CodeFile.data`.

Create an empty `data/output/.gitkeep`.

- [ ] **Step 3: Verify sample files exist**

Run:

```powershell
Get-ChildItem data\input
```

Expected: `Words.txt`, `ToBeTran.data`, and `CodeFile.data` are listed.

## Task 3: Implement `huffman_count`

**Files:**
- Create: `src/count/main.cpp`

- [ ] **Step 1: Write implementation**

`huffman_count` accepts:

```text
huffman_count [input_text] [output_frequency_file]
```

Default input is `data/input/Words.txt`; default output is `data/output/DataFile.data`.

The program counts every byte/character in the input file and writes one line per character as `<ascii_code> <count>`. Numeric serialization is used so spaces, newlines, and tabs can be parsed without ambiguity.

- [ ] **Step 2: Verify GREEN for count target**

Run:

```powershell
cmake -S . -B build
cmake --build build --target huffman_count
.\build\huffman_count.exe data\input\Words.txt build\DataFile.data
```

Expected: `build\DataFile.data` exists and contains frequency rows.

## Task 4: Implement `huffman_encode`

**Files:**
- Create: `src/encode/main.cpp`

- [ ] **Step 1: Write implementation**

`huffman_encode` accepts:

```text
huffman_encode [frequency_file] [plain_text_file] [tree_output] [code_output] [encoded_output]
```

Defaults are:

```text
data/output/DataFile.data
data/input/ToBeTran.data
data/output/HuffmanTree.data
data/output/HCode.data
data/output/Code.txt
```

The implementation reads frequency data, builds a Huffman tree, writes tree rows as `ascii_code weight parent lchild rchild`, writes codes as `ascii_code code`, and writes encoded bits to the encoded output file.

- [ ] **Step 2: Verify GREEN for encode target**

Run:

```powershell
cmake --build build --target huffman_encode
.\build\huffman_encode.exe build\DataFile.data data\input\ToBeTran.data build\HuffmanTree.data build\HCode.data build\Code.txt
```

Expected: `build\HuffmanTree.data`, `build\HCode.data`, and `build\Code.txt` exist and are non-empty.

## Task 5: Implement `huffman_decode`

**Files:**
- Create: `src/decode/main.cpp`

- [ ] **Step 1: Write implementation**

`huffman_decode` accepts:

```text
huffman_decode [tree_file] [code_file] [encoded_file] [decoded_output]
```

Defaults are:

```text
data/output/HuffmanTree.data
data/output/HCode.data
data/output/Code.txt
data/output/Textfile.txt
```

The implementation reads the serialized tree and code table, decodes each bit from the encoded file by walking the Huffman tree from the root to leaves, and writes decoded text to the output file.

- [ ] **Step 2: Verify GREEN for decode target**

Run:

```powershell
cmake --build build --target huffman_decode
.\build\huffman_decode.exe build\HuffmanTree.data build\HCode.data build\Code.txt build\Textfile.txt
Compare-Object (Get-Content data\input\ToBeTran.data) (Get-Content build\Textfile.txt)
```

Expected: `Compare-Object` prints no differences.

## Task 6: Write Bilingual Documentation

**Files:**
- Create: `README.md`
- Create: `docs/workflow.md`

- [ ] **Step 1: Write detailed README**

README sections:

```markdown
# huffman-coding-cpp

## 中文说明
### 项目简介
### 功能特性
### 目录结构
### 环境要求
### 构建方法
### 使用流程
### 输入输出文件
### 示例
### 常见问题
### 后续改进

## English
### Overview
### Features
### Project Structure
### Requirements
### Build
### Usage Workflow
### Input And Output Files
### Example
### FAQ
### Future Improvements
```

The Chinese and English sections must both explain the three-stage pipeline, CMake commands, output files, and the repository rename to `huffman-coding-cpp`.

- [ ] **Step 2: Write workflow doc**

`docs/workflow.md` should provide a concise bilingual walkthrough with commands for count, encode, decode, and CTest verification.

- [ ] **Step 3: Verify docs mention bilingual content and commands**

Run:

```powershell
rg -n "中文说明|English|huffman_count|huffman_encode|huffman_decode|ctest" README.md docs\workflow.md
```

Expected: all terms are found.

## Task 7: Remove Old Project Artifacts

**Files:**
- Remove: old tracked files under `count/`, `EnCoding/`, and `DeCoding/` after their source/data responsibilities have moved to `src/` and `data/`.

- [ ] **Step 1: Remove obsolete directories from Git**

Run:

```powershell
git rm -r count EnCoding DeCoding
```

Expected: old source copies, IDE files, build files, executables, and generated files are staged for removal.

- [ ] **Step 2: Verify important content exists in the new layout**

Run:

```powershell
Test-Path src\count\main.cpp
Test-Path src\encode\main.cpp
Test-Path src\decode\main.cpp
Test-Path data\input\Words.txt
Test-Path data\input\ToBeTran.data
```

Expected: every command returns `True`.

## Task 8: Full Verification And Commit

**Files:**
- Verify all files touched by Tasks 1-7.

- [ ] **Step 1: Run full build and test**

Run:

```powershell
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Expected: configure succeeds, all targets build, and `huffman_pipeline` passes.

- [ ] **Step 2: Inspect Git status**

Run:

```powershell
git status --short
```

Expected: only intentional additions, deletions, and modifications for the cleanup are present. Pre-existing unrelated changes should not be reverted.

- [ ] **Step 3: Commit cleanup**

Run:

```powershell
git add .gitignore CMakeLists.txt README.md docs scripts src data
git add -u count EnCoding DeCoding
git commit -m "refactor: organize huffman coding project"
```

Expected: one cleanup commit is created after tests pass.

## Self-Review

- Spec coverage: the plan covers project rename naming, directory cleanup, relative paths, bilingual README, `.gitignore`, build verification, and old artifact removal.
- Placeholder scan: no unresolved placeholder markers are present.
- Type consistency: executable names, data paths, and verification commands are consistent across tasks.
