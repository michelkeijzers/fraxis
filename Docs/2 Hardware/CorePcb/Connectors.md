# CORE PCB CONNECTORS

## Goal

Finding out which connectors to use on the core PCB.

## Background

For many external modules and e.g. joysticks, connectors are needed on the PCB.

## Options

1. Edge Pads
2. JST-XH
3. Terminal blocks

Note that all currents are pretty low (upto a few 100 mA)

## Pros and Cons

| Property | Option 1 | Option 2 | Option 3 | Comment |
| -- | -- | -- | -- |
| Property | + | + |  *1
| PCB space | +++++ | +++ | + 
| Cost | +++++ | +++ | +
| Soldering easiness | +++ | +++ | +++
| Current | ++ | ++ | +++++
| Safety | + | ++ | +++++

## Decision

Option 1 is selected, because PCB space is very important, needing many signals to be exported.

Except for the 3.3V, 5V and GND, a terminal block is needed.
For these signals, safety is of more importance than plain signals.

## Consequences

Edge pads and one terminal black need to be installed.
