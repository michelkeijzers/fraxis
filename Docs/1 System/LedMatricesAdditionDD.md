# ADDING TWO 16x16 LED MATRICES DD

## Goal

Add two 16x16 WS2812B LED matrices to the 5x72 LED strips: one matrix for player 1 and one matrix for player 2.

## Background

- The 5x72 LED strips stay in use. The two 16x16 matrices are added to them.
- Total LEDs: 360 (5x72) + 256 (matrix player 1) + 256 (matrix player 2) = 872.
- The code today drives one chain of 360 LEDs on `PIN_WS2812_DATA` (GPIO 18), with one RMT channel and one current limit of 5000 mA in total.
- The pin selection is already defined in `Docs/2 Hardware/CorePcb/MicroController/PinSelection.md` and routed on the core board PCB (`led_strips.kicad_sch`). It already has three data signals and three edge pads: CP (5x72 strips), P1 (matrix player 1) and P2 (matrix player 2).
- `16x16LedMatrix/Connections.md` says the matrix mounts upside down with the IN pin at the bottom left.
- `TopView.md` puts matrix player 1 on the left and matrix player 2 on the right of the top panel.

## Decision

### 1. Pixel map per panel

Each panel has its own coordinate system and its own index map. The panel coordinates are:

- x = 0..15 from left to right.
- y = 0..15 from bottom to top.
- (0, 0) is the bottom left LED. This is the same origin as the 5x72 strips.
- (15, 15) is the top right LED.

LED 0 of a panel is at (0, 0) of that panel. The first test pattern must confirm the real panel order. Most WS2812B 16x16 panels use one of these two orders:

- **Serpentine rows (zigzag).** Row y = 0 runs left to right. Row y = 1 runs right to left. This repeats for each row:

  `index = y * 16 + ((y % 2 == 0) ? x : (15 - x))`

- **Straight rows.** Each row runs left to right:

  `index = y * 16 + x`

Use serpentine rows for all three panels. This matches the 5x72 zigzag map. If the test pattern shows straight rows for a matrix, change only the matrix index function.

The 5x72 pixel map does not change.

### 2. Two data pins and two RMT channels

Each panel gets its own data pin, RMT channel, encoder and symbol buffer. No panel shares a data line with another panel. In total the design uses 3 data pins and 3 RMT TX channels:

The pins come from `PinSelection.md`. That document is the source. The code is behind it and must follow it. No pin is free to choose.

| Panel | Signal | ESP32 pin | GPIO | RMT TX channel | LEDs |
| -- | -- | --: | --: | --: | --: |
| 5x72 strips | `LED_STRIP_DATA_CP_3V3` | 35 | GPIO38 | 1 | 360 |
| 16x16 player 1 | `LED_STRIP_DATA_P1_3V3` | 27 | GPIO21 | 2 | 256 |
| 16x16 player 2 | `LED_STRIP_DATA_P2_3V3` | 20 | GPIO14 | 3 | 256 |

- `DeviceSettings.hpp` must use these pins: GPIO38 for the strips, GPIO21 for matrix player 1 and GPIO14 for matrix player 2. Today `PIN_WS2812_DATA` is GPIO 18, so this constant must change.
- Each data pin goes through its own 74AHCT125 level shifter channel (3V3 to 5V) and a series resistor (330 to 470 ohm). The schematic already routes CP, P1 and P2.
- The ESP32-S3 has 4 RMT TX channels. The design uses 3 (strips, matrix 1, matrix 2). One channel is free.
- Each panel needs one `Ws28xxDeviceModel` (360 LEDs for the strips, 256 LEDs for each matrix), one `Ws2812Rmt`, one `Ws28xxDeviceDriver` and one `Ws28xxTaskDeviceDriversDelegate` path. The RMT service must hold a channel and encoder per panel (3 in total), not one in total.

### 3. Per-matrix current limits

Each panel limits its own current. The software cap for all panels stays at 5000 mA:

| Panel | LEDs | Limit | Basis |
| -- | --: | --: | -- |
| 5x72 strips | 360 | 2000 mA | ~6 mA per LED at 10% brightness |
| 16x16 player 1 | 256 | 1500 mA | ~6 mA per LED at 10% brightness |
| 16x16 player 2 | 256 | 1500 mA | ~6 mA per LED at 10% brightness |
| Total | 872 | 5000 mA | Matches the fuse and power adapter budget |

The current limit is a parameter of each device model. The gamma and current limiter (`GrbBufferFiller`) then runs per panel and does not know about the other panels.

If one panel is used alone and the players are not blinded, its limit can be raised by software for that application.

## Consequences

- The Pixel and FrameReady messages carry a panel ID (`ELedPanelId`: strips, matrix player 1, matrix player 2). Brightness applies to all panels.
- One full frame is 872 pixel messages plus 3 FrameReady messages. This fits the queue of 1000, but only one frame fits. Increase the queue length or use one queue per panel.
- SRAM use grows: the RMT symbol buffer is 256 x 24 + 1 = 6145 symbols (~24.6 KB) per matrix, so ~49 KB more than today. Check the free heap.
- The shared simulator (M72) keeps the 5x72 drawing and adds two 16x16 matrix drawings, one per player. Both simulator backends (M70 and M71) show them.
- The application send API (`Send::Pixel`, `Send::FrameReady`) has a panel ID parameter.
- The hardware power budget does not change: 5.232 A at 10% brightness for all LEDs, as written in `CurrentConsumptionDD.md`.
