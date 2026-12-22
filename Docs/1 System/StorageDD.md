# STORAGE

## Background

For various reasons storage is needed:
1. System settings
2. Application settings
3. Highscores names and scores
4. I2S Samples (both recording + streaming)

## Options

1. Only NVS
2. NVS + MicroSD card

## Pros and Cons

| Property | Option 1 | Option 2 | Comment |
| -- | -- | -- | -- |
| Highscores | + | +++++ | 
| I2s samples | - | +++++ |

## Decision

Option 2 is selected. 
Highscores and names could fit in NVS but is tricky. 
Samples is impossible in NVS.

## Consequences

A microSD Card needs to be installed.
