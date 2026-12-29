#  Main Power Board PCB

## Power Adapter

There 
A 5V 10A metal cased adapter will be used. Because of polarity protection, a few 1N5819 diodes will be used which will have a voltage reduction of 0.2-0.4V. Therefore, the V-ADJ of the power adapter will be set to 5.2V.

## Power Adapter

The power adapter will be placed in the Main enclosure on the bottom side. Because the PCB will be placed upside down on the top side of the enclosure, there needs to be a wire for 5V/GND (16 AWG) long enough to the sub enclosure and the possibility to open it and lay it aside. The recommended wire length is 40 cm. 

## Wires from the 220V to 5V adapter

For all high current paths, 1.5mm2 wire will be used. 
For the low current paths (up to 1A), minimum 22 AWG suffices. 
For the internal notification led, minimum 28 AWG suffices.

## Pads

See  [Edge Pads or Terminal Blocks DD](EdgePadsOrTerminalBlocksDD.md)

## Overcurrent protection

See [Fuses Selection DD](FusesSelectionDD.md).

## Polarity protection

See [Polarity Protection DD](PolarityProtectionDD.md).

## Notification LED

The internal notification LED is placed on the 3V3 side and is a green LED of a few mA, a resistor of 1K will be used.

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
