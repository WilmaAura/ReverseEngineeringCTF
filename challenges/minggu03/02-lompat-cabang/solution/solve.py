#!/usr/bin/env python3
"""Template solver konseptual untuk membelokkan cabang validasi saat runtime."""

from pathlib import Path

TARGET_BINARY = Path(__file__).resolve().parent.parent / "dist" / "lompat-cabang"
EXPECTED_FORMAT = "CTF{<conceptual_placeholder>}"


def describe_approach() -> None:
    print(f"Target   : {TARGET_BINARY.name}")
    print("Mekanisme: Break di cek_lisensi, finish, set $rax = 1, lalu continue agar buka_arsip dipanggil.")
    print(f"Format   : {EXPECTED_FORMAT}")


if __name__ == "__main__":
    describe_approach()
