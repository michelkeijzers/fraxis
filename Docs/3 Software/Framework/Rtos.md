# RTOS

# TASKS

No application task runs on core 0. All tasks run on core 1. The limits below
match the task builders in `M10_Composition`. Priority is the FreeRTOS priority;
a higher number runs first.

| Task | Contains | Core | Priority | Stack (bytes) | Heartbeat timeout |
| --- | --- | ---: | ---: | ---: | ---: |
| `DiagnosticsTask` | Diagnostics queue, PC UART link, memory data | 1 | 4 | 8192 | 1 s |
| `ApplicationsTask` | Menu, NVRAM, Logging, Settings, applications | 1 | 3 | 16384 | 1 s |
| `I2cTask` | MCP23017 (joysticks, LEDs, buttons), LCD2004, DS3231 | 1 | 3 | 8192 | 1 s |
| `LedStripsTask` | WS2812 LED strips and matrices | 1 | 3 | 8192 | 500 ms |
| `PassiveBuzzerTask` | Passive buzzer | 1 | 3 | 8192 | 1 s |
| `SevenSegmentsDisplaysTask` | TM1637 displays | 1 | 3 | 8192 | 1 s |
| `SpiTask` | MicroSD card over SPI | 1 | 3 | 8192 | 1 s |

# WATCHDOG

Software watchdog (`M00_System/WatchDog.cpp`):

- Each task sends a heartbeat from its loop. A heartbeat resets the miss count for that task.
- Miss 1: log one Error, for example `I2cTask heartbeat timeout`.
- Miss 2: log an Error with `: recovery attempt` and run the recovery action:
  - I2C task: recover the I2C bus.
  - LED strips task: initialize all three RMT channels again.
  - SPI task: initialize the SPI device driver again if it is not initialized.
- Miss 3: log an Error with `: restart after 3 misses` and restart the chip. The simulator stops with `abort()`.
- LED strips timeout is 500 ms. All other task timeouts are 1 s.

ESP-IDF task watchdog (`sdkconfig.defaults`):

- Enabled with a 10 s timeout.
- Watches the idle task on core 0 and the idle task on core 1.
- Panic prints a backtrace and reboots.
- Brownout detector is enabled.

# QUEUES

| Queue         | Source       | Destination  | Messages         | Data                       | Notes                              |
| ------------- | ------------ | ------------ | ---------------- | -------------------------- | ---------------------------------- |
| LedStripQueue | Applications         | LedStrips    | SetLeds          | ledBuffer                  | -                                  |
|               |              |              | SetBrightness    | level                      | -                                  |
| SoundQueue    | Applications         | Sound        | PlaySample       | id                         | -                                  |
|               |              |              | Tone             | frequency, duration        |                                    |
|               |              |              | StopSound        |                            |                                    |
|               |              |              | StartMic         |                            |                                    |
|               |              |              | StopMic          |                            |                                    |
| I2CRequest    | Applications, System | I2C          | WriteLed         | ledId, value               |                                    |
|               |              |              | PrintLcd         | line1, line2               |                                    |
|               |              |              | ClearLcd         |                            |                                    |
| I2CEvent      | I2C          | Applications, System | JoystickEvent    | player, direction          |                                    |
|               |              |              | ButtonEvent      | id, pressed                |                                    |
| Tm1637        | Applications, System | Tm1637       | SetValue         | id, value                  |                                    |
|               |              |              | SetTime          | first, second              |                                    |
| System        | System       | Applications         | RunApplication           | applicationId                      |                                    |
|               | Applications         | System       | ChangeSettings   | Settings                   |                                    |
| Logging       | Any          | System       | Log              | Source, type, logging text | Type = Error, warning, info, debug |

## See also

- [Modules](Modules.md)
- [MENU](Menu.md)
- [See also](Diagnostics.md)
- [UART PROTOCOL](UartProtocol.md)
- [SRAM usage](SramUsage.md)
- [ESP32-S3 RELIABILITY PLAN](Esp32ReliabilityPlan.md)
