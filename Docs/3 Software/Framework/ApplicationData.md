# Application Data

## See also

See PermanentStorage.md for a detailed description how the above data is stored.

## Applications

There will be many applications on the system.

The last executed application is stored to the user can easily select/sort by it.
The amount of executions per application is stored so the user can easily select/sort by it.

## Hierarchy 

The hierachy is shown in applications_data_hierarchy.puml

## Menu Application

The menu is a special application that is active from the start and has application number 0.
It can launch or pause another application, and when that application stops or pauses, execution is
returned to the Menu application.

## Versions

An application can have multiple versions (upto 256, but typically 1 or a few).

## Application Type

Applications are divided in four categories:

* Games: games of all kind.
* Demos: interactive or non-interactive demos showing the capabilities of the device.
* Tools: useful applications for the user, such as a clock, countdown alarm etc.
* Utilities: applications used for setup, diagnosing, measuring and debugging the system.

## Tags

Each application has (multiple) tags, and tags are hardcoded in the application.
Some tags are specific to certain application types.

Tags are used to filter the applications for easy selection by the user.

## Presets

Each application has presets. A preset has a name and contains a complete set of settings for that application.

An application has at least one and at most 8 presets. The first preset is named `Default`.
A preset name has 1 to 8 characters from A-Z, a-z, 0-9, space and `-`, and is unique within the application.

In the menu the user can select, add, rename, delete and edit presets.
A new preset is a copy of the selected preset. The preset marked as last used cannot be deleted.

The last selected preset for each application is stored, so the user can easily select the last executed preset.
When no stored preset exists, the first preset is used.

## Settings

Each preset has settings which are specific for a game, or even game version.
Settings can be e.g. HitPoints, Ball Speed, Number of Obstacles etc.

Each setting has one of five types: `Int`, `Float`, `String`, `Bool` or `Enum`.
The application defines the settings schema in firmware: the name, the type, the default value, the limits and the step.
For `Enum` the application defines the value names and the values. These are specific to the application.
Only the setting values are stored. See [Presets and Settings](PresetsAndSettings.md) for the full design.

## Highscores

Only for games, high scores are kept, containing of a name of the player and the score.
Highscores are stored per preset, see [Permanent Storage](PermanentStorage.md).

## Storage

See PermanentStorage.md for a detailed description how the above data is stored.

## See also

- [Permanent Storage](PermanentStorage.md)
- [Modules](Modules.md)
- [Application Ideas](ApplicationIdeas.md)
- [STORAGE](../../1%20System/StorageDD.md)
