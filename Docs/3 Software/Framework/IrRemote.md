# IR REMOTE CONTROL (38 KHz)

## Hardware

Used: VSS1338B

## Software design

Separate task.

## Remote Control

From AliExpress, 3 pack remote control.

### Keys

| Region | Key | |
| -- | ----| ----- |
| Top | Power | |
| Top | Zoom | |
| Top | Color | |
| Top | Setup | |
| Top | Connectivity | |
| Numerical | 0 | |
| Numerical | 1 | |
| Numerical | 2 | |
| Numerical | 3 | |
| Numerical | 4 | |
| Numerical | 5 | |
| Numerical | 6 | |
| Numerical | 7 | |
| Numerical | 8 | |
| Numerical | 9 | |
| Numerical | List | |
| Numerical | ThreeDots | |
| Center | VolumeDown | | 
| Center | VolumeUp | | 
| Center | Fav | | 
| Center | Guide | | 
| Center | Mute | | 
| Center | ChPageDown | | 
| Center | ChPageUp | | 
| Navigation | Netflix | |
| Navigation | Home | |
| Navigation | Video | |
| Navigation | Back | |
| Navigation | Exit | |
| Navigation | Info | |
| Navigation | SAP | |
| Navigation | CursorUp | |
| Navigation | CursorRight | |
| Navigation | CursorDown | |
| Navigation | CursorLeft  | |
| Navigation | Select | |
| Time | Movies| |
| Time | REC | |
| Time | Stop | |
| Time | Rewind  | |
| Time | Play | |
| Time | Pause | |
| Time | FastForward | |
| Colors | Red | |
| Colors | Green | |
| Colors | Yellow  | |
| Colors | Blue | |

## Feasibility analysis

Status: analysis only. No IR code exists yet.

The numbers below come from the source code, the schematic netlist and the ESP-IDF v5.4.1 RMT driver. They were not measured on hardware.

### 1. Free ESP32 pins

There is no free exposed GPIO on the main ESP32-S3.

- [PinSelection.md](../../2%20Hardware/CorePcb/MicroController/PinSelection.md) assigns all 37 usable exposed GPIOs.
- The other pins are USB D-/D+ (GPIO19/20), UART0 to the USB-UART bridge (GPIO43/44), and flash/PSRAM (GPIO26-37).
- UART1 is on GPIO47 (TX) and GPIO48 (RX). They go to edge pads J49 and J48 through 150 ohm series resistors. This is the link to the Sub ESP. The firmware does not initialize UART1 yet, so these pins are reserved but not active. UART0 on GPIO43/44 is initialized for the PC diagnostics link.
- If UART1 is not needed, GPIO48 at J48 can be used for the VSS1338B output.
- [EspUartService.cpp](../../../main/M80_Services/UartService/EspUartService.cpp) takes the UART port and the TX/RX pins as parameters. [DeviceSettings](../../../main/M00_System/DeviceSettings.hpp) assigns UART0 (GPIO43/44) to the PC link through the dev board USB-UART bridge and UART1 (GPIO47/48) to the Sub ESP link.

### 2. CPU performance

The VSS1338B removes the 38 kHz carrier and outputs a digital, active-low signal. The ESP32 does not sample at 38 kHz.

The RMT peripheral captures the pulse lengths in hardware. A normal NEC frame is about 34 symbols, so there is one interrupt per frame. CPU load is very low.

[RmtService](../../../main/M80_Services/RmtService/IRmtService.hpp) is TX-only today. IR receive needs RX channel support: create an RX channel, receive into a buffer, handle the done callback, and restart receive. The task must block on a queue or notification, not poll.

On the ESP32-S3, RX and TX are separate: 4 RX channels and 4 TX channels, each with four 48-symbol memory blocks. IR receive does not use the LED strip TX channels or their memory.

### 3. SRAM usage

A local IR receiver costs about 5-7 KB:

- 4 KB task stack, plus about 1 KB for the task and driver.
- 64-symbol receive buffer = 256 bytes.
- Key table and event queue, under 1 KB.

The current firmware uses more SRAM than [SramUsage.md](SramUsage.md) lists. After the diagnostics queue change:

| Item | Approximate size |
| --- | ---: |
| RTOS queues | 93 KB |
| Task stacks | 40 KB |
| WS2812 RMT symbol buffers (872 LEDs x 24 x 4 bytes) | 82 KB |
| Application arena | 4 KB |
| **Total before IDF and drivers** | **~222 KB** |

[DiagnosticsQueue](../../../main/M30_Messages/Diagnostics/DiagnosticsQueue.hpp) is 280 bytes x 64 entries = 18 KB. The SPI queues add about 65 KB.

This should fit in the 512 KB internal SRAM of the ESP32-S3. Check the build memory report and `esp_get_free_heap_size()` on the board before adding more tasks.

### 4. Other points

- **RMT TX block size (fixed):** [EspRmtService.cpp](../../../main/M80_Services/RmtService/EspRmtService.cpp) now uses `SOC_RMT_MEM_WORDS_PER_CHANNEL` for `mem_block_symbols`. On the S3 this is 48 symbols, so each TX channel reserves one block. All three LED panels can create a channel, and the fourth TX block stays free.
- **IR transmit:** sending IR instead of receiving it needs a TX channel with 38 kHz carrier modulation. IR receive does not.
- **Supply and noise:** power the VSS1338B from 3.3 V so its output cannot exceed 3.3 V. Add 100 nF close to the sensor. An external 10 kohm pull-up is optional. Keep the sensor and wires away from the LED strip data lines. The 150 ohm series resistor on J48 is fine.
- **Protocol:** 38 kHz is only the carrier. The remote can use NEC, RC5, RC6, Samsung or non-standard timing. Capture raw timings with RMT first. A 48-symbol buffer fits NEC, but not every protocol. Use two blocks (96 symbols) for margin. Validate the frame and handle repeat codes.

## Option: second ESP32 on UART

Status: proposed. Not decided and not implemented.

A second ESP32 on a sub PCB inside the same enclosure can handle the IR receiver and the four HC-SR04 sensors. The main ESP32 then only needs the UART link. No extra enclosure is needed.

### Pins on the second ESP32

HC-SR04 currently uses 6 main pins, not 8:

| Function | Main GPIO |
| --- | --- |
| HC_SR04_TRIGGER_LEFT | GPIO1 |
| HC_SR04_TRIGGER_RIGHT | GPIO2 |
| HC_SR04_ECHO_P1_LEFT | GPIO40 |
| HC_SR04_ECHO_P1_RIGHT | GPIO41 |
| HC_SR04_ECHO_P2_LEFT | GPIO45 |
| HC_SR04_ECHO_P2_RIGHT | GPIO5 |

The left sensors share one trigger and the right sensors share one trigger. This matches the diagonal trigger order in [TriggerOrderDD.md](../HardwareModules/HC-SR04/TriggerOrderDD.md).

The second ESP32 needs 9 GPIOs:

- 2 trigger outputs.
- 4 echo inputs.
- 1 IR receiver input.
- 2 UART pins (TX and RX).

An ESP32-S3 module is the safe choice and uses the same toolchain as the main board. A smaller ESP32-C3 may fit, but leaves little room for USB, boot and strapping pins.

Moving HC-SR04 to the second ESP32 frees these 6 pins on the main ESP32. The UART link uses GPIO47/48, which are already reserved for UART1.

### Wiring and hardware

- Use GPIO47/48 on the main ESP32 (edge pads J49/J48) for UART1. Both boards are 3.3 V, so no level shifter is needed.
- The HC-SR04 trigger and echo lines must be rerouted from the main ESP32 to the second ESP32. This needs a new PCB revision or rework on an existing main board.
- Keep the 5 V to 3.3 V echo voltage dividers. Do not connect a 5 V echo pin directly to either ESP32. If the sensors stay connected to the main board and only a board-to-board cable goes to the sub PCB, the dividers can stay on the main board and the sub PCB receives 3.3 V echo signals.
- Power the second ESP32 from the main 3.3 V rail or from 5 V through a local regulator. Check the 3.3 V regulator current and add decoupling close to the module. Use a common ground.
- Keep the UART wires short inside the same enclosure. Add a series resistor if the boards connect through a cable.
- Keep the antenna area clear of metal, LED data wires and power wires. Provide test pads for flashing the second ESP32 while it is in the enclosure.
- Do not connect USB to both ESP32 boards at the same time.

### Software split

The second ESP32 does the timing-sensitive sensor work:

- IR receiver on an RMT RX channel. It decodes the remote protocol and sends a normalized key event. The main firmware does not need to know the remote protocol.
- HC-SR04 with two trigger outputs and four echo inputs. Use GPIO interrupts or a timer to timestamp both edges of each echo. Do not busy-wait in a loop.
- Trigger the left pair, wait at least 60 ms, then trigger the right pair. Each sensor is updated about every 120 ms (about 8 Hz). The HC-SR04 data sheet advises at least 60 ms between triggers for one sensor.
- Send distance values and key events to the main ESP32 over UART. The main ESP32 parses the frames and adds them as input events. The existing input path can feed the menu and applications in the same way as joystick and button events.

IR keys need a clear event model. A TV-style remote sends repeat frames and no key-up event. Choose either:

- Key-down on the first frame, then throttled repeat events while held, or
- Key-down and key-up events, where the sub sends key-up after a short timeout without frames.

### UART link

The existing [UART protocol](UartProtocol.md) already defines a frame with sync byte, sequence number, command ID, payload and CRC. It was designed for Main to Sub commands when the Sub renders the LED panels. For the sensor-only role, the traffic goes the other way (Sub to Main).

- Add Sub-to-Main message IDs for IR key events and HC-SR04 distance reports. Keep them separate from the Main-to-Sub generic IDs (0-31) and from Resync, or add a direction field.
- A distance report can carry the four distances and their pair order. About 8 reports per second is under 1 KB/s, so 115200 baud is enough. If the Sub later renders LED panels, keep 921600 baud as set in `DeviceSettings`.
- Use the CRC. Add a sequence number and ignore frames with a bad CRC.
- Make the main ESP32 tolerate a missing or booting sub ESP32. It must not block at startup while it waits for the sub. If no valid frame arrives for a timeout, mark the sensors as unavailable.
- The main ESP32 UART service needs a receive path and a parser. The current service only sends. It now takes the port and pins as parameters; use UART1 on GPIO47/48 for the Sub link.

### Performance and SRAM

- The second ESP32 has its own CPU and SRAM. It removes the IR receive task (about 5-7 KB) and the future HC-SR04 task and timer work from the main ESP32.
- UART parsing on the main ESP32 is light. Do not use two 4 KB UART buffers for this low-rate link; 256-512 bytes per direction is enough.
- HC-SR04 distance updates arrive about every 120 ms. UART latency for a short frame is under 1 ms at 115200 baud. This is fine for distance zones and slow gestures, but not for fast swipes.
- The main ESP32 SRAM use is now about 222 KB before IDF and drivers (see section 3). Check the build memory report on the board.
- The RMT TX block size on the main ESP32 is fixed. Each of the three LED channels reserves one block.

### Pros and cons

| Property | Comment |
| --- | --- |
| Main pin shortage | Solved. IR and HC-SR04 use the second ESP32; 6 main GPIOs become free. |
| Main CPU load | Lower. Timing-sensitive echo measurement and IR capture run on a separate CPU. |
| Main SRAM | Slightly lower than a local IR task. The main SRAM use is about 222 KB before IDF and drivers. |
| HC-SR04 timing | Easier on a dedicated ESP32 with few tasks. |
| IR protocol support | Isolated on the sub. Main only receives normalized key events. |
| Hardware | Extra PCB, extra ESP32, power and flashing access. Reroute 6 HC-SR04 signals. |
| Main board rework | Needed if the main board is already built. |
| Communication | Adds UART receive, framing and timeout handling to the main firmware. |
| Enclosure | Same enclosure, so no extra enclosure and short UART wires. |

### Recommendation

This is a good fit for a second ESP32 if an extra board is acceptable. IR receive and HC-SR04 are both low-rate inputs with timing needs. A dedicated ESP32 handles them well and frees 6 main pins.

Keep the Sub role small at first: IR receiver and HC-SR04 only, with a simple Sub-to-Main event protocol. Do not also move LED rendering to the Sub in the same step. That is a much larger change.

If the extra board is not wanted, the fallback is to use GPIO48 on the main ESP32 for IR receive and keep HC-SR04 on the main pins. Then fix the main SRAM budget first.

## See also

- [ESP32 S3 PIN SELECTIONS](../../2%20Hardware/CorePcb/MicroController/PinSelection.md)
- [RTOS](Rtos.md)
- [SRAM usage](SramUsage.md)
- [UART PROTOCOL](UartProtocol.md)
- [HC-SR04 MODULES](../HardwareModules/HC-SR04/Modules.md)
- [HC-SR04 TRIGGER ORDER DD](../HardwareModules/HC-SR04/TriggerOrderDD.md)
