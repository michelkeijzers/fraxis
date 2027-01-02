# DIAGNOSTICS MESSAGES

Status: implemented.

- Internal binary queue: types 0 to 6 are in the code: `HeartBeat`, `StackData`, `LogEntry`, `MemoryData`, `QueueData`, `ApplicationData` and `Info`.
- UART monitor text lines: implemented in `DiagnosticsManager`. Types `T`, `U`, `K`, `M`, `Q`, `S` and `Y` are sent on UART0.
- All producers are added: each task sends its data as described below.

## Goal

Describe the two message formats of the diagnostics system:

1. Binary messages between the tasks and `DiagnosticsTask`, in RAM, through the diagnostics queue.
2. Text lines from `DiagnosticsTask` to the PC diagnostics monitor on UART0.

The PC link uses text only, so the ESP-IDF console text (stdout and `ESP_LOG`) and the diagnostics lines can share one USB cable and stay readable in a terminal.

## Data path

```
Task ──Send...()──► DiagnosticsQueue (binary, in RAM)
                          │
DiagnosticsTask ──► DiagnosticsQueueReader ──► DiagnosticsManager ──► text line ──► UART0 ──► PC
                          │
WatchDog ◄── HeartBeat ───┘  (internal only)

ESP_LOG in any task ──► console driver ──► UART0 ──► PC (console text)
```

- All data inside the firmware is binary. Only `DiagnosticsManager` makes text lines.
- `DiagnosticsTask` drains the queue and calls `DiagnosticsManager` for each message.
- `WatchDog` uses `HeartBeat`. A heartbeat never goes to the PC. When a heartbeat times out, `WatchDog` sends a log entry, for example `I2cTask heartbeat timeout`. The PC gets that as a text line of type `T`.
- Console text goes directly to UART0 from the task that logs. The PC monitor reads whole lines and keeps only valid lines that start with `#`.

## Short names and codes

### Task names

| Value | `ETaskId` | Short name |
| ---: | --- | --- |
| 0 | `System` | `SYS` |
| 1 | `Windows` | `WIN` |
| 2 | `ApplicationsTask` | `APP` |
| 3 | `DiagnosticsTask` | `DIAG` |
| 4 | `I2cTask` | `I2C` |
| 5 | `LedStripsTask` | `LED` |
| 6 | `PassiveBuzzerTask` | `BUZ` |
| 7 | `SevenSegmentsDisplaysTask` | `SEG` |
| 8 | `SpiTask` | `SPI` |
| 9 | `I2sTask` | `I2S` |

### Log levels

| Value | `ELogLevel` | Letter |
| ---: | --- | --- |
| 1 | `Debug` | `D` |
| 2 | `Info` | `I` |
| 4 | `Warning` | `W` |
| 8 | `Error` | `E` |
| 16 | `Critical` | `C` |

### Queue names

Short code of 1 to 4 characters:

| Queue | Code |
| --- | --- |
| Diagnostics | `DIAG` |
| I2c input | `I2CI` |
| I2c output | `I2CO` |
| I2s input | `I2SI` |
| I2s output | `I2SO` |
| LedStrips | `LED` |
| PassiveBuzzer | `BUZ` |
| SevenSegmentsDisplays | `SEG` |
| Spi input | `SPII` |
| Spi output | `SPIO` |

### Application states

| Value | `IApplication::EState` |
| ---: | --- |
| 0 | `Idle` |
| 1 | `Running` |
| 2 | `Paused` |

## Part 1: Internal binary messages (diagnostics queue)

### Queue

| Property | Value |
| --- | --- |
| Queue class | `M30::Diagnostics::DiagnosticsQueue` |
| Length (`MESSAGE_QUEUE_LENGTH`) | 64 messages |
| Item size (`sizeof(Message)`) | 280 bytes |
| Alignment | 8 bytes |
| Total queue memory | 17,920 bytes (17.5 KiB) |

The item is a `Message` with a type byte and a union. The union is 272 bytes because of `logEntry`. All other messages fit in that union, so new message types add no SRAM to the queue.

### Envelope

Offsets from the start of `Message`:

| Offset | Size | Field | Notes |
| ---: | ---: | --- | --- |
| 0 | 1 | `type` | `EType`, see below |
| 1 | 7 | padding | not used |
| 8 | 272 | union member | selected by `type`; starts at offset 8 |

### Message type (`EType`)

| Value | Member | Status |
| ---: | --- | --- |
| 0 | `heartBeat` | implemented |
| 1 | `stackData` | implemented (renamed from `taskData`) |
| 2 | `logEntry` | implemented |
| 3 | `memoryData` | implemented |
| 4 | `queueData` | implemented |
| 5 | `applicationData` | implemented |
| 6 | `info` | implemented |
| 7 | reserved | performance data, later |
| 8 | not used | task status, not sent |

### Common header

Every union member starts with the same header. Offsets from the start of the union member (add 8 for the offset in `Message`):

| Offset | Size | Field | Notes |
| ---: | ---: | --- | --- |
| 0 | 1 | `header.taskId` | `ETaskId` value |
| 1 | 7 | padding | not used |
| 8 | 8 | `header.timeStamp` | Signed 64-bit microseconds since boot |

Padding bytes are never read and carry no data.

### Member layouts

Offsets are from the start of the union member. All integers are little endian. All text fields are null-terminated ASCII and are cut to the buffer size if longer.

#### `heartBeat` (EType 0, 16 bytes, implemented)

| Offset | Size | Field | Notes |
| ---: | ---: | --- | --- |
| 0 | 16 | common header | `taskId` = task that sends the heartbeat |
| 16 | - | end | no other fields |

Internal only. Not sent to the PC. See [Data path](#data-path).

#### `stackData` (EType 1, 24 bytes, implemented)

| Offset | Size | Field | Notes |
| ---: | ---: | --- | --- |
| 0 | 16 | common header | `taskId` = task whose stack is measured |
| 16 | 4 | `freeBytes` | Free stack bytes, minimum since boot (high water mark) |
| 20 | 4 | padding | |

Renamed from `taskData`; the field was named `stackSize`. Each task sends stack data once per second through `WatchDog::SendStackData`. On the Windows simulator `freeBytes` is 0 because there is no stack to measure.

#### `logEntry` (EType 2, 272 bytes, implemented)

| Offset | Size | Field | Notes |
| ---: | ---: | --- | --- |
| 0 | 16 | common header | `taskId` = task that logged |
| 16 | 1 | `logLevel` | `ELogLevel` value |
| 17 | 255 | `text` | Max 254 characters plus end marker `'\0'` |

The text stays complete in the queue (up to 254 characters). The split into 64-character parts happens only in `DiagnosticsManager`, on the PC link.

#### `memoryData` (EType 3, 32 bytes, implemented)

| Offset | Size | Field | Notes |
| ---: | ---: | --- | --- |
| 0 | 16 | common header | `taskId` = `System` |
| 16 | 4 | `heapFree` | Free heap bytes |
| 20 | 4 | `heapMinFree` | Lowest free heap bytes since boot |
| 24 | 4 | `largestFreeBlock` | Largest free heap block in bytes |
| 28 | 4 | padding | |

`DiagnosticsTask` sends memory data once per second through `DiagnosticsQueueWriter::SendMemoryData`. On the Windows simulator the three fields are 0 because there is no heap to measure.

#### `queueData` (EType 4, 32 bytes, implemented)

| Offset | Size | Field | Notes |
| ---: | ---: | --- | --- |
| 0 | 16 | common header | `taskId` = task that owns the queue |
| 16 | 2 | `filled` | Messages in the queue at sample time |
| 18 | 2 | `capacity` | Queue length |
| 20 | 4 | `dropped` | Messages rejected because the queue was full, since boot |
| 24 | 5 | `queueName` | Short code, max 4 characters plus `'\0'` |
| 29 | 3 | padding | |

Each task sends queue data once per second through `WatchDog::SendQueueData`. It samples the queues it owns:

| Task | Queue | Code |
| --- | --- | --- |
| `ApplicationsTask` | I2c input | `I2CI` |
| `ApplicationsTask` | Spi input | `SPII` |
| `I2cTask` | I2c output | `I2CO` |
| `LedStripsTask` | Led strips | `LED` |
| `PassiveBuzzerTask` | Passive buzzer | `BUZ` |
| `SevenSegmentsDisplaysTask` | Seven segments displays | `SEG` |
| `SpiTask` | Spi output | `SPIO` |
| `DiagnosticsTask` | Diagnostics | `DIAG` |

The `dropped` value is kept on `M30::Queue`. It counts every message that a writer could not send because the queue was full.
The I2S queues (`I2SI`, `I2SO`) are not reported yet because there is no I2S task.

#### `applicationData` (EType 5, 32 bytes, implemented)

| Offset | Size | Field | Notes |
| ---: | ---: | --- | --- |
| 0 | 16 | common header | `taskId` = `ApplicationsTask` |
| 16 | 8 | `appName` | Short application name, max 7 characters plus `'\0'` |
| 24 | 4 | `timeInStateMs` | Time in the current state, milliseconds |
| 28 | 1 | `state` | `EApplicationState` value |
| 29 | 3 | padding | |

`ApplicationsTask` sends application data through `WatchDog::SendApplicationData`. It sends the current application name and state, and the time in that state. When no application is active it sends the menu application. It sends on change and then once per second while the name and state stay the same.

#### `info` (EType 6, 104 bytes, implemented)

| Offset | Size | Field | Notes |
| ---: | ---: | --- | --- |
| 0 | 16 | common header | `taskId` = task or `System` that owns the fact |
| 16 | 16 | `key` | Max 15 characters plus `'\0'` |
| 32 | 65 | `value` | Max 64 characters plus `'\0'` |
| 97 | 7 | padding | not used |

One key and one value per message. Send at boot or on request. A key longer than 15 characters or a value longer than 64 characters reports an assert error.
At boot, `DiagnosticsTask` sends these system facts with task `System` through `DiagnosticsQueueWriter::SendInfo`:

| Key | Value |
| --- | --- |
| `chip` | `ESP32-S3` |
| `reset` | `PowerOn` |
| `version` | ESP application version |
| `cpuMHz` | `240` |
| `buildDate` | Build date, for example `Dec 31 2026` |
| `buildTime` | Build time, for example `10:15:00` |
| `commit` | Short Git commit hash, or `unknown` |
| `idf` | ESP-IDF version, for example `v5.4.1` |
| `nvsFree` | Free NVS entries, when NVS stats are available |
| `nvsTotal` | Total NVS entries, when NVS stats are available |

On the Windows simulator the values are `Simulator`, `Unknown`, `simulator`, `0`, the simulator build date and time, `unknown` for the commit and `none` for `idf`. The simulator has no NVS stats, so `nvsFree` and `nvsTotal` are omitted.

Each task builder registers these task facts at boot with the task as `taskId`, through `WatchDog::RegisterTaskInfo`. The facts stay outside the queue until `DiagnosticsTask` sends them with `WatchDog::SendRegisteredTaskInfo`:

| Key | Value |
| --- | --- |
| `priority` | Task priority |
| `core` | Core number where the task runs |
| `stackTotal` | Total task stack size in bytes |
| `queue` | `<queueName>,<capacity>`, one message per queue the task owns |

| Task | `taskId` context | `priority` | `core` | `stackTotal` | `queue` |
| --- | --- | ---: | ---: | ---: | --- |
| `ApplicationsTask` | `APP` | 3 | 1 | 16384 | `I2CI,25`, `SPII,4` |
| `DiagnosticsTask` | `DIAG` | 4 | 1 | 8192 | `DIAG,64` |
| `I2cTask` | `I2C` | 3 | 1 | 8192 | `I2CO,100` |
| `LedStripsTask` | `LED` | 3 | 1 | 8192 | `LED,1000` |
| `PassiveBuzzerTask` | `BUZ` | 3 | 1 | 8192 | `BUZ,10` |
| `SevenSegmentsDisplaysTask` | `SEG` | 3 | 1 | 8192 | `SEG,100` |
| `SpiTask` | `SPI` | 3 | 1 | 8192 | `SPIO,4` |

`ApplicationsTask` sends one `queue` message for each input queue it owns. Values are decimal text. A key longer than 15 characters or a value longer than 64 characters reports an assert error.

At boot, `DiagnosticsTask` first drains the startup messages. Then it sends up to 10 system facts and the 29 task facts (5 for `ApplicationsTask`, 4 for each other task) into the queue, and drains them at once. These up to 39 facts fit in the 64-entry queue. Startup logs and heartbeats are drained first, so they cannot push boot facts out of the queue.

To ask for all facts again without a reboot, send `#Y` followed by `\n` from the PC on the PC link. `DiagnosticsTask` first drains the messages in the queue, then sends the up to 10 system facts and all registered task facts again, then drains them at once. Other input lines are ignored.

The task info storage is sized from `ETaskId` (10 entries). An assert error is reported when more than 10 tasks are registered, when a task has more than 4 queues, when a queue name is longer than 4 characters, or when the system facts and registered task facts do not fit in the 64-entry queue. No facts are dropped or truncated without an error.

### From internal message to PC line

| Internal message | PC line type | Producer | Rate |
| --- | --- | --- | --- |
| `heartBeat` | none | every task, in its loop | every loop |
| `logEntry` | `T`, `U` | `Log` in any task; `WatchDog` for timeouts | when logged |
| `stackData` | `K` | each task | 1 per second |
| `memoryData` | `M` | `DiagnosticsTask` | 1 per second |
| `queueData` | `Q` | each task, for its own queues (see `queueData`) | 1 per second |
| `applicationData` | `S` | `ApplicationsTask` | on change, then 1 per second |
| `info` | `Y` | `DiagnosticsTask` at boot and on request (system facts and registered task facts) | at boot and on request |

## Part 2: UART diagnostics monitor lines (text)

### Link

- UART0, 921600 baud, shared with the ESP-IDF console text. See [Diagnostics](Diagnostics.md) for the `sdkconfig.defaults` settings.
- One message is one line. The line ends with `\n` (0x0A). The sender does not send `\r`.
- All bytes are printable ASCII (0x20 to 0x7E), plus the final `\n`. No binary bytes.

### Line layout

```
#<type>|<context>|<timeMs>|<fields>*<CRC>\n
```

| Part | Size | Notes |
| --- | ---: | --- |
| `#` | 1 | Start marker, 0x23 |
| `<type>` | 1 | One letter: `T`, `U`, `K`, `M`, `Q`, `S` or `Y`, see below |
| `|` | 1 | Separator |
| `<context>` | 3 or 4 | Short task name, or `SYS` / `APP`, see below |
| `|` | 1 | Separator |
| `<timeMs>` | 1 to 10 | Decimal milliseconds since boot, no leading zeros |
| `|` | 1 | Separator |
| `<fields>` | 0 to 90 | Fields for the type, separated by `|` |
| `*<CRC>` | 3 | `*` then 2 uppercase hex digits |
| `\n` | 1 | End of line, 0x0A |

CRC: CRC-8, polynomial `0x07`, start value `0x00`, over all bytes from `#` up to but not including `*`. The two hex digits are the CRC in uppercase, for example `*07`.

Context:
- Text and data of a task: the short task name of that task.
- Memory data and system info: `SYS`.
- Application status: `APP`.

Every line repeats context and time, so each line is complete on its own. Group lines by context in the PC monitor.

Rules:
- Numbers are decimal, no sign, no leading zeros, and `0` for zero.
- Only the last field of a line may contain spaces and `|` (the text of type `T` and `U`, and the value of type `Y`). All other fields have no spaces or `|`.
- The sender replaces every character outside 0x20 to 0x7E in text or value with `.`. A text can then never break a line.
- The sender cuts text to the field width: 64 characters for text parts, 15 for `key`, 64 for `value`, 4 for `queueName`, 7 for `appName`.
- The PC parser reads the known number of fields for the type. The last field runs up to the `*` of the CRC and may contain `|`.

### Type letters

| Letter | Name | Internal source | Fields after `<context>|<timeMs>|` |
| --- | --- | --- | --- |
| `T` | Text (whole text, or first part) | `logEntry` | level, totalLength, text part (0 to 64 characters) |
| `U` | Text, continued | `logEntry` remainder | next 1 to 64 characters of text |
| `K` | Stack data | `stackData` | freeBytes |
| `M` | Memory data | `memoryData` | heapFree, heapMinFree, largestFreeBlock |
| `Q` | Queue data | `queueData` | queueName, filled, capacity, dropped |
| `S` | Application status | `applicationData` | appName, state, timeInStateMs |
| `Y` | Info (system or task) | `info` | key=value |
| `P` | reserved | - | performance data, not used for now |

`level` is one letter: `D`, `I`, `W`, `E` or `C`, see [Log levels](#log-levels).
`state` is the application state name: `Idle`, `Running` or `Paused`.
`Y` context is `SYS` for system facts, or a task name for fixed task facts (for example `priority`).

### Text split (types `T` and `U`)

- Every log text starts with one type `T` line:
  `#T|<context>|<timeMs>|<level>|<totalLength>|<text part>*<CRC>`
  - `totalLength` is the full text length in characters, 0 to 254.
  - The text part is the first `min(64, totalLength)` characters.
- If `totalLength` is 0 to 64, the `T` line holds the whole text. No `U` lines follow.
- If `totalLength` is 65 to 254, the `T` line holds the first 64 characters. Then one or more `U` lines follow:
  `#U|<context>|<timeMs>|<next 1 to 64 characters>*<CRC>`
  - Every `U` line repeats the context and time of the `T` line.
  - The last `U` line can be shorter. There is no empty last part when the length is a multiple of 64. Example: 128 characters gives a `T` line with 64 characters and one `U` line with 64 characters.
- This `logEntry` text has at most 254 characters (`MAX_LOG_ENTRY_TEXT_LENGTH` - 1). It is cut to 254 before the split.
- The text has no end marker. `totalLength` gives the text size.

### Reassembly and parser rules (PC)

1. Read bytes and split on `\n` (0x0A). Remove a trailing `\r` (0x0D) if present.
2. Keep a line only if it starts with `#`, its second character is a known type letter, it ends with `*` plus 2 hex digits, and the CRC matches the bytes before `*`.
3. Split the part between the type letter and `*` on `|`. Check the number of fields for the type. Check that every numeric field has digits only.
4. Take the last field as text or value: all characters up to the `*`.
5. Text reassembly:
   - Type `T`: start a new open text with the given context, time, level and totalLength, and the text part. Drop any text that was still open. If the text part length equals totalLength (this includes totalLength 0 to 64), the text is complete. Else the text stays open and `U` lines must follow.
   - Type `U`: if no text is open, or context or time differs from the open text, ignore the line. Else append the characters. When the length equals totalLength, the text is complete.
   - Any other valid line while a text is open drops the open text.
6. All other lines are console text or damaged lines. Ignore them.

### Examples

Each example shows the real CRC.

```
#T|DIAG|1234|E|25|I2cTask heartbeat timeout*07
#T|DIAG|1234|W|25|Heap low: 8192 bytes free*85
#K|I2C|1234|1536*F8
#M|SYS|1234|123456|98765|65536*21
#Q|DIAG|1234|DIAG|3|64|0*EB
#S|APP|1234|Pong|Running|5600*07
#Y|SYS|0|chip=ESP32-S3*02
```

Text of 131 characters in three lines (64 + 64 + 3 characters):

```
#T|DIAG|1234|W|131|The I2cTask reads the sensors and then writes the display. This *4D
#U|DIAG|1234|text is longer than sixty four characters so it needs three fram*CD
#U|DIAG|1234|es.*1C
```

Mixed with console text on the same port. The monitor keeps the two `#` lines and ignores the console lines:

```
I (1234) diag: heap check failed
#T|DIAG|1234|W|25|Heap low: 8192 bytes free*85
W (1240) i2c: retry
#K|I2C|1234|1536*F8
```

### Data volume

At 921600 baud the link carries about 92 KB/s.

| Message | Characters per line (about) | Rate |
| --- | ---: | --- |
| Type `T` text, 17 characters | 46 | when logged |
| Type `K` stack data | 19 | 1 per second per task |
| Type `M` memory data | 33 | 1 per second |
| Type `Q` queue data | 27 | 1 per second per queue |
| Type `S` application status | 32 | on change, then 1 per second |
| Type `Y` info | 25 | at boot and on request |

Ten tasks with stack and queue lines, memory and application status lines: about 35 lines and 1 KB per second. Log lines come on top.

## Not in this version

- Performance data (letter `P`, internal EType 7): reserved. Fields will be decided later.
- Task status and heartbeat age on the PC: not sent. Heartbeats stay internal and only a timeout is sent, as a type `T` text line.

## See also

- [Diagnostics](Diagnostics.md)
- [UART PROTOCOL](UartProtocol.md)
- [PC TO ESP32 USB CONNECTION](../../2%20Hardware/Enclosure/PcToEsp32UsbConnectionDD.md)
