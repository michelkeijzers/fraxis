#!/usr/bin/env python3
"""Style checks for changed lines: cspell spelling and clang-tidy.

Usage:
    check_style.py spelling <base> <head>
    check_style.py tidy <base> <head> <build-dir>

Only lines that changed between <base> and <head> are checked. The rest of
the file is ignored, so existing style findings do not block a small change.
"""

from __future__ import annotations

import json
import os
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
CSPELL_CONFIG = ROOT / "cspell.json"
CSPELL_EXCLUDED = {"cspell.json"}
DIAGNOSTIC_PATTERN = re.compile(r"^(.*):(\d+):(\d+) - (.*)$")
HUNK_PATTERN = re.compile(r"\+(\d+)(?:,(\d+))?")


def git(*args: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        ["git", "-C", str(ROOT), *args],
        capture_output=True,
        text=True,
        check=False,
    )


def changed_files(base: str, head: str) -> list[str]:
    result = git("diff", "--name-only", "--diff-filter=d", base, head)
    if result.returncode != 0:
        raise SystemExit(f"git diff failed: {result.stderr.strip()}")
    return [line for line in result.stdout.splitlines() if line]


def added_lines(base: str, head: str) -> dict[str, list[tuple[int, int]]]:
    """Return the added line ranges in <head> for each changed file."""
    result = git("diff", "--unified=0", "--no-color", "--no-ext-diff", base, head)
    if result.returncode != 0:
        raise SystemExit(f"git diff failed: {result.stderr.strip()}")
    ranges: dict[str, list[tuple[int, int]]] = {}
    current: str | None = None
    for line in result.stdout.splitlines():
        if line.startswith("+++ "):
            path = line[4:]
            if path == "/dev/null":
                current = None
                continue
            if path.startswith("b/"):
                path = path[2:]
            current = path
            ranges.setdefault(current, [])
        elif line.startswith("@@ ") and current is not None:
            match = HUNK_PATTERN.search(line)
            if match is None:
                continue
            start = int(match.group(1))
            count = int(match.group(2)) if match.group(2) is not None else 1
            if count > 0:
                ranges[current].append((start, start + count - 1))
    return ranges


def in_ranges(line: int, ranges: list[tuple[int, int]]) -> bool:
    return any(start <= line <= end for start, end in ranges)


def check_spelling(base: str, head: str) -> int:
    ranges = added_lines(base, head)
    files = [
        path
        for path in changed_files(base, head)
        if path in ranges and path not in CSPELL_EXCLUDED and (ROOT / path).is_file()
    ]
    if not files:
        print("No changed files to spell check.")
        return 0

    cspell = os.environ.get("CSPELL", "cspell")
    result = subprocess.run(
        [
            cspell,
            "--config",
            str(CSPELL_CONFIG),
            "--no-progress",
            "--no-summary",
            "--relative",
            *files,
        ],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=False,
    )
    output = (result.stdout + result.stderr).strip()
    failures: list[str] = []
    parsed = 0
    for line in output.splitlines():
        match = DIAGNOSTIC_PATTERN.match(line)
        if match is None:
            continue
        parsed += 1
        path = match.group(1).replace("\\", "/")
        if path.startswith("./"):
            path = path[2:]
        line_number = int(match.group(2))
        column = match.group(3)
        message = match.group(4)
        if in_ranges(line_number, ranges.get(path, [])):
            failures.append(f"{path}:{line_number}:{column} - {message}")

    if result.returncode not in (0, 1) or (result.returncode == 1 and parsed == 0):
        if output:
            print(output)
        print(
            f"cspell failed with exit code {result.returncode}",
            file=sys.stderr,
        )
        return 1

    if failures:
        for failure in failures:
            print(failure, file=sys.stderr)
        print(
            f"Spelling check failed: {len(failures)} unknown word(s) on changed lines.\n"
            "Add correct project words to cspell.json, or fix the spelling.",
            file=sys.stderr,
        )
        return 1

    print("Spelling check passed for changed lines.")
    return 0


def check_tidy(base: str, head: str, build_dir: str) -> int:
    compile_db_path = Path(build_dir) / "compile_commands.json"
    if not compile_db_path.is_file():
        raise SystemExit(f"Compile database not found: {compile_db_path}")
    entries = json.loads(compile_db_path.read_text(encoding="utf-8"))
    host_sources: set[str] = set()
    for entry in entries:
        try:
            path = Path(entry["file"]).resolve()
            host_sources.add(path.relative_to(ROOT).as_posix())
        except (KeyError, ValueError):
            continue

    ranges = added_lines(base, head)
    sources = [
        path
        for path in changed_files(base, head)
        if path in host_sources
        and path.endswith((".c", ".cc", ".cpp", ".cxx"))
        and ranges.get(path)
    ]
    if not sources:
        print("No changed host C++ source files to check with clang-tidy.")
        return 0

    line_filter = json.dumps(
        [
            {"name": path, "lines": [[start, end] for start, end in file_ranges]}
            for path, file_ranges in ranges.items()
            if file_ranges
        ]
    )
    clang_tidy = os.environ.get("CLANG_TIDY", "clang-tidy")
    failed = False
    for source in sources:
        result = subprocess.run(
            [
                clang_tidy,
                "-p",
                str(Path(build_dir).resolve()),
                "--quiet",
                f"--line-filter={line_filter}",
                source,
            ],
            cwd=ROOT,
            capture_output=True,
            text=True,
            check=False,
        )
        output = (result.stdout + result.stderr).strip()
        if result.returncode != 0:
            failed = True
            print(f"clang-tidy findings in {source}:", file=sys.stderr)
            if output:
                print(output, file=sys.stderr)
        elif output:
            print(output)

    if failed:
        print(
            "clang-tidy check failed: fix the findings on the changed lines.",
            file=sys.stderr,
        )
        return 1

    print("clang-tidy check passed for changed host C++ source files.")
    return 0


def main() -> int:
    args = sys.argv[1:]
    if len(args) == 3 and args[0] == "spelling":
        return check_spelling(args[1], args[2])
    if len(args) == 4 and args[0] == "tidy":
        return check_tidy(args[1], args[2], args[3])
    print(__doc__.strip(), file=sys.stderr)
    return 2


if __name__ == "__main__":
    raise SystemExit(main())
