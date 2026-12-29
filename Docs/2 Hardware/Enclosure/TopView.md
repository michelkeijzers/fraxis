# ENCLOSURE TOP VIEW

## Top View

Below is a top view of the system.

The scale is centimeters.

The length (horizontal layout below) of the system will be around 63 cm. Actually it is 61 + 2 * 0.9 = 62.8 cm, as the thickness of the MDF plates is 9 mm.

The width (vertical layout below) will be around 27 cm: 25 + 2 * 0.9 = 26.8 cm.

```
<-------------------------------- 63 cm --------------------------------------->
┌──────────────────────────────────────────────────────────────────────────────┐
│ ┌──────────────────┐ ┌────────┐ ┌───────┐ ┌───────────┐ ┌──────────────────┐ │
│ │                  │ │Score P1│ │  Time │ │  Score P2 │ │                  │ │
│ │     Player 1     │ └──9x2───┘ └─6.5x2─┘ └──9x2──────┘ │     Player 2     │ │
│ │                  │ ┌────────┐ ┌────────────┐ 3 LEDs   │                  │ │
│ │  16 x 16 Matrix  │ │ Speaker│ │            │ Button   │  16 x 16 Matrix  │ │
│ │                  │ │  Box   │ │  LCD       │  ┌─────┐ │                  │ │
│ │   11.5 x 11.5    │ │  5x5   │ │  10 x 7    │  │ Mic │ │   11.5 x 11.5    │ │
│ │                  │ └────────┘ └────────────┘  └─2x2─┘ │                  │ │
│ └──────────────────┘    F  R   A   X   I   S            └──────────────────┘ │
│  P1                     -  -   -   -   -   -                             P2  |
│   ┌──────────────────────────────────────────────────────────────────────┐   |
│   │                         5 x 72 LED Strips                            │   |
│   │                                                                      │   │
│   │                            52 x 10                                   │   │
│   └──────────────────────────────────────────────────────────────────────┘   │
└──────────────────────────────────────────────────────────────────────────────┘
```

16x16 Matrix
Score: 0.56" 6 digit TM1637, player 1, 2
Time: 0.56"4 digit TM1637
LCD: 2004 LCD display
3 LEDs: 3mm LEDs plus small labels
Button: System button plus small label
P1/P2: 3mm LED for player 1, 2
Mic: Microphone (with small grille)
Speaker: Speaker box with 50 mm speaker with small grill

## Top plate bottom components placement

The following list shows which components are roughly positioned (upside down) at the bottom of the top plate of the enclosure:

All bigger parts can be placed underneath the FRAXIS name part and 5x72 LED strips are. This will then be filled like below. The space available will be 61 x 14 cm (4 cm for the FRAXIS logo and 10 cm for the LED strips).

```
   <-------------------------------- 61 cm -------------------------------->
   ┌─────────────────────┬─────────┬──────────────┬────────────────────────┐
   │    Power Adapter    │  Power  │  Core        │                        │
 9 │      11×8 cm        │  Proto  │  PCB         │                        │
   │──────┬────────┬─────┤  Board  │              │        ┌────────┬──────┤
 5 │HCSR04│Joyst P1│Power│  6×8 cm │  20×14cm     │        │Joyst P2│HCSR04│
   │ 5×5cm│  4×4cm │5x5cm│         │              │        │5x5cm   │5x5cm │
   └──────┴────────┴─────┴─────────┴──────────────┴────────┴────────┴──────┘
    <--5-><---4---><--5-><---10--><------15------><----13-><---4---><--5--->
```

- HCSR04: HC-SR04 proximity sensors
- The remaining two HC-SR04 proxmity sensors will fit underneath the 16x16LED matrices for each player (not show above).
- J+P Plug: Joystick Player 1 panel mount plug + Power IEC320 pluig
- Joyst: Joystick Player 2 panel mount plug 

This shows that all fixed components will fit.

## Air circulation

- Because of installing the power adapter upside down, it's best to use standoffs to keep space between the power adapter and the top plate for air circulation.
- The power proto board and core PCB also will get a small standoff.
- Holes will be drilled near the power adapter, power proto board and core PCB.

## See also

- [ENCLOSURE WOOD SELECTION DD](WoodSelectionDD.md)
- [Main Power Board PCB](../MainPower/BoardPcb.md)
- [LED MATRICES SELECTION DD](../../1%20System/LedMatricesSelectionDD.md)
- [ENCLOSURE VENTILATION HOLES DD](VentilationHoles.md)
- [Fraxis Matrix Logo](../../3%20Software/Applications/Fraxis_matrix_logo.md)
