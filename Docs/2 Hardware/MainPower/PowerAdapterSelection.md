# POWER ADAPTER SELECTION

## Goal

A decent power adapter needs to be selected.

## Background

The main needs are the LED matrices/strips being supported, 2 times 16x16 and 5 50 cm led strips. 

Although the current usage would be huge at full brightness, it is not needed to look directly into an LED at full brightness.

## Current needs

The LED matrix and strips use around 5.0A total, see [Current Consumption DD](../Modules/LED%20Matrices/CurrentConsumptionDD.md).

For additional components, another 2 A should suffice (peak usage is about 1.8 A). 

Thus a 10A supply is sufficient for the average usage (about 6.3 A). Cheap power supplies are best operated below 70% of their capacity, which is 7 A for a 10A supply. The peak load is about 7.7 A, so it is above that 7 A advice. A 10A supply works, but the peak margin is small.

## See also

- [POWER ADAPTER](PowerAdapterCurrentUsage.md)
- [FUSES SELECTION](FusesSelectionDD.md)
- [Main Power Board PCB](BoardPcb.md)
