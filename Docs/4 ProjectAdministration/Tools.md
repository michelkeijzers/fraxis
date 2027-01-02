# TOOLS (CODE ANALYZERS & METRICS)

## Introduction

This document describes all tooling needed for developing.

## Microsoft VSCode

Used for the ESP build.

Extensions:

* Espressif IDF

All extensions are explained in more detailed later.

## Microsoft Visual Studio 2026

Used for the Simulator.

Extensions:

All extensions are explained in more detailed later.

## GitHub / GitLens

GitHub is used.

Link to repository: https://github.com/michelkeijzers/fraxis

Install Gitlens.

## VS Code Settings

See .vscode/c_cpp_properties.json

## Visual Studio

In project, select Compiler/general, set W4 (warnings) and Treat warnings as errors.

## clang-tidy, clang-format

clang-d is NOT used because it gives a lot of unknown (red underlined) include files which cannot be
fixed easily. Visual Studio already has good internal functionality for clang tidy.

clang-tidy is used on both VS Code and Visual Studio.

For VSCode:

Install clang-tidy and clang-format.

Files used are:

* .vscode/c_cpp_properties.json
* .vscode/settings.json: default intellisense (not clangd), formatter: clang-format
* .clang-format: .cpp, LLVM, indent 4, braces: Allman
* .clang-tidy: No Fuchsia (google related), treat warnings as errors.

For Visual Studio:

Install clang-tidy and clang-format.
Files clang-format and clang-tidy are used as above (same files).

### CodeMaid

For clean up.

### Espressif IDF

To be installed in VSCode only as it creates the ESP32 build.

### GitLens

For checking GIT history.

### SonarCube

On Visual Studio, install SonarCube.
It does not need to be connected toi a server.
Check the report (manually) via the menu Extensions/SonarCube/Show SonarCube Report.
It shows TODOs and other issues.

Suppress warnings/errors:

```
// NOSONAR
```

It is not possible to suppress specific warnings/errors, the suppression is for all sonar warnings/
errors in the same line.

###

Metrics / Code complexity
Method length: <= 50 physical lines
Cyclomatic complexity: <= 10 per method
Cognitive complexity : <= 15 per method
Parameters per method: <= 5 parameters
Nesting depth: <= 4 nested levels

MEMORY LEAKS
Visual Studio diagnostics, memory profile

ASan
Built in Visual Studio /sanitize-address
in ESP-IDF: component config->Heap memory debugging-> enable address sanitizer

Stack overflow
Compile-time Stack safety gate
ESP
Add
-werror=frame-larger-than=256
This checks per function the stack usage.
Windows:
Compile as x86 / 32 bit.
Use 4 byte pointers to have same pointer length in ESP by using
/we6262 /analyze:stacksize 256
// Compile-time quality gate in M00_System
static_assert(sizeof(void) == 4, "Error: Simulator must be compiled as a 32-bit (x86) application!");
In Windows a tracker can be used, per (j)thread, checking the stack limits in the main loop of each RTOS task (jthread).
Prevent: use unique_ptr instead of long arrays, auto removal (which is needed for unit tests).
FORMATTING
Clang-Format
EditorConfig
Both on VSCode and Visual studio
for keeping same end of line styles etc

WOKWI
Uses .elf file to run.
GIT
Gitlens

UNIT TESTING

Host unit tests are in `UnitTests` and `Simulator/UnitTests`. They run on Linux and Windows.

- `fraxis_unit_tests`: dependency-free host tests with the test framework in `UnitTests/TestFramework.hpp`.
- `fraxis_esp_nvs_tests`: host tests for the ESP NVS implementation, compiled against fake ESP-IDF headers in `UnitTests/FakeEspIdf`.
- `fraxis_simulator_tests`: GoogleTest tests from `Simulator/UnitTests`, enabled with `FRAXIS_BUILD_SIMULATOR_TESTS=ON`.

Run the default host tests (includes `fraxis_unit_tests` and `fraxis_esp_nvs_tests`):

```
cmake -S UnitTests -B UnitTests/build -DCMAKE_BUILD_TYPE=Release
cmake --build UnitTests/build --parallel
ctest --test-dir UnitTests/build --output-on-failure
```

Run the simulator tests on Linux (requires GoogleTest, for example `libgtest-dev`):

```
cmake -S UnitTests -B UnitTests/build-simulator -DCMAKE_BUILD_TYPE=Debug -DFRAXIS_BUILD_SIMULATOR_TESTS=ON
cmake --build UnitTests/build-simulator --parallel
ctest --test-dir UnitTests/build-simulator --output-on-failure
```

Test doubles are shared in `UnitTests/Mocks.hpp` and `Simulator/UnitTests/M90_Utilities/TestDoubles.hpp`. Device driver tests use mocks for the I2C service, RMT service and NVS service. They cover I2C timeout and missing device, RMT timeout and NVS read/write failure. Programmer-error asserts are tested with death tests in `Simulator/UnitTests/M90_Utilities/Assert/AssertTests.cpp`.

OpenCppCoverage and Visual Studio coverage tools can be used for local coverage runs.


## See also

- [Project Sizes](ProjectHistory.md)
- [SHORT TERM](TodoList.md)
- [Modules](../3%20Software/Framework/Modules.md)
