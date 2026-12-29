# HC-SR04 VOLTAGE DIVIDER

The HC-SR04 needs a voltage divider for the echo pins, because the HC-SR04 works on 5V and the ESP32 can only handle 3.3V.

Also, for signal integrity a 330Ω resistor is placed. The routing is:

```
 HC-SR04 Echo (5V) ── 330Ω ── 1 kΩ ──┬── x ── ESP32
                                     │
                                    1 kΩ
                                     │
                                    1 kΩ
                                     │
                                    GND
```

The voltage divider is built up by only 1 kΩ resistors because those are available as network arrays as basic parts at JLCPCB.

The resulting voltage is: 
- Upper branch: 330 Ω + 1 kΩ = 1.33 kΩ
- Lower branch: 1 kΩ + 1 kΩ = 2 kΩ

Calculation: 

```
V = 5V * 2 kΩ /(2 kΩ + 1.33 kΩ)
  = 5V * (2 kΩ / 3.33 kΩ)
  = 3.0 V
```
3.0 V is fine for the ESP32 as the logic high value is around 2.5V.
Also 3.0V < 3.3V thus it is 3.3V tolerant.

## See also

- [HC-SR04 ENCLOSURE LOCATION](EnclosureLocation.md)
- [ESP32 S3 PIN SELECTIONS](../../CorePcb/MicroController/PinSelection.md)
- [HC-SR04 MODULES](../../../3%20Software/HardwareModules/HC-SR04/Modules.md)
