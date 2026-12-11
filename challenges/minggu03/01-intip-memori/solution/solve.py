#!/usr/bin/env python3
"""Template solver konseptual untuk membaca nilai pembanding runtime via breakpoint."""

from pathlib import Path

TARGET_BINARY = Path(__file__).resolve().parent.parent / "dist" / "intip-memori"
EXPECTED_FORMAT = "CTF{<conceptual_placeholder>}"


def describe_approach() -> None:
    print(f"Target   : {TARGET_BINARY.name}")
    print("Mekanisme: Siapkan input dummy sepanjang tabel, break di memcmp, lalu baca x/s $rsi sebelum buffer dinolkan.")
    print(f"Format   : {EXPECTED_FORMAT}")


if __name__ == "__main__":
    describe_approach()
