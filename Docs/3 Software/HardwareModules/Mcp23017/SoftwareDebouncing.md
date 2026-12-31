# MCP23017 SOFTWARE DEBOUNCING

For the following items, software debouncing need to be implemented:
- System button: likely a relative long software bouncing time
- Joystick micro switches: likely a low software bouncing time (2-3 ms).

## Input pins

The MCP23017 has two pins that are output only: GPA7 and GPB7. Do not read these pins as button inputs and do not enable their interrupts. Use only GPA0-GPA6 and GPB0-GPB6 for buttons and joysticks.

See [MCP23017 INPUT PULL-UP RESISTORS DD](../../../2%20Hardware/Modules/Mcp23017GpioExtender/InputPullupResistorsDD.md) for the input pin map.

## See also

- [MCP23017 INPUT PULL-UP RESISTORS DD](../../../2%20Hardware/Modules/Mcp23017GpioExtender/InputPullupResistorsDD.md)
- [MCP23017 LEDs Resistors](../../../2%20Hardware/Modules/Mcp23017GpioExtender/LedsResistorsDD.md)
- [JOYSTICKS SELECTION](../../../2%20Hardware/Modules/Joysticks/Selection.md)
- [ESP32 S3 PIN SELECTIONS](../../../2%20Hardware/CorePcb/MicroController/PinSelection.md)
