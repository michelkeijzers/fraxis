# SRAM usage

This page gives a static RAM estimate for the ESP32-S3 firmware. The numbers
come from the ESP-IDF 5.4.1 `idf.py size` report of 2 January 2027 and from the
source code. They are estimates, not measurements on a board. The firmware
diagnostics already send `heapFree`, `heapMinFree`, `largestFreeBlock` and the
free stack bytes of each task. Use those values to confirm the estimate.

## Flash and static RAM from the build

| Memory type | Used [bytes] | Total [bytes] | Note |
| ----------- | ------------ | ------------- | ---- |
| Flash Code `.text` | 382,042 | 8,388,576 | App code in flash |
| Flash Data `.rodata` + `.appdesc` | 108,916 | 33,554,400 | Constants and app description |
| DIRAM | 101,448 | 341,760 | 64,075 code, 22,192 `.bss`, 15,000 `.data` |
| IRAM | 16,383 | 16,384 | Full |
| RTC FAST | 308 | 8,192 | Not used as normal heap |

The app binary is 586,444 bytes (`0x8f340`). The 1 MB app partition has 44%
free.

## Usable heap

The size report shows 240,312 bytes DIRAM remaining. That is not the full heap.
On the ESP32-S3, ESP-IDF also adds the remaining D/IRAM region above the
size-report window and the 32 KB SRAM2 DRAM segment to the heap. With the
current default cache settings this gives about:

| Heap source | Bytes |
| ----------- | ----- |
| DIRAM remaining in the size report | 240,312 |
| Other D/IRAM added to the heap | ~84,224 |
| SRAM2 DRAM segment (32 KB data cache) | 32,768 |
| **Total heap at link time** | **~357,304** |

Before ESP-IDF startup allocations that is about 330-357 KB of heap. The IRAM
leftover (1 byte) and RTC FAST remain are not normal malloc memory. PSRAM, Wi-Fi
and Bluetooth are not enabled.

## Runtime estimate after this change

| Item | Bytes | Note |
| ---- | ----- | ---- |
| Custom task stacks | 65,536 | Applications 16,384; other six tasks 8,192 each |
| Task control blocks | ~1,600 | Seven custom tasks |
| Queues | ~33,700 | 32,927 storage plus queue overhead |
| LED RGB and GRB buffers | 5,232 | 872 LEDs x 3 bytes, model and driver copy |
| RMT symbol buffers | 0 | Was 83,724 for the three panels |
| Highscores and presets repository | ~27,500 | Four apps x 8 presets plus two 3,116-byte file buffers |
| Application arena, apps and manager | ~7,500 | 4,096-byte arena plus Pong, ColorPatterns, AutoRun and inputs |
| Other firmware objects | ~12,000-18,000 | Contexts, models, drivers, states and services |
| UART ring buffers | 8,192 | 4,096 RX and 4,096 TX |
| ESP-IDF system tasks and stacks | ~15,000 | Idle, timer, esp_timer, event loop and IPC tasks |
| ESP-IDF drivers, NVS, SPI, SD/FATFS and heap overhead | ~8,000-15,000 | Estimate |
| **Total runtime estimate** | **~184,000-200,000** | |

This leaves roughly **150-175 KB free heap after boot** (estimate). Before the
RMT change, the extra 83,724 bytes of symbol buffers reduced that to roughly
65-90 KB. The main task stack (3,584 bytes) is in use during startup and is
freed when `app_main` returns. The largest normal allocation is now the
Highscores repository (about 27.5 KB); the Diagnostics queue is 17,920 bytes
(64 messages x 280 bytes).

### Queue storage breakdown

| Queue | Length | Item [bytes] | Bytes |
| ----- | ------ | ------------ | ----- |
| Diagnostics | 64 | 280 | 17,920 |
| LED strips | 1000 | 7 | 7,000 |
| I2C output | 100 | 23 | 2,300 |
| SPI input | 4 | 518 | 2,072 |
| SPI output | 4 | 560 | 2,240 |
| Seven segments displays | 100 | 12 | 1,200 |
| I2C input | 25 | 3 | 75 |
| Passive buzzer | 10 | 12 | 120 |

I2S queues are defined in messages but no I2S task or queue is built.

## Task stacks

| Task | Stack [bytes] | Core |
| ---- | ------------- | ---- |
| Applications | 16,384 | 1 |
| Diagnostics | 8,192 | 1 |
| I2C | 8,192 | 1 |
| LED strips | 8,192 | 1 |
| Passive buzzer | 8,192 | 1 |
| Seven segments displays | 8,192 | 1 |
| SPI | 8,192 | 1 |
| **Total** | **65,536** | |

ESP-IDF system tasks add about 13.5 KB of stacks: two idle tasks (1,536 each),
timer task (2,048), esp_timer task (3,584), event task (2,304) and two IPC
tasks (1,280 each on ESP32-S3). The main task (3,584) runs startup and is
deleted when `app_main` returns.

## Large local variables

These frames were measured on the host build with `-Os`. On the ESP32-S3 the
frames are about the same size or smaller because pointers are 4 bytes.

| Function | Frame [bytes] | Note |
| -------- | ------------- | ---- |
| `Presets::MergeFixedPresets` | ~1,248 | Was ~6,480; now merges in place with small fixed buffers |
| `DiagnosticsQueueWriter` / `Reader` send functions | 288-304 | Local `DiagnosticsQueue::Message` of 280 bytes |
| `Assert` error paths | up to ~416 | Only on a failed assert |
| `Log` calls | 255 | Local text buffer per log call |
| `SettingsSchemas` | ~336 | Static schema construction |
| `ApplicationFileSerializer` | no frame > 256 | Preset temporaries removed |
| `Presets::ClearPresets` / `Delete` | no frame > 256 | Was 816; uses `Clear()` in place |

`MergeFixedPresets` still has a fixed array of eight fixed entries (about 1.2 KB)
to keep loaded highscores while the fixed presets are rebuilt.

## Heap gaps and mitigation

There is a risk of heap gaps when large persistent blocks and small runtime
allocations are mixed. Before this change, the three RMT symbol buffers
(24,580, 24,580 and 34,564 bytes) were large persistent blocks in the middle of
the heap. Runtime code allocates and frees small blocks, for example NVS strings,
SD card path strings, I2C command links and FATFS buffers. Each free and new
allocation can split a free block.

The main mitigation is now in place: `Ws2812Rmt` uses the ESP-IDF RMT bytes
encoder instead of building a symbol array for all LEDs. The encoder turns the
GRB bytes into RMT symbols in hardware. This removes 83,724 bytes of persistent
heap and removes the largest per-frame buffer.

Other rules and fixes:

- Allocate long-lived buffers once at startup. Do not add heap allocation to a
  task loop, a frame path or an error recovery path.
- Keep LCD lines reserved at startup (20 characters per line) and keep the
  application file buffers fixed. Do not use `std::string` for per-frame text.
- Keep NVS string reads at startup or for user changes only.
- Use bounded queues. Keep the LED queue at 1000 entries (872 pixels and 3
  frame-ready messages per frame) and the Diagnostics queue at 64 entries.
- Check `heapFree`, `heapMinFree` and `largestFreeBlock` on the board. Keep
  `largestFreeBlock` larger than the largest normal allocation (about 28 KB).
- Check the stack high-water mark of every task before changing a stack size.
  Keep at least 25% free stack. Do not lower the 16 KB Applications stack or an
  8 KB task stack without board measurements.
- If more heap is needed, add PSRAM or reduce a buffer with a proven worst case.
  Enabling Wi-Fi or Bluetooth needs a new RAM budget; both need much more RAM.

## See also

- [RTOS](Rtos.md)
- [MEMORY ARENA](MemoryArena.md)
- [Modules](Modules.md)
- [TOOLS (CODE ANALYZERS & METRICS)](../../4%20ProjectAdministration/Tools.md)
