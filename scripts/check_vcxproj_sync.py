#!/usr/bin/env python3
"""Check that Visual Studio project and filter file lists are in sync."""

from __future__ import annotations

from collections import Counter, defaultdict
from pathlib import Path
import sys
from xml.etree import ElementTree as ET

ROOT = Path(__file__).resolve().parents[1]
NS = {"ms": "http://schemas.microsoft.com/developer/msbuild/2003"}
IGNORED_ITEM_TAGS = {"Filter", "ProjectConfiguration"}

SIMULATOR_PROJECT = ROOT / "Simulator" / "Simulator" / "Simulator.vcxproj"
UNITTESTS_PROJECT = ROOT / "Simulator" / "UnitTests" / "UnitTests.vcxproj"
DIAGNOSTICS_MONITOR_PROJECT = (
    ROOT / "Simulator" / "DiagnosticsMonitor" / "DiagnosticsMonitor.vcxproj"
)
DIAGNOSTICS_MONITOR_TEST_PROJECT = (
    ROOT
    / "Simulator"
    / "DiagnosticsMonitorTest"
    / "DiagnosticsMonitorTest.vcxproj"
)


def rel(path: Path) -> str:
    try:
        return path.resolve().relative_to(ROOT).as_posix()
    except ValueError:
        return path.as_posix()


def parse_items(path: Path) -> dict[str, list[str]]:
    root = ET.parse(path).getroot()
    items: dict[str, list[str]] = defaultdict(list)
    for group in root.findall("ms:ItemGroup", NS):
        for element in group:
            tag = element.tag.split("}")[-1]
            if tag in IGNORED_ITEM_TAGS:
                continue
            include = element.get("Include")
            if include:
                items[tag].append(include)
    return items


def resolve_path(project_path: Path, include: str) -> Path:
    return (project_path.parent / include.replace("\\", "/")).resolve()


def check_project(
    project_path: Path,
    *,
    check_unit_tests: bool,
    errors: list[str],
    source_dir: Path | None = None,
    production_subdir: str | None = None,
) -> None:
    project_items = parse_items(project_path)
    project_name = rel(project_path)

    # Duplicate entries in the project itself.
    for item_type, includes in project_items.items():
        for include, count in Counter(includes).items():
            if count > 1:
                errors.append(
                    f"{project_name}: duplicate {item_type} entry '{include}' "
                    f"({count} times)"
                )

    # Every project entry must point to a file that exists.
    resolved_items: dict[str, set[str]] = defaultdict(set)
    for item_type, includes in project_items.items():
        for include in includes:
            resolved = resolve_path(project_path, include)
            resolved_items[item_type].add(rel(resolved))
            if not resolved.is_file():
                errors.append(
                    f"{project_name}: {item_type} entry '{include}' "
                    f"points to a missing file: {rel(resolved)}"
                )

    # All production sources and headers must be listed. Projects that use
    # only part of main/ pass a subdirectory. The Android simulator (M71) is
    # built with the Android NDK, not with Visual Studio.
    production_root = ROOT / "main"
    if production_subdir is not None:
        production_root = production_root / production_subdir
    android_dir = (ROOT / "main" / "M71_AndroidSimulator").resolve()
    expected = {
        "ClCompile": {
            rel(path) for path in production_root.glob("**/*.cpp")
            if android_dir not in path.resolve().parents
        },
        "ClInclude": {
            rel(path) for path in production_root.glob("**/*.hpp")
            if android_dir not in path.resolve().parents
        },
    }
    if check_unit_tests:
        expected["ClCompile"] |= {
            rel(path) for path in (ROOT / "Simulator" / "UnitTests").glob("**/*Tests.cpp")
        }
    if source_dir is not None:
        expected["ClCompile"] |= {rel(path) for path in source_dir.glob("*.cpp")}
        expected["ClInclude"] |= {rel(path) for path in source_dir.glob("*.hpp")}

    for item_type, expected_paths in expected.items():
        missing = sorted(expected_paths - resolved_items[item_type])
        if missing:
            errors.append(
                f"{project_name}: missing {item_type} entries for "
                f"{len(missing)} source file(s): " + ", ".join(missing)
            )

    # The filter file must describe exactly the same items as the project.
    filters_path = Path(str(project_path) + ".filters")
    if not filters_path.is_file():
        errors.append(f"{project_name}: missing filter file {rel(filters_path)}")
        return

    filter_items = parse_items(filters_path)
    filters_name = rel(filters_path)

    for item_type in sorted(set(project_items) | set(filter_items)):
        project_set = set(project_items.get(item_type, []))
        filter_set = set(filter_items.get(item_type, []))

        duplicates = sorted(
            include
            for include, count in Counter(filter_items.get(item_type, [])).items()
            if count > 1
        )
        if duplicates:
            errors.append(
                f"{filters_name}: duplicate {item_type} entries: "
                + ", ".join(duplicates)
            )

        missing_in_filters = sorted(project_set - filter_set)
        if missing_in_filters:
            errors.append(
                f"{filters_name}: {item_type} entries missing from filter file: "
                + ", ".join(missing_in_filters)
            )

        stale_in_filters = sorted(filter_set - project_set)
        if stale_in_filters:
            errors.append(
                f"{filters_name}: {item_type} entries not in project file: "
                + ", ".join(stale_in_filters)
            )

    root = ET.parse(filters_path).getroot()
    definitions = [
        element
        for element in root.findall(".//ms:Filter", NS)
        if element.find("ms:UniqueIdentifier", NS) is not None
    ]

    names: list[str] = []
    guids: list[str] = []
    for definition in definitions:
        name = definition.get("Include")
        guid = definition.findtext("ms:UniqueIdentifier", default="", namespaces=NS)
        if name:
            names.append(name)
        if guid:
            guids.append(guid)

    for name, count in Counter(names).items():
        if count > 1:
            errors.append(
                f"{filters_name}: duplicate filter definition '{name}' "
                f"({count} times)"
            )
    for guid, count in Counter(guids).items():
        if count > 1:
            errors.append(
                f"{filters_name}: duplicate filter identifier '{guid}' "
                f"({count} times)"
            )

    # Every filter used by an entry must be defined, and all definitions should
    # be used directly or as a parent folder of a used filter.
    referenced: set[str] = set()
    for group in root.findall("ms:ItemGroup", NS):
        for element in group:
            tag = element.tag.split("}")[-1]
            if tag in IGNORED_ITEM_TAGS:
                continue
            filter_element = element.find("ms:Filter", NS)
            if filter_element is not None and filter_element.text:
                referenced.add(filter_element.text)

    defined = set(names)
    undefined = sorted(referenced - defined)
    if undefined:
        errors.append(
            f"{filters_name}: filter entries reference undefined filter(s): "
            + ", ".join(undefined)
        )

    used_with_parents: set[str] = set()
    for name in referenced:
        parts = name.split("\\")
        for index in range(1, len(parts) + 1):
            used_with_parents.add("\\".join(parts[:index]))

    unused = sorted(defined - used_with_parents)
    if unused:
        errors.append(
            f"{filters_name}: unused filter definition(s): " + ", ".join(unused)
        )


def main() -> int:
    errors: list[str] = []
    check_project(SIMULATOR_PROJECT, check_unit_tests=False, errors=errors)
    check_project(UNITTESTS_PROJECT, check_unit_tests=True, errors=errors)
    check_project(
        DIAGNOSTICS_MONITOR_PROJECT,
        check_unit_tests=False,
        errors=errors,
        source_dir=DIAGNOSTICS_MONITOR_PROJECT.parent,
        production_subdir="M78_DiagnosticsMonitor",
    )
    check_project(
        DIAGNOSTICS_MONITOR_TEST_PROJECT,
        check_unit_tests=False,
        errors=errors,
        source_dir=DIAGNOSTICS_MONITOR_TEST_PROJECT.parent,
        production_subdir="M78_DiagnosticsMonitor",
    )

    if errors:
        for error in errors:
            print(f"ERROR: {error}", file=sys.stderr)
        print(
            f"Visual Studio project sync check failed with {len(errors)} error(s).",
            file=sys.stderr,
        )
        return 1

    print("Visual Studio project files and filters are in sync with the sources.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
