# huffman-coding-cpp Repository Cleanup Design

## Goal

Turn the existing Huffman repository into a reproducible C++ project named `huffman-coding-cpp`, with a clear README, clean source layout, ignored build artifacts, relative file paths, and a commit-ready state.

## Current State

The repository contains three separate CMake projects:

- `count`: counts character frequencies from an input text file.
- `EnCoding`: builds a Huffman tree and code table, then encodes text.
- `DeCoding`: reads the generated tree/code files and decodes encoded text.

The current project also tracks IDE files, CMake build directories, executables, and generated data. Several source files use hard-coded absolute paths such as `D:\study\Huffman\...`, which prevents the project from running after clone unless the user has the same local directory layout.

## Target Repository Name

Use `huffman-coding-cpp` as the project and GitHub repository name. Local source and CMake names should match this name where practical. GitHub repository renaming itself must be done through GitHub settings or a GitHub-authenticated CLI.

## Proposed Layout

```text
huffman-coding-cpp/
  CMakeLists.txt
  README.md
  .gitignore
  data/
    input/
      Words.txt
      ToBeTran.data
      CodeFile.data
    output/
      .gitkeep
  docs/
    workflow.md
  src/
    count/
      main.cpp
    encode/
      main.cpp
    decode/
      main.cpp
```

This keeps the original three-stage workflow while making the repository easier to build and explain.

## Code Changes

- Rename project directories conceptually from `EnCoding` and `DeCoding` to `encode` and `decode`.
- Add one root `CMakeLists.txt` that builds three executables: `huffman_count`, `huffman_encode`, and `huffman_decode`.
- Replace absolute paths with command-line arguments and sensible defaults under `data/input` and `data/output`.
- Preserve the existing algorithm shape unless a small fix is required to make the workflow reliable.
- Avoid broad algorithm rewrites in this cleanup pass.

## Documentation

Write a detailed bilingual `README.md` in Chinese and English. The Chinese version should come first because the repository owner and likely primary readers are Chinese-speaking learners. The English version should mirror the same operational content so the GitHub project is understandable to a wider audience. Cover:

- Project purpose and Huffman coding background.
- Repository structure.
- Build prerequisites.
- CMake build commands.
- Step-by-step usage for count, encode, and decode.
- Input and output file descriptions.
- Example workflow.
- Notes about repository renaming to `huffman-coding-cpp`.
- Known limitations and future improvements.

Add `docs/workflow.md` if the README becomes too long for operational details.

## Cleanup

- Add `.gitignore` for CMake build folders, IDE metadata, executables, object files, generated output files, and temporary logs.
- Stop tracking build outputs and IDE files while preserving source files and meaningful sample input files.
- Keep sample input files in version control so the project is runnable after clone.

## Verification

After implementation:

- Configure with CMake from a clean build directory.
- Build all three executables.
- Run the count, encode, and decode pipeline against sample data.
- Confirm generated output files appear under `data/output`.
- Confirm `git status` contains only intentional source, docs, and config changes.

## Out of Scope

- Full conversion into a single CLI application.
- Adding a test framework.
- Optimizing compression ratio or binary bit-packing.
- Changing the public GitHub repository name without user authorization.
