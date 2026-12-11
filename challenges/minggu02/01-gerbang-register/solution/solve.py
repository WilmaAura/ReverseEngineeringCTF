#!/usr/bin/env python3
"""Template solver konseptual untuk analisis aritmetika register & percabangan."""

from pathlib import Path

TARGET_BINARY = Path(__file__).resolve().parent.parent / "dist" / "gerbang-register"
EXPECTED_FORMAT = "CTF{<conceptual_placeholder>}"


def describe_approach() -> None:
    print(f"Target   : {TARGET_BINARY.name}")
    print("Mekanisme: Rekonstruksi argumen register (rdi, rsi, rdx), rumus aritmetika, dan cabang cmp/jcc dari objdump.")
    print(f"Format   : {EXPECTED_FORMAT}")


if __name__ == "__main__":
    describe_approach()
