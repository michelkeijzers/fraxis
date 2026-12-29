# PC TO ESP32 USB CONNECTION

## Goal

How to connect a PC to the ESP32 USB connection?

## Background

A PC needs to be connected to the USB32 for various reasons:
- Upload new firmware
- Debugging
- Transferring files to the microSD card (unless a webserver is used).
- Transferring files from the microSD card to the PC (unless a webserver is used).

The enclosure will be typically closed.

## Options Considered

1. USB C panel mount connector into the enclosure
2. Removing the bottom plate of the enclosure to insert a USB C cable directly.

## Pro and Cons

| Property | Option 1 | Option 2 | Comment |
| -- | -- | -- | -- |
| Time to connect | ++++ | ----- | 
| Rigidity | -- | ++ |
| Cost | -- | ++ |
| Labour/woodworking | -- | ++ |

## Decision

Option 1.

Despite removing the bottom plate has more cons, the time to connect outweighs removing the bottom plate every time the USB of the ESP32 needs to be accessed from a PC.

## Consequences

- A USB C panel mount connector need to be installed into the enclosure.
- A short USB C cable will connect the ESP32 USB C connector to the inside USB C panel mount connector.

## See also

- [ESP32 S3 PIN SELECTIONS](../CorePcb/MicroController/PinSelection.md)
- [CORE PCB CONNECTORS](../CorePcb/Connectors.md)
- [UART PROTOCOL](../../3%20Software/Framework/UartProtocol.md)
