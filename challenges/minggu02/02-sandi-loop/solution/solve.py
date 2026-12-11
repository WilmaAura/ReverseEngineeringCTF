#!/usr/bin/env python3
"""Template solver konseptual untuk pembalikan loop transformasi karakter."""

from pathlib import Path

TARGET_BINARY = Path(__file__).resolve().parent.parent / "dist" / "sandi-loop"
EXPECTED_FORMAT = "CTF{<conceptual_placeholder>}"


def describe_approach() -> None:
    print(f"Target   : {TARGET_BINARY.name}")
    print("Mekanisme: Lacak urutan xor berindeks dan offset di dalam loop objdump, lalu balik operasinya terhadap byte .rodata.")
    print(f"Format   : {EXPECTED_FORMAT}")


if __name__ == "__main__":
    describe_approach()
