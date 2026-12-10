#  Main Power Board PCB

## Power Adapter

There 
A 5V 10A metal cased adapter will be used. Because of polarity protection, a few 1N5819 diodes will be used which will have a voltage reduction of 0.2-0.4V. Therefore, the V-ADJ of the power adapter will be set to 5.2V.

## Power Adapter

The power adapter will be placed in the Main enclosure on the bottom side. Because the PCB will be placed upside down on the top side of the enclosure, there needs to be a wire for 5V/GND (16 AWG) long enough to the sub enclosure and the possibility to open it and lay it aside. The recommended wire length is 40 cm. 

## Overcurrent protection

To prevent overcurrent, three additional fuses (besides the fuse inside the on/off switch) will be used:

1. One 5A fuse for the internal led strips (Main Ledstrips).
2. One 5A fuse for the sub power.
3. One 1A fuse for the logic board and internal components.

Since only fast blow fuses are present, those will be used. Slow blow fuses would be better, but a 5A fast blow should be ok.

Note that the inrush currents for the 2x1000 uf capacitors or the LED strips will not cause the current to go over 5A (for more than a few ms), at least not within 10 ms which is longer than the led strips or capacitor charging.

On the sub only 1 fuse will be needed: 1A for the logic board and internal components of the sub.

The fuses are placed in fuse holders for easy replacement.

Note that the fuse holders are placed away from the edge of the PCB. The reason is that the Main Core PCB will be placed upside down in the enclosure and the fuse holders otherwise will be very close or over the JST-XH connectors of the Main Core PCB.

## Polarity protection

Only polarity protection is used on the (low current) logic 5V/3V3 parts.
The reasons are:

- 1N5819 can only withstand 1A and the high current paths are up to 5A.
- The alternative (MosFet) is too much effort. 
- Unintentional polarity switching is unlikely as a GX16 connector will be used which can only be placed in the plug in one way.

## Wiring

For all high current paths, 1.5mm2 wire will be used. 
For the low current paths (up to 1A), minimum 22 AWG suffices. 
For the internal notification led, minimum 28 AWG suffices.

## Notification LED

The internal notification LED is placed on the 3V3 side and is a green LED of a few mA, a resistor of 1K will be used.

## Pads

On the PCB on the sides terminals are shown, but in reality these are the edge pads of the protoboard, optionally strengthened with a wire soldered over a series of edge pads.

## Soldering

This PCB will be fully hand soldered.
