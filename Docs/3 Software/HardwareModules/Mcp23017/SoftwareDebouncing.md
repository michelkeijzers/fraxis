# MCP23017 SOFTWARE DEBOUNCING

For the following items, software debouncing is implemented:
- System button: likely a relative long software bouncing time (20 ms default).
- Joystick micro switches: likely a low software bouncing time (3 ms for directions, 5 ms for buttons).

## Input events

Every physical input has its own debounce and gesture state machine in the applications task.
Each input can be `Disabled`, `SinglePress`, `DoublePress`, `LongPress`, or `RepeatLongPress`.
Single press events keep the existing joystick direction, joystick button, and system button callbacks working.
Other gesture events go to `OnInputEvent`.

The I2C input queue carries only physical input messages with the input ID and pressed state.
The menu profile uses single press on all inputs.
When an application starts, resumes, pauses, or stops, the input manager restores the menu profile and lets the active application apply its own settings.
An application can change one input at runtime with `SetInput`.
A change while the input is held cancels pending timers and ignores the input until it is released.

## Input pins

The MCP23017 has two pins that are output only: GPA7 and GPB7. Do not read these pins as button inputs and do not enable their interrupts. Use only GPA0-GPA6 and GPB0-GPB6 for buttons and joysticks.

See [MCP23017 INPUT PULL-UP RESISTORS DD](../../../2%20Hardware/Modules/Mcp23017GpioExtender/InputPullupResistorsDD.md) for the input pin map.

## See also

- [MCP23017 INPUT PULL-UP RESISTORS DD](../../../2%20Hardware/Modules/Mcp23017GpioExtender/InputPullupResistorsDD.md)
- [MCP23017 LEDs Resistors](../../../2%20Hardware/Modules/Mcp23017GpioExtender/LedsResistorsDD.md)
- [JOYSTICKS SELECTION](../../../2%20Hardware/Modules/Joysticks/Selection.md)
- [ESP32 S3 PIN SELECTIONS](../../../2%20Hardware/CorePcb/MicroController/PinSelection.md)
