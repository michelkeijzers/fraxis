#  Main Power Board PCB

## Power Adapter

A 5V 10A metal cased adapter will be used. Polarity protection uses MOSFETs for the high current 5 V lines (LED matrices), with a negligible voltage drop. A few 1N5819 diodes will be used for the low current 5 V lines, with a voltage reduction of 0.2-0.4 V. Therefore, the V-ADJ of the power adapter will be set to 5.2 V.

## Power Adapter

The power adapter will be placed in the Main enclosure on the bottom side. Because the PCB will be placed upside down on the top side of the enclosure, there needs to be a wire for 5V/GND (1.5 mm², about 16 AWG) long enough for the power adapter and the possibility to open the enclosure and lay the top plate aside. The recommended wire length is 40 cm. 

## Wires from the 220V to 5V adapter

For all high current paths, 1.5mm2 wire will be used. 
For the low current paths (up to 1A), minimum 22 AWG suffices. 
For the internal notification led, minimum 28 AWG suffices.

## Pads

See  [Edge Pads or Terminal Blocks DD](EdgePadsOrTerminalBlocksDD.md)

## Overcurrent protection

See [Fuses Selection DD](FusesSelectionDD.md).

## Polarity protection

See [Polarity Protection DD](PolarityProtection.md).

## Notification LED

The internal notification LED is placed on the 3V3 side and is a red 3 mm LED, a resistor of 330 Ω will be used.

## Soldering

This PCB will be fully hand soldered.

# LED

A power LED will show that the power board is active and working. It will be connected to the 3V3 line, so the conversion from 5V to 3V3 will be checked. 

Since the LED is normally not visible, the current should be minimal.
Also since 3V3 is relative close to the forward voltage of a LED of certain colors, a low forward voltage led is used, a 3mm red LED. 

Such LED has a forward voltage between 1.8 and 2.0 V, thus average 1.9 V.
A current of around 5mA is wanted to have it reasonably visible.

When using a 330Ω resistor, this results in:

| Forward voltage (Vf) | Resistor (Ω) | Current (mA) 
| -- | -- | --
| 1.8 | 330 | 4.55
| 1.9 | 330 | 4.24
| 2.0 | 330 | 3.94

## See also

- [POWER ADAPTER SELECTION](PowerAdapterSelection.md)
- [3V3 Power](3V3Power.md)
- [POWER ADAPTER](PowerAdapterCurrentUsage.md)
