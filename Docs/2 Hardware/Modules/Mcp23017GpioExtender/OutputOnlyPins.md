# MCP23017 OUTPUT-ONLY PINS (GPA7 / GPB7)

## Goal

Document the MCP23017 limitation for pins GPA7 and GPB7, and check if fraxis is affected.

## Background

The MCP23017 has 16 GPIO pins. The datasheet (rev. D, June 2022, DS20001952) states that GPA7 and GPB7 are **output only** for the MCP23017 (I2C version).

Microchip support explains the cause: the register bits still allow these pins to be set as inputs. But when a level change on such a pin happens during a read, the SDA signal can be corrupted. This can make the I2C bus host fail.

The SPI version (MCP23S17) does not have this limitation. Pins GPA0..GPA6 and GPB0..GPB6 are fully bidirectional on the MCP23017.

## Check in fraxis

`main/M00_System/DeviceSettings.hpp` maps bits 8..15 to port A and bits 0..7 to port B (see `SendInputPinsMask` in `Mcp23017DeviceDriver.cpp`).

| Constant | Bit | Chip pin | Direction | OK? |
| --- | --- | --- | --- | --- |
| `MCP23017_BIT_PLAYER_2_JOYSTICK_BUTTON` | 15 | GPA7 | Input | **No** (output only) |
| `MCP23017_BIT_SYSTEM_BUTTON` | 7 | GPB7 | Input | **No** (output only) |
| `MCP23017_BIT_PLAYER_1_JOYSTICK_UP` | 8 | GPA0 | Input | Yes |
| `MCP23017_BIT_PLAYER_1_JOYSTICK_DOWN` | 9 | GPA1 | Input | Yes |
| `MCP23017_BIT_PLAYER_1_JOYSTICK_BUTTON` | 10 | GPA2 | Input | Yes |
| `MCP23017_BIT_PLAYER_1_JOYSTICK_LEFT` | 11 | GPA3 | Input | Yes |
| `MCP23017_BIT_PLAYER_2_JOYSTICK_UP` | 12 | GPA4 | Input | Yes |
| `MCP23017_BIT_SETUP_LED` | 13 | GPA5 | Output | Yes |
| `MCP23017_BIT_PLAYER_1_JOYSTICK_RIGHT` | 14 | GPA6 | Input | Yes |
| `MCP23017_BIT_PLAYER_2_JOYSTICK_RIGHT` | 0 | GPB0 | Input | Yes |
| `MCP23017_BIT_PLAYER_2_JOYSTICK_LEFT` | 1 | GPB1 | Input | Yes |
| `MCP23017_BIT_PLAYER_2_JOYSTICK_DOWN` | 2 | GPB2 | Input | Yes |
| `MCP23017_BIT_PLAYER_2_LED` | 3 | GPB3 | Output | Yes |
| `MCP23017_BIT_PLAYER_1_LED` | 4 | GPB4 | Output | Yes |
| `MCP23017_BIT_SELECT_LED` | 5 | GPB5 | Output | Yes |
| `MCP23017_BIT_PAUSE_LED` | 6 | GPB6 | Output | Yes |

## Conclusion

fraxis is affected. Two inputs use the output-only pins:

- Player 2 joystick button on GPA7 (bit 15).
- System button on GPB7 (bit 7).

All five LEDs (outputs) are on bidirectional pins, so they are safe.

`DeviceSettingsValidator` has no check for this rule.

## Possible fix

Swap bits 15 and 7 with two LED bits, for example bit 13 for GPA7 and bit 3 for GPB7. Then update the wires in the KiCad schematic and PCB to match. Also add a check in `DeviceSettingsValidator` to reject input bits 7 and 15. No code or schematic change is made yet.

## See also

- [MCP23017 INPUT PULL-UP RESISTORS DD](InputPullupResistorsDD.md)
- [MCP23017 LEDs Resistors](LedsResistorsDD.md)
- [MCP23017 INTERRUPTS DD](InterruptsDD.md)
- [GPIO EXPANDER SELECTION](../../../1%20System/GpioExpanderSelectionDD.md)
- Microchip MCP23017 datasheet: https://ww1.microchip.com/downloads/aemDocuments/documents/APID/ProductDocuments/DataSheets/MCP23017-Data-Sheet-DS20001952.pdf
- Microchip support article "GPA7 & GPB7 Cannot Be Used as Inputs In MCP23017": https://support.microchip.com/s/article/GPA7---GPB7-Cannot-Be-Used-as-Inputs-In-MCP23017
