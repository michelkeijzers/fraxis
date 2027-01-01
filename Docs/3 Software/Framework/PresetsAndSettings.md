# Presets and Settings

## Purpose

This document describes how an application stores its user configurable data.

An application has presets. A preset is a complete set of settings for that application.
A preset has settings. Each setting has a type and a value. The application defines its own settings.

The menu lets the user select, add, rename, delete and edit presets. It also lets the user change the settings of the selected preset.

## Model

```
Application (firmware: name, tags, version, settings schema)
  |
  +-- Preset 1..8 (name, last used flag)
  |     |
  |     +-- Settings (complete set, fixed order)
  |     +-- Highscores (games only)
  |
  +-- Preset ...
```

* The **application** lives in firmware. It defines the settings schema of its presets.
* A **preset** belongs to exactly one application. A preset has a name and a full set of setting values.
* A **setting** belongs to a preset. Each setting has a type, a value and, when applicable, a range.

Each application has at least one preset. Without fixed presets, the first preset has the name `Default`.
The user can change this name.

The last selected preset of each application is stored. When the application starts, it uses this preset.
If no stored preset exists, the application uses its first preset.

## Setting types

There are five setting types. Every setting in every application uses one of them.

| Type | Value | Display | Stored as |
| ---- | ----- | ------- | --------- |
| `Int` | Whole number. Optional minimum, maximum, step and text for 0. | Decimal text, or the text for 0 | Signed 32-bit integer |
| `Float` | Number with decimals. Optional minimum, maximum and step. | Text with a fixed number of decimals | 32-bit float |
| `String` | Text with a maximum length. | Text | Length byte + characters |
| `Bool` | `Off` or `On`. | `Off` or `On` | One byte (0 or 1) |
| `Enum` | One value from a fixed list. | The name of the value | One byte (index in the list) |

### Application specific data

The application defines the following for each setting:

* The name shown in the menu. The maximum length is 16 characters.
* The type.
* The default value.
* For `Int` and `Float`: the minimum, the maximum and the step.
  An `Int` setting can also define `intZeroText`. When the value is 0, the menu shows this text instead of `0`, for example `Unlimited` or `Off`.
* For `String`: the maximum length.
* For `Bool`: the text for the two values. The default texts are `Off` and `On`.
* For `Enum`: the number of values, and for each value the name shown in the menu and the value used by the application.
  The names and the values of an enum are specific to the application.

Enum names have a maximum length of 16 characters. An enum has at most 255 values.

The settings schema is part of the application in firmware. It is not stored on the SD card.
Each stored setting value is stored with its name and type. Loading matches values by name,
so the order of the schema does not matter. A stored value without a matching setting is skipped.
A setting without a stored value keeps its default value.

### Fixed presets in firmware

An application can define fixed presets in firmware. A fixed preset has a fixed name and
fixed setting values. Fixed presets come before the user presets in the preset list.
When no fixed preset has the name `Default`, the list also starts with a user preset
named `Default`.

Define fixed presets in the schema of the application, for example:

```cpp
const std::array<M20::Settings::FixedSettingValue, 2> FAST_VALUES{{
    M20::Settings::MakeFixedIntValue("Target Score", 10),
    M20::Settings::MakeFixedEnumValue("Ball Speed", 2) }};

const std::array<M20::Settings::FixedPresetDefinition, 1> FIXED_PRESETS{{
    { "Fast", FAST_VALUES } }};

static const SettingsSchema pongSchema{ PONG_DEFINITIONS, FIXED_PRESETS };
```

Use `MakeFixedIntValue`, `MakeFixedFloatValue`, `MakeFixedStringValue`,
`MakeFixedBoolValue` and `MakeFixedEnumValue`. Values are applied by setting name.
Fixed presets are read-only in the menu: the user cannot edit, rename or delete them.
Hold Right copies a fixed preset to a new user preset. The user preset has the same
values and can be edited. Updates to the fixed preset in firmware take effect after
loading the stored file. Highscores of a fixed preset are kept.

#### Fixed presets of Pong

Pong has two fixed presets: `Classic` and `Turbo`.

| Setting | Classic | Turbo |
| ------- | ------- | ----- |
| `Target Score` | 11 | 10 |
| `Max Lives` | Unlimited | Unlimited |
| `Timed` | Off | Off |
| `Ball Speed` | Medium | High |
| `Paddle Size` | Medium (2 px) | Small (1 px) |
| `Sound Enabled` | On | Off |
| `Volume` | 100% | 100% |
| `Brightness` | 100% | 100% |

#### Fixed presets of AutoRun

AutoRun has two fixed presets: `Standard` and `Clock`.

| Setting | Standard | Clock |
| ------- | -------- | ----- |
| `Speed` | 1.0 | 1.0 |
| `Demo Mode` | Random | Clock |
| `Show Clock` | On | On |
| `Sound Enabled` | On | On |
| `Volume` | 100% | 100% |
| `Brightness` | 100% | 100% |

In both applications the fixed presets come first in the preset list.
A user preset named `Default` follows them.

### Output factors

Brightness and buzzer volume are system settings. They are stored in NVS and
apply to every application. See [System Settings Menu](SystemSettingsMenu.md).

Each application preset also has these output factor settings:

| Setting | Type | Range | Step | Default | Meaning |
| ------- | ---- | ----- | ---- | ------- | ------- |
| `Sound Enabled` | `Bool` | Off or On | 1 | On | Sound switch for the application. |
| `Volume` | `Int` | 0..200% | 10 | 100% | Percentage of the system `Buzzer Volume`. |
| `Brightness` | `Int` | 0..200% | 10 | 100% | Percentage of the system `7Seg Bright` and `Led Bright`. |

`Volume` and `Brightness` use `intZeroText` `Off`. The effective hardware
value is `round(system value * factor / 100)`, clamped to the hardware range.
A factor of 0% is off, 100% uses the system value and 200% doubles it up to
the hardware maximum. Sound is off when either system or application
`Sound Enabled` is Off. The application stores the factors in its preset;
`ApplicationsManager` applies the effective values and the application does
not send its own brightness or buzzer duty cycle. Pong and AutoRun define
these three settings in their schemas and fixed presets.

## Presets in the menu

The menu has these states for presets and settings:

| State | Name | Shows |
| ----- | ---- | ----- |
| `S060` | Select preset | The list of presets of the selected application. |
| `S061` | Select setting | The list of settings of the selected preset. |
| `S062` | Edit setting | The name and value of one setting. |

The states `S900_SettingInteger` and `S902_SettingEnum` in `States.hpp` are placeholders for typed editing.
They are replaced by `S062`, which handles all five types.

### Select preset (S060)

The header shows the application name. The list shows the preset names.
The selected preset is marked. The preset marked as last used has a suffix.

| Input | Action |
| ----- | ------ |
| Up / Down | Select the previous / next preset. |
| Right / joystick button | Open the settings of the selected preset (`S061`). This preset becomes the last used preset. |
| Left / System button | Return to `S040_ApplicationMode`. |
| Hold Right 0.5 s | Add a preset. |
| System button | Open the name editor for the selected preset. |
| Hold Left 0.5 s | Delete the selected preset. Hold Left again to confirm. |

Rules:

* **Add**: creates a copy of the selected preset. The name is `Preset N`, where N is the first free number.
  The name editor opens directly for the new preset. The maximum number of presets is 8. If the list is full, the menu shows `Presets full`.
* **Rename**: opens a name editor for the selected preset. The name has 1 to 8 characters.
  The characters are A-Z, a-z, 0-9, space and `-`. The name must be unique within the application.
  A fixed preset cannot be renamed.
* **Delete**: asks for confirmation. After confirmation the preset is removed.
  The preset marked as last used cannot be deleted. Select another preset first.
  A fixed preset cannot be deleted.
* **Fixed preset**: cannot be edited, renamed or deleted. Hold Right adds an editable copy.
  Select a fixed preset with Right or the joystick button to use it in the application.
In the name editor, Up/Down changes a character, Left/Right moves the cursor, the joystick button saves and the System button cancels.
* A new or renamed preset is stored when the menu is left or when another preset is selected.

### Select setting (S061)

The header shows the preset name. The list shows the setting names with their current value, for example:

```
Default
> Max Lives     : 3
  Speed Mode    : Normal
  Music         : On
  Player Name   : MICHEL
```

| Input | Action |
| ----- | ------ |
| Up / Down | Select the previous / next setting. |
| Right / joystick button | Edit the selected setting (`S062`). |
| Left / System button | Return to `S060_SelectPreset` and store the changed values. |

Settings that are fixed for the application, or that depend on another setting, are shown but cannot be selected.
An example is `Player 2 Name` when `Players` is `1`.

### Edit setting (S062)

The header shows the setting name. Line 1 shows the value. Line 2 shows the limits or the enum position, for example:

```
Max Lives
  3
  (1..10)
```

| Type | Up / Down | Left / Right | Joystick button |
| ---- | --------- | ------------ | --------------- |
| `Int` | Change the value by the step. | Move the cursor by one digit. | Accept the value. |
| `Float` | Change the value by the step. | Move the cursor by one digit. | Accept the value. |
| `String` | Change the character. | Move the cursor. | Accept the value. |
| `Bool` | Toggle `Off` / `On`. | No action. | Accept the value. |
| `Enum` | Select the previous / next value. The list wraps. | No action. | Accept the value. |

The System button cancels the edit and restores the old value.
When the user accepts a value outside the minimum or maximum, the value is clamped to the nearest limit.
For an `Int` setting with `intZeroText`, value 0 shows that text, for example `Unlimited` or `Off`.
Up or Down then changes 0 to the first value allowed by the step.

## Changing a value by holding the joystick

Holding Up or Down repeats the change. The repeat speed depends on the number of possible values of the setting.

| Number of possible values | Behaviour |
| ------------------------- | --------- |
| Less than 10 | The value changes by the step value on every repeat. For `Int` with step 1 this is plus or minus one. |
| 10 or more | The value changes by the step value at first. When the joystick is held longer, the step grows. |

The repeat timing is:

| Time since the joystick moved | Change for less than 10 values | Change for 10 or more values |
| ----------------------------- | ------------------------------ | ---------------------------- |
| 0.0 s to 0.5 s | No repeat (one change on the first move). | No repeat. |
| 0.5 s to 1.5 s | One step every 0.2 s. | One step every 0.2 s. |
| 1.5 s to 2.5 s | One step every 0.2 s. | 2 steps every 0.2 s. |
| 2.5 s and longer | One step every 0.2 s. | 10 steps every 0.2 s. |

* For `Int` and `Float`, one step is the step value of the setting.
* For `Enum`, one step is one value in the list. The list wraps around.
* `Bool` has 2 values, so it always changes by one value per repeat. It toggles `Off` / `On`.
* For `String`, the cursor repeats on Left and Right. Up and Down change the character by one position.
* The change stops at the minimum and maximum of the setting.

The joystick input profile for the menu uses `RepeatLongPress` with a `repeatIntervalMs` of 200 ms and a
`longPressStartMs` of 500 ms. See `M20_Applications/Inputs/InputProfiles.cpp`.

## Storage and saving

The preset data is stored on the MicroSD card in `/apps/app_XX.bin`. See
[Permanent Storage](PermanentStorage.md) for the file layout.

* A changed setting value is written to the SD card directly when the user accepts it in `S062`. Leaving `S061` to `S060` does not write again when nothing changed.
* The last selected preset index is written when the preset is selected, added, renamed or deleted, and when the application starts.
* A change is not written to the SD card on every joystick repeat. This limits wear on the SD card.
* A file is written in chunks of at most 512 bytes. The next chunk is sent only after the previous chunk gets status `Ok`. This prevents overflow of the 4-message SPI output queue when a file needs more than 4 chunks.
* If new data for the same application arrives during a write, the latest data is written again after the last chunk.
* A store for another application is kept pending and starts when the current write is complete. Pending applications are written one after the other.
* A write error is retried two times. If it still fails, the application stays marked as not saved, and other pending applications continue.
* Resetting the highscores of an application clears the highscores of all its presets. Presets, names and settings stay. The file is written again. When the file is not loaded yet, it is loaded first.
* If no SD card is present, the menu shows `No SD card`. The settings stay at their default values for this session.

## Changes to other documents

### ApplicationData.md

* The `Presets` section states the maximum of 8 presets, the name rules and the stored last used preset.
* The `Settings` section states the five setting types and that the application defines the schema.
* A new section `Setting types` points to this document.

### PermanentStorage.md

* The application file layout changes to format version 2. It holds a list of preset records instead of one preset.
* The file can be larger than one 512-byte SPI chunk and is read and written in chunks.
* Writes use flow control: one chunk is sent at a time and the next chunk follows after the `Ok` status of the previous chunk.
* The settings block stores each setting value with its name and type, so values are matched by name instead of by schema position.

### Menu.md

* The `Settings` row in S040 points to `S060_SelectPreset`, not to `S050_Highscores`.
* A new section describes `S060`, `S061` and `S062`, the preset actions and the joystick repeat rules.

### MicroSdAndNvsStorage.puml

* The class layout matches format version 2: an application file has a list of 1 to 8 preset records.
* The preset and highscore offsets are relative to the start of the record.
* A `SettingsBlock` holds the setting values with their names and types. The schema is in firmware.

## See also

- [Application Data](ApplicationData.md)
- [Permanent Storage](PermanentStorage.md)
- [MENU](Menu.md)
- [Modules](Modules.md)
