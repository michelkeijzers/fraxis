#!/usr/bin/env python3
"""Check added lines in changed C++ and Markdown files for trailing whitespace."""

from __future__ import annotations

import subprocess
import sys

FILE_PATTERNS = ("*.hpp", "*.cpp", "*.md")


def check(base: str, head: str) -> int:
    command = [
        "git",
        "diff",
        "--unified=0",
        "--no-color",
        "--diff-filter=ACMR",
        base,
        head,
        "--",
        *FILE_PATTERNS,
    ]
    result = subprocess.run(command, capture_output=True, check=False)
    if result.returncode != 0:
        sys.stderr.write(result.stderr.decode("utf-8", errors="replace"))
        return result.returncode

    errors: list[str] = []
    current_file = ""
    new_line = 0

    for raw_line in result.stdout.splitlines():
        if raw_line.startswith(b"+++ "):
            path = raw_line[4:].strip()
            current_file = path[2:].decode("utf-8", errors="replace") if path.startswith(b"b/") else ""
            continue

        if raw_line.startswith(b"@@ "):
            header = raw_line.decode("utf-8", errors="replace")
            plus_part = header.split("+", 1)[1].split(" ", 1)[0]
            new_line = int(plus_part.split(",", 1)[0])
            continue

        if not current_file or not raw_line.startswith(b"+"):
            continue

        if raw_line.startswith(b"+++"):
            continue

        content = raw_line[1:]
        if content.endswith(b"\r"):
            content = content[:-1]

        if content.endswith((b" ", b"\t")):
            errors.append(f"{current_file}:{new_line}: trailing whitespace")
        new_line += 1

    if errors:
        for error in errors:
            sys.stderr.write(f"ERROR: {error}\n")
        sys.stderr.write(
            f"Trailing whitespace check failed with {len(errors)} error(s).\n"
        )
        return 1

    print("No trailing whitespace found in changed files.")
    return 0


def main() -> int:
    if len(sys.argv) != 3:
        print("Usage: check_trailing_whitespace.py <base> <head>", file=sys.stderr)
        return 2
    return check(sys.argv[1], sys.argv[2])


if __name__ == "__main__":
    raise SystemExit(main())
