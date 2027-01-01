# Unit tests

Host unit tests for the platform independent modules (M00 up to M99) of the
fraxis firmware. The tests use a small dependency-free test framework
(see `TestFramework.hpp`) and run on any machine with CMake and a C++20
compiler.

## Run

```bash
cmake -S UnitTests -B UnitTests/build -DCMAKE_BUILD_TYPE=Release
cmake --build UnitTests/build --parallel
ctest --test-dir UnitTests/build --output-on-failure
```

## Scope

- M00_System: device settings validator, diagnostics manager, diagnostics
  queue reader/writer and watchdog (pure logic).
- M10_Composition: utilities and services context (set/get of injected
  dependencies). The remaining sub-contexts and builders depend on Windows or
  ESP-IDF sources and are tested in the Visual Studio unit test project.
- M30_Messages: messages, queues and queue processor (pure logic).
- M40_DomainModels: domain model base, led strips domain model (serpentine
  pixel indexing), TM1637 domain model (value/time formatting).
- M50_DeviceModels: device model base and WS28xx GRB buffer filler
  (gamma correction and current limiting).
- M60_DeviceDrivers: device driver and task device drivers delegate base
  classes.
- M80_Services: service base class.
- M81_RtosServices: RTOS service/queue/task base classes.
- M90_Utilities: algorithm, assert, container, dirty, initializable, math,
  string and time utilities.

Hardware or OS bound code is not unit tested on the host:

- Esp* service/driver implementations (ESP-IDF peripherals, FreeRTOS).
- `M90_Utilities/Log` and `M90_Utilities/Task` (Windows.h / FreeRTOS bound).
- `M72_SharedSimulator` (shared simulator components; the pure waveform generator is covered by the host tests).
- M10 composition (except the utilities and services context tests) and
  M20-M27 applications are excluded on purpose; the orchestrator and
  composition are covered by the simulator unit tests.
