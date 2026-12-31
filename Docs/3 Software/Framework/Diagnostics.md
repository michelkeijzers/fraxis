Monitor24

Every message has

* time stamp
* source layer
* type: info, debug, warning, error, diagnostics

System 1

* Initial
  - reset reasonv
  - uptime
  - firmware version
  - hardware version
  - chip revision
  - cpu frequency
    Tasks, per task
* fixed:
  - name
  - priority
  - core
  - stack memory
* last watchdog timestamp
* # watchdog messages sent
* task state
* stack memory used
* calculated
  - per message type:
    - type
    - amoun
    - per second
  - max watchdog interval index
  - max watchdog interval time
  - stack memory used max
  - stack memory used percentage
  - stack memory used max percentage
  - warning when >90%
    queues
* queue Name
* message name
* filled
* fixed:
  - capacity
* calculated:
  - per message type:
    - type
    - amount total
    - amount rejected, warning
    - amount dropped, warning
    - per second
  - filled max
  - filled percentage
  - filled max percentage
  - warning when >90%

Memory

* heap free
* largest free block
* interne ram
* externe ram
* calculated:
  - free heap min
  - free heap percentage
  - free heap min percentage
  - warning when <10%
  - largest free block min

Application

* active application
* State
* calculated
  -time in state

## PC link

The diagnostics output goes to the PC on UART0 (GPIO43 TX, GPIO44 RX) through the dev board USB-UART bridge at 921600 baud. One USB cable on this port carries two kinds of data: the ESP-IDF console text (stdout and ESP_LOG) and the diagnostics messages. `sdkconfig.defaults` keeps the console on UART0 (`CONFIG_ESP_CONSOLE_UART_DEFAULT=y`) and sets the console rate to 921600 baud (`CONFIG_ESP_CONSOLE_UART_BAUDRATE=921600`), the same rate as the UART driver. The ROM bootloader still prints a few lines on UART0 at reset.

Each diagnostics message is one printable text line. Console text and diagnostics lines can share the port and stay readable in a terminal:

```
#<type>|<context>|<timeMs>|<fields>*<CRC>\n
```

- `<type>` is one letter: `T` text (whole text or first part), `U` text continued, `K` stack data, `M` memory data, `Q` queue data, `S` application status, `Y` info (system or task).
- `<context>` is the short name of the source: `SYS`, `WIN`, `APP`, `DIAG`, `I2C`, `LED`, `BUZ`, `SEG`, `SPI` or `I2S`. Memory data and system info use `SYS`. Application status uses `APP`. Task info uses the short task name.
- `<timeMs>` is decimal milliseconds since boot.
- `*<CRC>` is `*` plus 2 uppercase hex digits: CRC-8, polynomial 0x07, start value 0x00, over all bytes from `#` up to before `*`.
- The line ends with `\n`. All bytes are printable ASCII.

| Type | Name | Fields after `<context>|<timeMs>|` |
| --- | --- | --- |
| `T` | Text (whole text or first part) | level, totalLength, text part (0 to 64 characters) |
| `U` | Text, continued | next 1 to 64 characters |
| `K` | Stack data | freeBytes |
| `M` | Memory data | heapFree, heapMinFree, largestFreeBlock |
| `Q` | Queue data | queueName, filled, capacity, dropped |
| `S` | Application status | appName, state, timeInStateMs |
| `Y` | Info (system or task) | key=value |

Rules:

- The level is one letter: `D` debug, `I` info, `W` warning, `E` error, `C` critical.
- Text up to 64 characters goes in one `T` line. Longer text (up to 254 characters) goes in one `T` line with the total length and the first 64 characters, then in `U` lines with the next 1 to 64 characters. The text is complete when the parser has totalLength characters.
- The queue keeps the full log text (up to 254 characters) as binary data. The split into `T` and `U` lines happens only on the PC link.
- Non-printable characters in text and values become `.`.
- Parser: keep a line only if it starts with `#`, has a known type letter, the right field count and a valid CRC. Ignore console text.
- To ask for the boot facts again, send `#Y` followed by `\n` from the PC. The firmware first drains the queue, then sends the system facts and the registered task facts again. Other input lines are ignored.
- Full layout, examples and CRC values: [Diagnostics Messages](DiagnosticsMessages.md).

Example lines:

```
#T|DIAG|1234|E|25|I2cTask heartbeat timeout*07
#K|I2C|1234|1536*F8
#M|SYS|1234|123456|98765|65536*21
```

To use a terminal (for the console text) and a parser program at the same time, split the COM port with com0com and hub4com: one real COM port, two virtual COM ports.

## See also

- [RTOS](Rtos.md)
- [UART PROTOCOL](UartProtocol.md)
- [DIAGNOSTICS MESSAGES](DiagnosticsMessages.md)
- [PC TO ESP32 USB CONNECTION](../../2%20Hardware/Enclosure/PcToEsp32UsbConnectionDD.md)
- [AUTORUN (MANUAL)](../Applications/Utilities/AutoRun.md)
