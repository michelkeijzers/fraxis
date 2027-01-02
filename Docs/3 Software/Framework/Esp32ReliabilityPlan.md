# ESP32-S3 RELIABILITY PLAN

This plan records the reliability risks found in the ESP32 code and the work
needed to reduce crashes, hangs and unwanted restarts. The findings come from a
static code review. They are not yet measured on hardware.

## Goal

The firmware should keep running when one peripheral fails or one transfer has
an error. Only a real fault that cannot be repaired should restart the chip.
The target is a full diagnostic run of at least 72 hours with:

- No unexpected reset.
- No reset with reason Panic, Watchdog or Brownout.
- At least 25% free stack on every task.
- Stable free heap and largest free block.
- Recovery without restart when the I2C bus has a short error.

## Current risks

| # | Risk | Main location |
| - | ---- | ------------- |
| 1 | Asserts stop the chip. Any failed assert calls `abort()`. | `M90_Utilities/Assert/Assert.cpp` |
| 2 | Every I2C error asserts. A missing or noisy device causes a boot loop or a restart. | `M60_DeviceDrivers/I2c/I2cDeviceDriver.cpp`, `M10_Composition/I2c/I2cContext.cpp` |
| 3 | RMT and SPI start-up or transfer errors assert. | `M60_DeviceDrivers/Ws28xx/Ws2812Rmt.cpp`, `SpiDeviceDriver.cpp` |
| 4 | The software watchdog restarts on the first missed heartbeat. | `M00_System/WatchDog.cpp`, `M10_Composition/Builder.cpp` |
| 5 | The ESP-IDF task watchdog and panic mode are not configured in `sdkconfig.defaults`. | `sdkconfig.defaults` |
| 6 | Most tasks have a 4096 byte stack. C++ strings and logging can use more. | Task builders in `M10_Composition` |
| 7 | Normal work allocates and frees dynamic memory. This can fragment the heap. | LCD, SPI, log, NVS, watchdog code |
| 8 | Log uses one shared buffer and indentation counter from several tasks. | `M90_Utilities/Log/Log.cpp` |
| 9 | Power, I2C wiring and NVS wear can cause brownout, NACK or flash errors. | Hardware and install |
| 10 | There is no soak test or recovery test yet. | Test process |

## Rules

- Use an assert only for a programmer error, such as a bad constant or an
  impossible state.
- Use a normal error return for a hardware error, such as a NACK, timeout or
  full queue.
- Log a hardware error at Warning or Error level. Do not stop the system.
- Keep the last good input or output value while a device is unavailable.
- Retry a failed transfer a small number of times before reporting failure.
- Measure every change on hardware before this plan is closed.

## Phase 0: Baseline and visibility

Purpose: know why a board restarts before changing the recovery behavior.

- [ ] Record a baseline on the complete board. Capture the boot facts,
      including the `reset` reason, and the first 10 minutes of diagnostics.
- [ ] Run a 24 hour log-only soak test. Save the diagnostics stream.
- [ ] Record stack use, heap free, heap minimum and largest free block.
- [ ] Add a short test note with the board, firmware commit, power supply and
      sensor wiring.
- [x] Confirm the build with the ESP-IDF workflow and run the host unit tests.

Done when: the baseline file exists and shows the reset reason and resource
trends for the current firmware.

## Phase 1: Make hardware errors recoverable

Purpose: remove the boot loop and most restart causes. This phase has the
highest value.

### 1.1 Define the error policy

- [x] Keep `DeviceSettingsValidator` checks as asserts. They check build
      constants and wiring definitions, not live hardware.
- [x] Change live I/O errors to return codes or `bool` results with a logged
      reason.
- [x] Add one helper for "retry and log". Use it for I2C, SPI and RMT transfers.
- [x] Make sure a failed read leaves the old value intact.

### 1.2 I2C devices

- [x] Change `I2cDeviceDriver` read and write functions to return an error
      instead of asserting `ESP_OK`.
- [x] Retry an I2C transfer up to 3 times. Use a short timeout per attempt.
- [x] Add I2C bus recovery after a timeout. Send the stop sequence or reset the
      bus, then reinstall or re-enable the driver if needed.
- [x] Change the LCD driver and the MCP23017 driver to handle a failed transfer.
- [x] Change the DS3231 read path to keep the last time on an error.
- [x] Do not stop the boot when the LCD, MCP23017 or DS3231 is absent. Mark the
      device as unavailable, log one error and try again later.
- [x] Keep the system usable without the LCD. Menus and games must still run.
- [x] If the MCP23017 is absent, keep safe input defaults and keep polling for
      the device.

### 1.3 RMT, SPI, PWM and GPIO

- [x] Change `Ws2812Rmt::Initialize`, `Transmit` and `WaitUntilDone` to return
      an error. Do not assert on RMT errors or a 100 ms wait timeout.
- [x] Keep the previous LED frame on a failed transmit. Retry on the next frame.
- [x] Change `SpiDeviceDriver::Initialize` to return an error. Mark the SD card
      as unavailable if SPI setup fails.
- [x] Bound the SPI pending transaction list with a static pool. Reuse a slot
      after the driver completes its transaction. SPI transfers retry up to 3
      times; a timed-out descriptor stays reserved until the driver returns it.
- [x] Change PWM and GPIO driver start-up checks to log and disable the output
      on failure where the hardware permits it.
- [x] Review the TM1637 and MCP23017 interrupt paths for asserts that depend on
      live hardware state.

### 1.4 NVS

- [x] Keep asserts for NVS only at initial flash setup, or return an error from
      `Orchestrator::InitializeServices` instead.
- [x] Change `NvsSettings` and `NvsApplicationsInfo` to log failed reads and
      writes. Use defaults when a read fails.
- [x] Keep NVS writes for changes only. Do not commit on every task loop.
- [x] Check the free NVS space and report it in diagnostics if available.

Done when: a test board with the LCD or MCP23017 unplugged at boot does not
boot-loop, and unplugging an I2C device during a run causes an error log but no
restart.

## Phase 2: Watchdog policy

Purpose: use watchdogs to detect a real hang, not to turn one slow transfer
into a restart.

### 2.1 Software watchdog

- [x] Add a consecutive miss counter per task.
- [x] On the first miss, log an Error and keep running.
- [x] On the next miss, try to recover the related service or bus.
- [x] Restart only after 3 consecutive misses. Record the task that caused it.
- [x] Raise the LED task limit from 200 ms to 500 ms. Keep the other limits,
      or set them to 2 seconds after measurement.
- [x] Make sure the watchdog check still runs when a low-priority task is busy.

### 2.2 ESP-IDF task watchdog

- [x] Add explicit settings to `sdkconfig.defaults`:
      task watchdog enabled, timeout of 10 seconds, idle task monitoring on
      both cores, panic print and reboot.
- [ ] Confirm the console shows the task name and backtrace on a watchdog
      reset during development.
- [x] Decide whether critical tasks subscribe to the task watchdog. Decision:
      keep idle task monitoring only; each task uses the software watchdog.
- [ ] Keep the brownout detector enabled. Check the reset reason after each
      power test.

Done when: a forced delay in one task does not restart the board on the first
miss, and a real stuck loop still restarts the board and reports the cause.

## Phase 3: Task stacks

Purpose: remove stack overflow as a crash cause.

- [x] Raise the 4096 byte tasks to 6144 or 8192 bytes as a first step:
      Diagnostics, I2C, LED strips, Passive buzzer and Seven segments displays.
- [x] Keep the 8192 byte SPI task and the 16384 byte Applications task.
- [ ] Check `stackTotal` and the `K` stack data after 24 hours of use.
- [ ] Keep at least 25% free stack on every task in normal use and after a
      stress run.
- [x] Review large local buffers in logging and formatting functions.
- [x] Consider the existing frame size warning from the tools document as a
      compile check for new code. Decision: keep it as a review rule for new
      code; it cannot be enabled globally while `DiagnosticsQueue::Message`
      (280 bytes) and large preset operations need larger frames.

Done when: every task has at least 25% free stack after the soak test and no
stack overflow reset occurs.

## Phase 4: Dynamic memory

Purpose: stop heap fragmentation and allocation failure from causing restarts.

- [x] Replace the shared log buffer with a local stack buffer or a fixed
      per-call buffer.
- [x] Replace LCD line `std::string` storage with fixed character arrays, or
      reserve the buffers once at start-up.
- [x] Remove `new` and vector growth from each SPI transaction. Use a fixed
      pool or preallocated transaction buffers.
- [x] Replace the per-panel RMT symbol buffers with the RMT bytes encoder,
      so LED frames do not store a full RMT symbol array in the heap.
- [x] Replace `_lastApplicationName` in `WatchDog` with a fixed character array.
- [x] Keep NVS string reads for start-up or user changes only.
- [x] Check all failure paths free their memory. Add a limit to pending SPI
      transactions and diagnostic log entries.
- [x] Log `heapFree`, `heapMinFree` and `largestFreeBlock`.
- [ ] Check that the largest free block stays larger than the largest normal
      allocation during a 24 hour run.

Done when: a 24 hour run shows stable free heap and no downward trend in the
largest free block.

## Phase 5: Shared state and interrupts

Purpose: remove data races between tasks and the interrupt handler.

- [x] Make logging safe from several tasks. Either use a local buffer per log
      call or protect the shared buffer with a mutex.
- [x] Remove the shared `_indentation` counter, or make it safe. It is not
      needed for task logs if each task logs its own entry and exit.
- [x] Check that `OutputBuffer` does not use a null diagnostics writer. Log to
      the console before the diagnostics task is ready, or skip the message.
- [x] Replace the shared `volatile bool` MCP23017 interrupt flag with a task
      notification or an atomic type, or protect it with a critical section.
- [x] Check that each domain model has one owning task. The LCD and MCP23017
      models must only be changed on the I2C task. If a model is shared, add a
      queue or a lock.

Done when: the logging stress test has no corrupt lines and the input path is
still responsive with both players active.

## Phase 6: Hardware and installation

Purpose: remove the physical causes of resets and bus errors.

- [ ] Power the LED strips and matrices from a separate 5 V supply with enough
      current. Keep a common ground with the ESP32.
- [ ] Check the power budget with all LEDs at full brightness. Add bulk
      capacitance at the LED supply entry.
- [ ] Keep I2C wires short. Use 4.7 kOhm pull-ups if they are not on the
      modules. Keep the bus at 100 kHz.
- [ ] Use a level shifter where a device or signal needs 5 V tolerance.
- [ ] Do not hot-plug I2C devices or the LED power while the board runs,
      except during the recovery test.
- [ ] Do not remove power during an NVS commit or a settings write. Keep writes
      to changed settings only.
- [ ] Check the fuses and wire size on the LED supply.

Done when: the board survives a full brightness test and a long run with no
brownout reset.

## Phase 7: Test and release gate

Purpose: prove the result and keep it proven.

- [x] Add or extend host unit tests for each new error return path. Test I2C
      timeout, missing device, RMT timeout and NVS read/write failure with
      mocks.
- [x] Keep asserts tested for programmer errors.
- [x] Build the ESP32-S3 firmware with the GitHub workflow. Run the host unit
      tests. (Passed in PR #131.)
- [ ] Run a 24 hour soak test with the diagnostic monitor. Then run a 72 hour
      test before calling the firmware reliable.
- [ ] Run the recovery tests:
      - Boot without the LCD.
      - Boot without the MCP23017.
      - Unplug the MCP23017 during a menu or game.
      - Fill the UART link with monitor traffic and check the tasks.
      - Turn all LEDs to full brightness.
- [ ] Check that every reset reason is PowerOn or External. Any Panic,
      Watchdog or Brownout reset is a failure.
- [ ] Save the diagnostics stream and a short test report with the firmware
      commit.
- [x] Update `Rtos.md`, `Diagnostics.md` and `Tools.md` if the task limits,
      watchdog settings or test steps change.

Done when: the recovery tests pass and the 72 hour soak test has no unexpected
reset.

## Bare-board boot test

Use the build flags in `main/M00_System/BuildFlags.hpp` to test the framework
without optional modules. All tasks still start and send watchdog heartbeats.

| Flag | Effect |
| ---- | ------ |
| `FRAXIS_BARE_BOARD_BOOT` | Sets every flag below to disabled. |
| `FRAXIS_DISABLE_LCD2004` | Skip LCD2004 init, updates and retries. |
| `FRAXIS_DISABLE_MCP23017` | Skip MCP23017 init, reads, writes, interrupts and retries. |
| `FRAXIS_DISABLE_DS3231` | Skip DS3231 reads and writes. |
| `FRAXIS_DISABLE_LED_STRIPS` | Skip RMT init and LED strip transmits. |
| `FRAXIS_DISABLE_TM1637` | Skip TM1637 init, updates and retries. |
| `FRAXIS_DISABLE_PASSIVE_BUZZER` | Skip PWM init and buzzer output. |
| `FRAXIS_DISABLE_MICRO_SD_CARD` | Skip SPI init and SD card mount. |
| `FRAXIS_DISABLE_HARDWARE_RETRIES` | Try each transfer once and skip bus recovery and re-init retries. |

Set a flag to ON/1 or OFF/0 as a CMake cache value. Each `FRAXIS_DISABLE_*`
flag defaults to the value of `FRAXIS_BARE_BOARD_BOOT`.

Build a bare-board image:

    idf.py -DFRAXIS_BARE_BOARD_BOOT=ON build

Enable one module again during bring-up:

    idf.py -DFRAXIS_BARE_BOARD_BOOT=ON -DFRAXIS_DISABLE_LCD2004=OFF build

Add modules one by one in this order. At each step, enable only that one
module and check it before you go to the next step.

1. Bare board: start with `FRAXIS_BARE_BOARD_BOOT=ON` and all modules off.
   Check the boot facts, memory data and heartbeats on the diagnostics stream.
2. LCD2004: set `FRAXIS_DISABLE_LCD2004=OFF`. Check that the menu shows.
3. MCP23017: set `FRAXIS_DISABLE_MCP23017=OFF`. Check joystick and button
   inputs. Set `FRAXIS_DISABLE_HARDWARE_RETRIES=OFF` for I2C tests.
4. DS3231: set `FRAXIS_DISABLE_DS3231=OFF`. Check the time and date.
5. Micro SD card: set `FRAXIS_DISABLE_MICRO_SD_CARD=OFF`. Check the mount and
   file access.
6. TM1637 displays: set `FRAXIS_DISABLE_TM1637=OFF`. Check each display.
7. Passive buzzer: set `FRAXIS_DISABLE_PASSIVE_BUZZER=OFF`. Check the sound.
8. LED strips and matrices: set `FRAXIS_DISABLE_LED_STRIPS=OFF`. Strips and
   matrices share this flag. Test one at a time. Use a separate 5 V supply
   with enough current.

Keep the same code for every step. Only change the build flags.

## Order of work

1. Phase 1: make I2C, RMT, SPI and NVS errors recoverable. This is the largest
   reduction in restart risk.
2. Phase 2: change the watchdog policy and configure the ESP-IDF watchdog.
3. Phase 3: raise the task stacks and check them.
4. Phase 4 and Phase 5: remove heap growth and fix shared state.
5. Phase 6: fix power and wiring.
6. Phase 7: run the recovery tests and the soak tests.

## See also

- [RTOS](Rtos.md)
- [Diagnostics](Diagnostics.md)
- [SRAM usage](SramUsage.md)
- [TOOLS (CODE ANALYZERS & METRICS)](../../4%20ProjectAdministration/Tools.md)
