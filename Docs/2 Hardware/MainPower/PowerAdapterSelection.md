# POWER ADAPTER SELECTION

## Goal

A decent power adapter needs to be selected.

## Background

The main needs are the LED matrices/strips being supported, 2 times 16x16 and 5 50 cm led strips. 

Although the current usage would be huge at full brightness, it is not needed to look directly into an LED at full brightness.

## Current needs

The LED matrix and strips use around 5.2A total, see [Current Consumption DD](../Modules/LED%20Matrices/CurrentConsumptionDD.md).

For additional components, another 2 A should suffice (peak usage is about 1.8 A). 

Thus a 10A supply is sufficient for the average usage. Also note that cheaper power supplies are best to operate below 70% of their capacity, which is 7 A. The peak can reach slightly higher, so 10A is on the edge.

## See also

- [POWER ADAPTER](PowerAdapterCurrentUsage.md)
- [FUSES SELECTION](FusesSelectionDD.md)
- [Main Power Board PCB](BoardPcb.md)
