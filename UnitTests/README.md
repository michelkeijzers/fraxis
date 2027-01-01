# Unit tests

Host unit tests for the platform independent modules (M00 up to M99) of the
fraxis firmware. CMake builds these test targets:

- `fraxis_unit_tests`: dependency-free host tests (see `TestFramework.hpp`).
- `fraxis_esp_nvs_tests`: host tests for the ESP NVS implementation, compiled
  against minimal fake ESP-IDF headers.
- `fraxis_simulator_tests`: GoogleTest tests from `Simulator/UnitTests`, enabled
  with `FRAXIS_BUILD_SIMULATOR_TESTS=ON`. This target contains all
  platform-independent simulator tests.

## Run

Default host tests:

```bash
cmake -S UnitTests -B UnitTests/build -DCMAKE_BUILD_TYPE=Release
cmake --build UnitTests/build --parallel
ctest --test-dir UnitTests/build --output-on-failure
```

Simulator tests on Linux (requires GoogleTest, for example `libgtest-dev`):

```bash
cmake -S UnitTests -B UnitTests/build-simulator \
  -DCMAKE_BUILD_TYPE=Debug \
  -DFRAXIS_BUILD_SIMULATOR_TESTS=ON
cmake --build UnitTests/build-simulator --parallel
ctest --test-dir UnitTests/build-simulator --output-on-failure
```

The `host-sanitizers` CI job runs the simulator tests on Linux with
AddressSanitizer and UndefinedBehaviorSanitizer enabled.

## Scope

All platform-independent simulator tests in `Simulator/UnitTests` run on Linux
through `fraxis_simulator_tests`. This covers M00, M10 composition, M20-M27
applications and menu, M30, M40, M50, M60, M80, M81 and M90 tests, including
the Host service implementations.

The only Windows-only test is
`TimeUtilitiesTest.WindowsHighResolutionTimerRestoresResolutionOnDestruction`
in `Simulator/UnitTests/M90_Utilities/Time/TimeUtilitiesTests.cpp`. It is only
compiled and registered with MSVC. The other time tests in that file run on
Linux.

Hardware or OS bound code is not unit tested on Linux:

- `Esp*` service and driver implementations (ESP-IDF peripherals and
  FreeRTOS).
- `M70_WindowsSimulator` and `M71_AndroidSimulator` (platform simulator
  backends).
- `M90_Utilities/Time/WindowsHighResolutionTimer` (Windows timer API).
