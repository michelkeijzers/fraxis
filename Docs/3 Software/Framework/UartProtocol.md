# UART PROTOCOL

## Goal

Design of the UART protocol between Main and Sub.

## Links

The main ESP32-S3 uses two UART links at the same time:

| Link | Port | TX | RX | Goes to |
| -- | -- | -- | -- | -- |
| PC diagnostics | UART0 | GPIO43 | GPIO44 | Dev board USB-UART bridge (USB cable to the PC) |
| Sub ESP | UART1 | GPIO47 | GPIO48 | Edge pads J49 (TX) and J48 (RX) |

The PC link carries diagnostics data and is separate from the Main to Sub protocol below.

The firmware starts UART0 with the port and pin settings in `DeviceSettings` and sends diagnostics messages as printable text lines (see [Diagnostics](Diagnostics.md) and [Diagnostics Messages](DiagnosticsMessages.md)). `sdkconfig.defaults` keeps the ESP-IDF console on UART0 at 921600 baud, so one USB cable on the USB-UART bridge carries both the console text and the diagnostics lines. Each diagnostics line starts with `#` and has a type letter (`T`, `U`, `K`, `M`, `Q`, `S`, `Y`). Console text never looks like a diagnostics line, and the parser ignores it. The Sub link below uses its own command IDs.

## Design

Instead of sending 30 or 60 fps WS data, the rendering is done on the Sub ESP. 
This means, each application on Main does not send pixels/arrays to the Sub, but it sends higher level data, such as MoveCar for a car racing game. For demos, of course simple pixel commands could be used.

Since every application is different, separate commands are needed per application. 

This higher level data are send via commands, and there is a maximum that can be sent. 

Assuming 30 fps, each frame is 33 ms.

If 115200 baud is used for UART, this means netto that around 10 KB/s is left for data/CRC etc.

There will be common commands, but mostly application commands. 

Each command has a structure:

1 byte: Sync: 0xAA
1 byte: Seq Nr
1 byte: Command ID
<x bytes>: Payload (depending on command ID)
1 byte: CRC (to prevent much overhead, calculated over the complete command bytes, not just payload)

## Generic commands

Generic commands have a command ID of 0-31.

Command ID | Command Name | Parameter 1 | Parameter 2 | Parameter 3 | Parameter 4 | Parameter 5 | Parameter 6 | Parameter 7 | Parameter 8
-- | - | - | - | - | - | - | - |- | - |
0 | ActivateApplication | 2 : applicationId
1 | Orientation | {horizontal, vertical}
2 | SyncStart
3 | SetColor* | red | green | blue
4 | Pixel* | x | y
5 | Row*
6 | Column* | column
7 | Line* | startRow | startColumn | {horizontal, vertical} | length
8 | Rectangle* | b: fill | fromRow | fromColumn | toRow | toColumn
9 | Data5 | xy | 5 bytes
10 | Data72 | xy | 72 bytes
11 | Effect* | effectNr* | startRow | startColumn | endRow | endColumn | timeInMs
12 | Brightness | tenPercentageAmounts* | timeInMs
13-30 | reserved (e.g. for samples)

* uses color set by SetColor. SetColor by itself does not make any visible change.

TYpes:
- (default): 1 byte
- -1: unsigned 1 byte
- 2: 2 bytes
- -2: unsigned 2 bytes
- 4: unsigned 4 bytes
- -4: signed 4 bytes
- b: bit (packed right to left)
- {...}: enum

- tenPercentageAmounts: 
  - values 0-9: (10 - x) * 10% brightness reduction
  - value 10: no change
  - values 11-255: (x - 10) * 10% brightness increase

- effectNr:
  - 0: MorphToColor: (to color set by SetColor, Clean is mimicked by SetColor 0, 0, 0 and time of 0 ms)
  - 1: ScrollUp1 (1 pixel, leaving SetColor, time is ignored)
  - 2: ScrollRight1 (1 pixel, leaving SetColor, time is ignored)
  - 3: ScrollDown1 (1 pixel, time is ignored)
  - 4: ScrollLeft1 (1 pixel, time is ignored)
  - 5: ScrollUp (out of screen, leaving SetColor, using time)
  - 6: ScrollRight (out of screen, leaving SetColor, using time)
  - 7: ScrollDown (out of screen, leaving SetColor, using time)
  - 8: ScrollLeft (out of screen, leaving SetColor, using time)
  - 9: FullWhite: going to full white and restore (fade in/out time equal)

Endianness is not an issue as both are ESP32's.

## Application example commands:

Below are the commands for a very simple game Pong.

Command ID | Command Name | Parameter 1 | Parameter 2 | Parameter 3 | Parameter 4 | Parameter 5 | Parameter 6 | Parameter 7 | Parameter 8
-- | - | - | - | - | - | - | - |- | - |
32 | BallPosition | x | y 
33 | BatPlayer1Position | y 
34 | BatPlayer2Position | y 

Below are the commands for a car racing game:

Command ID | Command Name | Parameter 1 | Parameter 2 | Parameter 3 | Parameter 4 | Parameter 5 | Parameter 6 | Parameter 7 | Parameter 8
-- | - | - | - | - | - | - | - |- | - |
32 | CarPosition | x | y 
33 | CreateOpponentCar | id | x | y
34 | MoveOpponentCar | id | x | y
35 | DeleteOpponentCar | id 
36 | CreateObstacle | id | x | y
37 | MoveObstacle | id | x | y
38 | DeleteObstacle | id 
39 | CarCollisionToObstacle | id
40 | CarCollisionToOpponentCar | id
41 | ShowSpeed | speed
42 | ShowGear | gear
43 | 


## Resync

In case the Sub gets false data, it requests for a Resync (sent from Sub to Main). In this case the Main resends all commands (except the application ID) to built up rendering, typically starting with a Clear command following by all (application specific) commands.

Reasons for a Resync request:

- Wrong Sync byte received (AA)
- Illegal command ID
- Incorrect CRC
- Bytes received too late (Inter-byte timeout, at 115200 baud this is 86.8 us, so set timeout to e.g. 5 to 10 ms).

The Main will start with the command ID SyncStart to  let the Sub know that from that time resending starts.
If the Sub does not receive it within a certain time, it will reask a Resync.

To prevent a temporary noisy line, Main will not resend before a timeout.

## See also

- [RTOS](Rtos.md)
- [See also](Diagnostics.md)
- [Permanent Storage](PermanentStorage.md)
- [PC TO ESP32 USB CONNECTION](../../2%20Hardware/Enclosure/PcToEsp32UsbConnectionDD.md)
