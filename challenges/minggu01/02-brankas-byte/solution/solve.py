#!/usr/bin/env python3
"""Template solver konseptual untuk ekstraksi dan decoding byte .rodata."""

from pathlib import Path

TARGET_BINARY = Path(__file__).resolve().parent.parent / "dist" / "brankas-byte"
EXPECTED_FORMAT = "CTF{<conceptual_placeholder>}"


def describe_approach() -> None:
    print(f"Target   : {TARGET_BINARY.name}")
    print("Mekanisme: Baca blok byte non-ASCII di section .rodata lalu balik transformasi bitwise-nya.")
    print(f"Format   : {EXPECTED_FORMAT}")


if __name__ == "__main__":
    describe_approach()
