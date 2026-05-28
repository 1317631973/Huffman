from __future__ import annotations

import argparse
import os
import shutil
import subprocess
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
    run(
        [
            str(encode_bin),
            str(frequencies),
            str(plain),
            str(tree),
            str(codes),
            str(encoded),
        ],
        source_dir,
    )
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
