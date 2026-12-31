# Modules

## Framework modules 

Item | Main  | Sub | Shared 
-- | -- | -- | -- | 
System | M00 | M05 | M09
Composition | M10 | M15 | M19
Applications | M20 | M25 | M29
Menu | M21 | - | - 
Messages | M30 | M35 | M39 
Domain Models | M40 | M45 | M49
Device Models | - | - | M50
Device Drivers | - | - | M60
Windows GDI | M70 | M75 | M79
Diagnostics Monitor | M78 | - | -
Services | - | - | M80
RTos Services | - | - | M81
Helpers  | - | - | M90

\- means: n.a.

Comments:

- M21 Menu is a special application that belongs to the framework to control the LCD to select applications etc.
- M50 Device Models, M60 Device Drivers, M80 Services, M81 RTos Services and M90 Helpers are 100% equal between Main and Sub.

## Application Modules 

Item | Main  | Sub | Shared 
-- | -- | -- | -- | 
Games | M100 | M105 | M109
Demos | M110 | M115 | M119
Tools | M120 | M125 | M129
Utilities | M130 | M135 | M139
Shared | M190 | M195 | M199

Comments:

- Shared code for games are placed in M109, similar for Demos, Tools and Utilities
- Shared code between games, demos, tools and utilities are placed in M190 if only used for Main, in M195 when only used for Sub, and M199 when used for both.

## See also

- [RTOS](Rtos.md)
- [MENU](Menu.md)
- [MEMORY ARENA](MemoryArena.md)
- [Application Data](ApplicationData.md)
- [Permanent Storage](PermanentStorage.md)
- [UART PROTOCOL](UartProtocol.md)
- [Project Sizes](../../4%20ProjectAdministration/ProjectHistory.md)
