# SUB ENCLOSURE

## Goal

Finding out if a Sub enclosure next to the Main enclosure would be useful.

## Background

In case of a sub enclosure (Sub), it would contain:
- 5x72 LED matrix
- 4 x HC-SR04 distance sensors
- optionally I2s speaker and microphone
- some LEDs

##  Options Considered

1. Keeping a single enclosure
2. Adding a sub enclosure.

##  Pros and Cons

| Property | Option 1 | Option 2 | Comment |
| -- | -- | -- | -- |
| Faster development of a full product | + | +++ | 
| CPU Distribution | + | +++ |
| Less hardware collisions | + | ++ |
| Less ESP pin filling | + | +++ |
| Easy communication | +++++ | + | *1
| Power Passing | +++++ | ++ | 1: No cable needed
| UART service | +++++ | ++ | 1: No (additional) UART needed
| PCB creation | +++ | ++ | 1: Only one PCB needed

*1: Using ESP-NOW would create other issues.

## Decision

Option 1

Since all modules and functionality can be connected to a single ESP32 S3, 
No sub enclosure will be designed, because the cons are larger than the pros.

## Consequences

It is problematic to power the ESP32 both from the USB cable and via the 5V pin.

## See also

- [ENCLOSURE TOP VIEW](../2%20Hardware/Enclosure/TopView.md)
- [ENCLOSURE CONSTRUCTION MATERIALS DD](../2%20Hardware/Enclosure/ConstructionMaterialsDD.md)
- [Main Power Board PCB](../2%20Hardware/MainPower/BoardPcb.md)
