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

## Split the COM port with com0com and hub4com

The PC link is one COM port on the USB-UART bridge. Windows lets only one program open a COM port at a time. To let the VS Code monitor and your own PC app read the same text at the same time, split the COM port with com0com and hub4com. This only changes the PC side. The USB cable and the firmware stay the same.

### Setup

The port numbers below are an example. Pick free numbers above COM9. Check the port number of the USB-UART bridge in Device Manager.

| Port | Used by | Purpose |
| --- | --- | --- |
| COM5 | hub4com | Real COM port of the ESP32 USB-UART bridge |
| COM10 <-> COM11 | com0com pair 1 | hub4com opens COM10; the monitor opens COM11 |
| COM12 <-> COM13 | com0com pair 2 | hub4com opens COM12; the own app opens COM13 |

Settings:

- **COM5 (ESP32):** 921600 baud, 8 data bits, no parity, 1 stop bit, no flow control.
- **com0com:** create two pairs as in the table. Keep the default settings. Turn baud rate emulation (`EmuBR`) off.
- **hub4com:** start it with this command:

  ```
  hub4com --route=All:All --baud=921600 --no-ctrl-c \\.\COM5 \\.\COM10 \\.\COM12
  ```

  `--route=All:All` sends the data from each port to all other ports. Check the option names with `hub4com --help`; they can differ per version. If you use the com0com port names (`CNCA0` and `CNCB0`), add `--use-driver=com0com`.
- **Monitor (COM11):** 921600 baud, 8N1. Set the port of the VS Code ESP-IDF extension to COM11 for the monitor.
- **Own app (COM13):** 921600 baud, 8N1. Read lines up to `\n`. Keep only lines that start with `#` and have a valid CRC. Send `#Y\n` to ask for the boot facts again.

The script [scripts/start_diagnostics_split.ps1](../../../scripts/start_diagnostics_split.ps1) creates the two com0com pairs when they do not exist and then starts hub4com with the ports and settings above. Run it from an elevated PowerShell window the first time, when the pairs must be created. Use `powershell -ExecutionPolicy Bypass -File .\scripts\start_diagnostics_split.ps1` if PowerShell blocks scripts. The parameters `-EspPort`, `-MonitorPort`, `-AppPort`, `-MonitorPairPort`, `-AppPairPort`, `-SetupcPath` and `-Hub4ComPath` change the defaults.

### Order for flashing, monitoring and the own app

1. **Flash.**
   - Close the monitor and the own app.
   - Stop hub4com (Ctrl+C in its window). COM5 must be free.
   - Set the port in VS Code to COM5.
   - Flash with `idf.py -p COM5 flash` or the Flash button of the ESP-IDF extension. Do not use `flash monitor` here; it keeps the port open.
2. **Start the splitter.**
   - Start hub4com with the command above and keep it open.
   - Opening COM5 can reset the ESP32 once. This is normal.
3. **Start the monitor.**
   - Start `idf.py -p COM11 monitor` or the Monitor button with port COM11.
   - The monitor shows console text and `#` lines.
   - If the monitor cannot reset the ESP32 through the virtual port, use `--no-reset` or a normal terminal.
4. **Start the own app.**
   - Open COM13.
   - Wait for the lines, or send `#Y\n` to get the boot facts.
   - Data written by the own app also shows in the monitor, because hub4com copies both directions. Do not type in the monitor during use.
5. **Stop.**
   - Close the own app and the monitor first. Then stop hub4com.

### Problems

- **"Access denied" or port in use:** another program holds the port. Close it, or stop hub4com before flashing.
- **No lines in the own app:** check COM13, 921600 baud and 8N1. Test first with a terminal on COM13.
- **Flashing fails:** hub4com is still running, or the monitor or own app holds a port open.
- **No boot facts after a reset:** send `#Y\n`.

com0com and hub4com are Windows tools. On other systems, use another serial port splitter.

## PC monitor core (M78)

The PC monitor core is in `main/M78_DiagnosticsMonitor` and is pure C++, so it runs in the host unit tests.

- `DiagnosticsLineParser` checks the line prefix, type letter, context length (3 or 4 characters), CRC and field count. Lines without `#` are console text. Lines that start with `#` but fail the check are counted as invalid and do not change the model.
- `DiagnosticsModel` reads bytes with `Feed`, splits on `\n` and handles `T`, `U`, `K`, `M`, `Q`, `S` and `Y` lines. It keeps the system facts, task facts, current values and bounded histories for graphs.
- `T` and `U` lines become one log entry when the text is complete. Console text between the parts does not drop an open text. Another valid diagnostics line drops it.
- Stack usage is `(stackTotal - freeBytes) / stackTotal`. The `K` line sends the lowest free stack since boot, so the graph shows the worst case. Queue fill is `filled / capacity`. Heap data is kept in bytes. A heap percentage is calculated when the system fact `heapTotal` is present.
- Default warnings: stack usage at or above 80%, queue fill at or above 80%, and free heap below 10% of `heapTotal`. Default errors: stack free bytes 0 or stack usage 100%, queue full or fill 100% or dropped messages, heap free 0, and log entries with level error or critical. The warning and error values are all in `Thresholds`. An alert is added when a level changes to warning or error.
- A reset clears system facts, tasks, queues, memory, application data and histories. It is detected when the device time drops more than 1000 ms. Logs and alerts stay. A resend of `Y` facts with a current time keeps the histories.
- Thresholds, history length and the maximum number of log and alert entries can be set when the model is created. `GetThresholds` returns the thresholds that the model uses.

The parser and model have host unit tests in `UnitTests/M78_DiagnosticsMonitor`.

## PC monitor application

The first PC monitor application is the Win32/GDI project `Simulator/DiagnosticsMonitor/DiagnosticsMonitor.vcxproj` in `Simulator/Simulator.slnx`. Build and start the `DiagnosticsMonitor` project from Visual Studio.

- Enter a COM port name, for example `COM5` or the own-app virtual port from the splitter example (`COM13`), and click **Connect**. The app opens the port with 921600 baud, 8 data bits, no parity, 1 stop bit and no flow control. DTR and RTS are off.
- A background thread reads bytes from the port. The window timer (10 Hz) feeds the bytes to `DiagnosticsModel` and draws the latest values from a memory bitmap.
- The window shows system facts, tasks, queues, memory, the active application, alerts and log entries. Log and alert lists show the newest entries first. Warning and error values use an orange or red color.
- When a connection is opened, the app sends `#Y` followed by a newline to ask for the boot facts again. This also works when the ESP32 already runs. Use the **Send #Y** button to ask again. After a detected device reset, the app sends `#Y` again automatically. Without boot facts, stack percentages, queue capacities and heap percentage show `--` or `n/a`. Without the system fact `heapTotal`, heap usage shows `n/a` and heap values stay in bytes.
- Three line graphs show the latest histories over time in the right column: stack usage per task, queue fill per queue, and heap usage (or free heap bytes without the `heapTotal` fact). All series of one metric share one time axis. A legend under each graph lists every task or queue with its latest value and a coloured marker. The line is blue below the warning level, orange from the warning level and red from the error level. Dotted lines mark the warning and error levels from `GetThresholds`.
- The Windows test project `Simulator/DiagnosticsMonitorTest/DiagnosticsMonitorTest.vcxproj` drives the monitor window over a com0com virtual COM port pair. It feeds the recorded stream in `Simulator/DiagnosticsMonitorTest/Data/diagnostics_stream.txt` to the partner port and checks that **Connect** sends `#Y`, that the **Send #Y** button sends `#Y`, and that a reset sends `#Y` again. The `test` job in `.github/workflows/diagnostics-monitor-build.yml` installs the virtual ports and runs the test.
- The **Record** button writes the received bytes to a stream file, so you can keep the session for later analysis. Press **Stop record** to close the file. Recording stops when the connection closes. The app asks for a file name in a save dialog and suggests a name with the date and time.
- The **Export CSV** button writes the current session to a CSV file. The file has a UTF-8 header and one row per record with the columns `category`, `timeMs`, `name`, `metric`, `value`, `unit`, `level` and `text`. Categories are `system`, `task`, `taskFact`, `taskStack`, `queue`, `queueFill`, `memory`, `application`, `log` and `alert`. History values use three decimals. The app writes a UTF-8 byte order mark so Excel opens the file correctly.
- The filter row under the buttons filters the alert and log lists. Choose a minimum level (**All**, **Debug**, **Info**, **Warning**, **Error** or **Critical**), type a source and/or text, and the lists update while you type. Source matches the log context or alert task name; text matches the log text or alert message. Both fields ignore upper and lower case and match any part of the value. Alerts have the levels **Warning** and **Error**, so **Warning** shows both and **Error** shows only errors. The list titles show how many entries remain, for example `Log (2 of 40)`. **Clear filters** resets all three fields. The CSV export always contains the full session, not only the filtered rows.

## Watchdog, task limits and reset reason

- Task stacks, priorities, cores and heartbeat timeouts are in [RTOS](Rtos.md).
- The boot facts include the reset reason, the firmware commit and the ESP-IDF version. When the NVS service reports stats, the boot facts also include `nvsFree` and `nvsTotal`. The monitor shows the system facts after connect and after a reset.
- Software watchdog: the first missed heartbeat logs an Error (`<task> heartbeat timeout`). The second miss logs an Error with `: recovery attempt` and runs the task recovery. The third miss logs an Error with `: restart after 3 misses` and restarts the chip. The LED strips timeout is 500 ms; all other task timeouts are 1 s. See `M00_System/WatchDog.cpp` and `M10_Composition/Builder.cpp`.
- ESP-IDF task watchdog: 10 s timeout, idle tasks on core 0 and core 1 watched, panic print and reboot, brownout detector enabled. See `sdkconfig.defaults`.
- Release limits: no unexpected reset, no Panic, Watchdog or Brownout reset reason, at least 25% free stack on every task, stable heap, and a 72 hour soak test. See [ESP32-S3 RELIABILITY PLAN](Esp32ReliabilityPlan.md).

## See also

- [RTOS](Rtos.md)
- [UART PROTOCOL](UartProtocol.md)
- [DIAGNOSTICS MESSAGES](DiagnosticsMessages.md)
- [PC TO ESP32 USB CONNECTION](../../2%20Hardware/Enclosure/PcToEsp32UsbConnectionDD.md)
- [AUTORUN (MANUAL)](../Applications/Utilities/AutoRun.md)
