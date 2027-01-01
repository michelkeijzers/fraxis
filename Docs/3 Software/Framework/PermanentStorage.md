# Permanent Storage

## See also

ApplicationData.md for a description about the terminology regarding application data.

## Introduction

This design decision decides where to store global and application data (NVS or MicroSDCard) and the key/file structures.

## NVS

### Introduction

THe following categories need to be stored:

* Approximately 15 system settings
* Dynamic application info such as favorite, last time used, number of times started. ALl other application info is static and lives in firmware (not SRAM or storage).

All other data is stored on MicroSDCard, mainly because of the amount of applications (can be more than 500).

One key per setting.

### Global settings

Namespace: GlobalSettings

| Data                             | Key                | Type        | Size (bytes) | Comment  |
| -------------------------------- | ------------------ | --------    | ------------ | -------- |
| NVS Version                      | NvsVersion         | uint8_t     | 1            | Implemented, but not used yet. |
| LCD Brightness                   | LcdBrightness      | uint8_t     | 1            | Not implemented, brightness dimming needs a hardware change; use `lcd_backlight` for on/off |
| TM1637's Brightness              | 7SegBrightness     | uint8_t     | 1            | Implemented |
| Led Strips Brightness Percentage | LedStripsBright    | uint8_t     | 1            | Implemented
| Speaker Volume                   | AmpVolume          | uint8_t     | 1            | 
| Microphone Volume                | MicVolume          | uint8_t     | 1            | 
| Debug Flags                      | DebugFlags         | uint32_t    | 1            | Implemented
| Last Selected Application Index          | LastSelApplicationIndex    | uint16_t    | 2            | Implemented
| Last Selected View Mode          | LastSelViewMode    | uint8_t     | 1            | Implemented
| Last Selected Application Type           | LastSelApplicationType     | uint8_t     | 1            | Implemented
| Last Selected Tag                | LastSelTag         | uint8_t     | 1            | Implemented
| WiFi SSID                        | WiFiSsid           | char[33]    | 33           | 
| WiFi Encrypted Password          | WiFiEncPassword    | uint8_t[64] | 64           | 
| Passive Buzzer Volume            | buzzer_volume      | uint8_t     | 1            | PWM duty cycle percentage, 0..50, default 50; implemented |
| Sound Enabled                    | sound_enabled      | uint8_t     | 1            | 0 = off, 1 = on, default 1; system and app sound master switch; implemented |
| LCD Backlight                    | lcd_backlight      | uint8_t     | 1            | 0 = off, 1 = on, default 1; LCD2004 backlight; implemented |

Bluetooth settings are removed. Bluetooth does not work well on the ESP32-S3.

For storing approximately 15 system settings.
All other data is stored on MicroSDCard, mainly because of the amount of applications (can be more than 500).

See [System Settings Menu](SystemSettingsMenu.md) for the menu in M27 that changes these settings.

One key per setting.

Settings are stored when the settings menu is left.

There is no dirty flag but the values are read from NVS and if different, written.

At start-up the system settings are read from NVS and applied to the hardware.
This also applies the defaults when a key is missing. A change in the system
settings menu applies to the device at once, scaled by the active application
factors if an application is running.
`Reset Defaults` in the system settings menu writes the defaults of the five
system settings to NVS at once after confirmation and applies them. It keeps
`log_levels`, `nvs_version` and the last selected menu keys.

### Static Applications Info

Namespace: ApplicationsInfo (max 15 characters length)

The following keys are blobs and written for each application, e.g. Favorites contains the favorite info for application 0, application 1, ...

| Data                             | Key                | Type        | Size (bytes) | Comment  |
| -------------------------------- | ------------------ | --------    | ------------ | -------- |
| Favorites                        | Favorites          | uint8_t     | 1            | Implemented                 
| Nr of times executed             | NrOfTimesStart     | uint16_t    | 2            | Keeps max value when reached
| Date/times last started          | LastTimesStart     | uint32_t    | 4            | Epoch since Jan 1, 2025.

Note that in 4 bytes, a time stamp can span 89 years.

A dirty flag is used for each of the variable (arrays). This prevents reading from NVS which takes 4 KB (for the biggest variable lastTimesStarted in case of 1000 applications).

Applications Info is stored when a new application is started or when the favorites flag is changed. 
Although in theory this could result in flash wearing, it is high unlikely a player will cause this deliberately (or not deliberately).

### Windows Simulator

For Windows, NVS is simulated by storing every key in its own file.

## Micro Sd

The MicroSDCard stores all application data (see ApplicationData.md).

The usage data will be written in NVS.
For each application, an /apps/app_XX.bin file is written (XX = two digit application id, e.g. /apps/app_01.bin for Pong), storing the data for that application, the presets, settings and highscores.

Application file layout (little-endian, format version 3):

* 0x000: checksum CRC-16/CCITT-FALSE over bytes 2..end.
* 0x002: format version (3).
* 0x003: reserved.
* 0x004: number of application versions (1..255).
* 0x005: reserved.
* 0x006: application id (uint16).
* 0x008: number of presets (1..8).
* 0x009: index of the last selected preset (0..number of presets - 1).
* 0x00A: reserved (2 bytes).
* 0x00C: first preset record. The other preset records follow directly.

Preset record (388 bytes):

* +0 (1 byte): application version.
* +1 (1 byte): reserved.
* +2 (8 bytes): preset name, zero padded.
* +10 (256 bytes): settings block.
* +266 (1 byte): number of highscores (0..10).
* +267 (1 byte): reserved.
* +268 (120 bytes): up to 10 entries of 12 bytes: name (8 bytes, zero padded) + score (uint32).

Notes:

* Format version 1 held exactly one preset and one highscore list in a fixed layout of 398 bytes. Format version 2 used the version 3 preset layout but stored the setting values in the order of the schema. Older files are read and converted to version 3 on the next write.
* The maximum file size is 12 + 8 * 388 = 3116 bytes. The file is read and written in chunks of at most 512 bytes.
The highscores are part of each preset record.
* The settings block holds the values of one preset. It starts with a count byte. Each setting follows as a name length byte, the setting name, a type byte and the value. Loading matches each stored value to the schema by setting name, not by position. A stored setting without a matching schema setting is skipped. The schema itself is in firmware; see [Presets and Settings](PresetsAndSettings.md).
* An enum value is stored as one byte, the index in the enum list of the application.
* A changed setting is written directly when the user accepts it in `S062`. The last selected preset index is written when a preset is selected, added, renamed or deleted, and when the application starts. Values are not written on every joystick repeat.
* A file write uses one chunk at a time: the next chunk of at most 512 bytes is sent only after the `Ok` status of the previous chunk. A store during an active write is kept pending; stores for other applications run after the current write completes.
* Ownership rule: `HighscoresRepository` is used only by `ApplicationsTask`. `SpiTask` does not access the repository; it only reads the SPI output queue and writes answers to the SPI input queue. `ApplicationsTask` handles those answers in the same task. The RTOS queues make the communication between the tasks safe, so the repository needs no mutex. Keep this rule when you add new code that uses the repository.

On Windows the files are stored under `sdcard/apps`.

### Messages (M30)

* Only one file is read/written simultaneously (although FileExists can be executed during a read/write file).
* Mode is Read, Write, Append (used for logging).
* After a FileStatus is sent, no further FileDataChunk messages are sent.
* OpenFile creates or empties file when the mode is Write.
* There are three reading options:
  * ReadFile: Used for streaming (samples in future) or reading a complete file. The file is opened, but closed only when reaching the end of the file.
  * ReadFileChunk: Used for reading a portion of a file. The file is expected to be open, and must be closed manually.
* Assuming automatic overwrites for writing.
* bytesUsed is bytes filled, 512 (SPI_BUFFER_SIZE) bytes maximum; queue length is 4 messages.
* Enum EFileStatus (SpiFileStatus.hpp) is shared between all commands; NoCard means no micro SD card is mounted.
* A file can be read fully or by chunk/position (using a file seek).


#### Read 

```
M20 -> M40 : Read(string fileName, uint32_t startPosition = 0, uint32_t length = MAX); 
				  0 for start of file, MAX for entire file, or a specific length, to read a complete file.
M40 -> M20 : FileStatus(enum status), last chunk is sent when the end of file is reached, or if the file is empty.
M40 -> M20 : FileDataChunk(uint8_t data[MAX_DATA_LENGTH], uint16_t bytesUsed), as long as there are bytes to read.
```

#### Write
```
M20 -> M40 : Write(string fileName, uint16_t bytesToSend, uint8[t] data, bool lastChunk), empty file -> use previous
M40 -> M20 : FileStatus(enum status) 
```

A file write of more than 512 bytes sends one chunk per Write message with its byte offset. M20 sends the next chunk only after M40 returns `FileStatus(Ok)` for the previous chunk. The last chunk has `lastChunk` set to true.

#### Check file existence
```
M20 -> M40 : Exists(string fileName)
M20 <- M40 : FileStatus(enum status, OK or FileNotFound) 
```

#### Delete file
```
M20 -> M40 : Delete(string fileName)
M20 <- M40 : FileStatus(enum status) 
```

Enum status:
* OK
* Busy (Spi Task busy)
* FileAlreadyOpen
* NoFileOpened
* InvalidFileName
* InvalidParameter
* FileNotFound
* CannotCreateFile
* AccessError
* ReadError
* WriteError
* DiskFull
* CrcError

### Serialization/Deserialization

In Application there will be a buffer that stores the MicroSdCard files for that application. No need for double 
buffering.

There will be a generic serializer/deserializer but settings will be serialized/deserialized per application (unless templates 
are used).

# RTOS comments

Reading the file should be done asynchronously in the SpiTask otherwise it hangs (and it may contain watchdog/
diagnostics and other functionality that cannot be delayed).

## See also

- [Application Data](ApplicationData.md)
- [STORAGE](../../1%20System/StorageDD.md)
- [UART PROTOCOL](UartProtocol.md)
- [Modules](Modules.md)
