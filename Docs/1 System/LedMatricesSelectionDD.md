# LED MATRICES SELECTION DD

## Goal

Select which LED matrices will be installed.

## Background

The main game elements is one or more LED matrices.

## Options

1. 8x8 RGB 
2. 8x16 RGB
3. 16x16 RGB
4. 8x32 RGB
5. LED Strips

## Pros and Cons

Too many possibilities, see decision.

## Decision

For variety and best of both worlds, two types will be used:

- 16x16 premade WS2812 board. 
  One per player (which does not mean there will be games using just one 16x16 matrix). 
  Reasons:
    - A square matrix is very easy for games. 
    - No need to rotate for horizontal/vertical oriented games
    - A premade board is easy to install.
- 5x72, made by 5 times 50 cm 144 leds/m WS2812 led strips in aluminium holders.
  Reasons:
  - LED strips are available/present in inventory already.
  - 72 LEDs means a lot of space in one direction for shooting or racing games with a lot of space in one direction.
  - Suitable for horizontal and vertical oriented games.
  - WS2812(B) is good enough as the physical working condition is indoors.
  - Five LED strips mean that there is a middle lane with two side lanes.

## Consequences

- The three LED matrices will be installed and will up quite some space in the enclosure.
- The length of the enclosure will be around 55 cm as the width of the 5x72 LED matrix will be already 50 cm excluding connection points at the begin/end.
