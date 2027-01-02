#!/usr/bin/env python3
"""Report which CI areas changed as key=value lines for GITHUB_OUTPUT."""

from __future__ import annotations

import fnmatch
import json
import os
from pathlib import Path
import subprocess
import sys

# Each area is triggered by at least one matching path. A pattern starting
# with "!" excludes matching paths again. Patterns are shell-style globs; "*"
# also matches "/", so "main/*" covers all files under main/.
AREAS: dict[str, tuple[str, ...]] = {
    "unit_tests": (
        "main/*",
        "UnitTests/*",
        "Simulator/UnitTests/*",
        "CMakeLists.txt",
        ".github/workflows/unit-tests.yml",
    ),
    "simulator_tests": (
        "main/*",
        "UnitTests/*",
        "Simulator/UnitTests/*",
        "CMakeLists.txt",
        ".github/workflows/simulator-tests.yml",
    ),
    "visual_studio_build": (
        "main/*",
        "Simulator/*",
        "!Simulator/Android/*",
        ".github/workflows/visual-studio-build.yml",
    ),
    "project_sync": (
        "main/*",
        "Simulator/*",
        "!Simulator/Android/*",
        "scripts/check_vcxproj_sync.py",
        ".github/workflows/visual-studio-project-sync.yml",
    ),
    "diagnostics_monitor": (
        "main/*",
        "Simulator/*",
        "!Simulator/Android/*",
        ".github/workflows/diagnostics-monitor-build.yml",
    ),
    "esp32": (
        "main/*",
        "CMakeLists.txt",
        "sdkconfig*",
        ".github/workflows/esp32-build.yml",
    ),
    "android": (
        "main/*",
        "Simulator/Android/*",
        ".github/workflows/android-build.yml",
    ),
    "docs": (
        "Docs/*",
        "main/*",
        "README.md",
        "Manuals.md",
        "Doxyfile",
        ".github/workflows/doxygen.yml",
    ),
    "kicad": (
        "Hardware/Kicad/*",
        ".github/docker/kicad/*",
        ".github/workflows/kicad-design-rules.yml",
    ),
}


def git(*args: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        ["git", *args], capture_output=True, text=True, check=False
    )


def commit_exists(ref: str) -> bool:
    return git("cat-file", "-e", f"{ref}^{{commit}}").returncode == 0


def resolve_range() -> tuple[str, str] | None:
    """Return (base, head) for this workflow event, or None to check all areas."""
    event = os.environ.get("GITHUB_EVENT_NAME", "")
    event_path = os.environ.get("GITHUB_EVENT_PATH", "")
    if event not in ("pull_request", "push") or not event_path:
        return None

    data = json.loads(Path(event_path).read_text(encoding="utf-8"))
    if event == "pull_request":
        base = data["pull_request"]["base"]["sha"]
        head = data["pull_request"]["head"]["sha"]
        if commit_exists(base) and commit_exists(head):
            merge_base = git("merge-base", base, head)
            if merge_base.returncode == 0 and merge_base.stdout.strip():
                return merge_base.stdout.strip(), head
            return base, head
        return None

    base = data.get("before", "")
    head = data.get("after") or os.environ.get("GITHUB_SHA", "HEAD")
    if base and set(base) != {"0"} and commit_exists(base) and commit_exists(head):
        return base, head
    if commit_exists("HEAD~1"):
        return "HEAD~1", head
    return None


def changed_files() -> list[str] | None:
    """Return the changed files, or None to treat all areas as changed."""
    args = sys.argv[1:]
    if args == ["--all"]:
        return None
    if len(args) == 2 and not args[0].startswith("--"):
        base, head = args
    else:
        resolved = resolve_range()
        if resolved is None:
            return None
        base, head = resolved

    if not commit_exists(base) or not commit_exists(head):
        print(
            f"warning: cannot resolve {base}..{head}; treating all areas as changed",
            file=sys.stderr,
        )
        return None

    result = git("diff", "--name-only", base, head)
    if result.returncode != 0:
        print(
            f"warning: git diff failed: {result.stderr.strip()}; "
            "treating all areas as changed",
            file=sys.stderr,
        )
        return None
    return [line for line in result.stdout.splitlines() if line]


def matches(path: str, patterns: tuple[str, ...]) -> bool:
    result = False
    for pattern in patterns:
        negate = pattern.startswith("!")
        candidate = pattern[1:] if negate else pattern
        if fnmatch.fnmatchcase(path, candidate):
            result = not negate
    return result


def main() -> int:
    files = changed_files()
    if files is not None and "scripts/changed_areas.py" in files:
        # A change to the detection script itself must check every area.
        files = None
    for area, patterns in AREAS.items():
        changed = files is None or any(matches(f, patterns) for f in files)
        print(f"{area}={'true' if changed else 'false'}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
