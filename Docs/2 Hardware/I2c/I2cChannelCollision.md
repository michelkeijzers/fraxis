# I2C Channel Collision

## Goal

Finding out if there are channel collisions.

## Description

The following components are used on the I2c bus:

| Component |  I2C Address | Range
|-----------|-------------|---------
| MCP23017  | 0x20        | 
| LCD2004   | 0x27        | 
| DS3231    | 0x68        | 

No need for range checking as all default addresses are unique.