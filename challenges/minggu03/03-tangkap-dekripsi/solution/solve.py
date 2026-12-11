#!/usr/bin/env python3
"""Template solver konseptual untuk menangkap hasil dekripsi heap sebelum dihapus."""

from pathlib import Path

TARGET_BINARY = Path(__file__).resolve().parent.parent / "dist" / "tangkap-dekripsi"
EXPECTED_FORMAT = "CTF{<conceptual_placeholder>}"


def describe_approach() -> None:
    print(f"Target   : {TARGET_BINARY.name}")
    print("Mekanisme: Temukan path lewat openat, buat filenya, break di explicit_bzero, lalu baca x/s $rdi pada pemanggilan kedua.")
    print(f"Format   : {EXPECTED_FORMAT}")


if __name__ == "__main__":
    describe_approach()
