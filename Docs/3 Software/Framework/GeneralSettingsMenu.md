# General Settings Menu

## Purpose

This document describes the menu in M27 for the general settings.
General settings belong to the device, not to one application.
They are stored in NVS by `M20::Nvs::NvsSettings`, not on the MicroSD card.

Application settings stay in `S060_SelectPreset`, `S061_SelectSetting` and
`S062_EditSetting`. See [Presets and Settings](PresetsAndSettings.md).

## Where the menu starts

The general settings menu is reached from `S010_SelectApplicationType`.
The list gets one extra row at the end:

```
Select Type
  Game
  Demo
  Tool
  Utility
  Settings
```

The menu is available from the start and needs no selected application.
It does not use the application presets.

## States

Two states are added in `M27::States::States::EState`:

| State | Name | Shows |
| ----- | ---- | ----- |
| `S070` | `S070_GeneralSettings` | The list of general settings. |
| `S071` | `S071_EditGeneralSetting` | The name, value and limits of one setting. |

The names fit the `RenderS070` and `RenderS071` placeholders in the renderer.

### S070_GeneralSettings (select setting)

Line 0 shows the title `General settings`.
Lines 1..3 show up to three settings as `Name : Value`.
The selected row is marked. When the list is longer, it scrolls.

Example:

```
General settings
> 7Seg Bright: 7
  Led Bright: 100%
  Buzzer Volume: 50%
```

| Input | Action |
| ----- | ------ |
| Up / Down | Select the previous / next setting. The list wraps. |
| Right / joystick button | Open the selected setting in `S071`. |
| Left / System button | Return to `S010_SelectApplicationType` and save the changed values to NVS. |

Holding Up or Down repeats the selection move with the same timing as the
application settings menu: 500 ms start delay, 200 ms interval.
Holding Left does not delete or reset anything in this version.

A change made in `S071` takes effect at once on the device.
The value is written to NVS when the user leaves `S070`.
The existing periodic NVS sync in `SettingsStates` still runs.

### S071_EditGeneralSetting (edit setting)

Line 0 shows the setting name.
Line 1 shows the value.
Line 2 shows the limits.
Line 3 is empty.

Example:

```
Buzzer Volume
  25%
  (0..50%)
```

| Input | Action |
| ----- | ------ |
| Up / Down | Change the value by the step. |
| Left / Right | No action. The value changes by steps, not by digit. |
| Joystick button | Accept the value, return to `S070`, and keep the new value. |
| System button | Cancel the edit, restore the old value, and return to `S070`. |

The value is clamped to the minimum or maximum when the user accepts it.
Holding Up or Down repeats the change with the same rules as `S062`
(see [Presets and Settings](PresetsAndSettings.md)).

The new value is sent to the hardware while the user changes it, so the
user sees or hears the result directly. When the user cancels, the old
value is sent again. A value that is not accepted is not stored.

## Settings in the first version

These settings are in the menu first. They all exist in NVS or are ready
to add to `NvsSettings`.

| Order | Menu name | NVS key | Type | Range | Step | Default | Apply |
| ----- | --------- | ------- | ---- | ----- | ---- | ------- | ----- |
| 1 | `7Seg Bright` | `7_segments_bri` | `Int` | 0..7 | 1 | 7 | Send the TM1637 brightness to the central panel. |
| 2 | `Led Bright` | `led_strips_bri` | `Int` | 0..100 % | 5 | 100 % | Send the LED strips brightness. |
| 3 | `Buzzer Volume` | `buzzer_volume` | `Int` | 0..50 % | 5 | 50 % | Send the duty cycle to the passive buzzer. |

### Passive buzzer volume

The passive buzzer uses a PWM signal. The volume is set by the PWM duty
cycle, not by an analog level.

- The valid range is 0% to 50%. A square wave is loudest at 50%.
  A higher duty cycle does not make the tone louder. Do not allow values
  above 50%.
- 0% means silent.
- Use steps of 5%, so the range has 11 values: 0%, 5%, 10%, ... 50%.
  Use the menu text `Off` for 0% and show a percentage for the other
  values. This is the same `intZeroText` rule as in `S062`.
- Send the value with `PassiveBuzzerQueueWriter::SendDutyCycle()` for
  `EPassiveBuzzerId::SystemPassiveBuzzer`. The default is 50%
  (`PASSIVE_BUZZER_DEFAULT_DUTY_CYCLE_PERCENTAGE`).
- While the user changes the value in `S071`, play a short preview tone
  (about 100 ms, about 1 kHz) at the new duty cycle. Stop it when the user
  accepts or cancels.
- Applications that have their own `Volume` setting (for example Pong)
  keep that preset setting for their own tones. The general buzzer volume
  applies to system sounds such as start-up feedback and menu feedback,
  and is the default for an application that has no volume setting of its
  own.

## Settings not in the first version

| Setting | Reason |
| ------- | ------ |
| LCD brightness | The LCD2004 hardware does not support dimming yet. |
| Speaker volume (`AmpVolume`) | The I2S speaker is not implemented yet. |
| Microphone volume (`MicVolume`) | The I2S microphone is not implemented yet. |
| WiFi SSID and password | No WiFi feature is implemented yet. |
| Debug flags / log levels | Technical setting, not for normal users. Can go in a service submenu later. |
| Last selected application, view mode, type and tag | Internal menu state, not a user setting. Keep it out of the menu. |

Bluetooth settings are removed from the general settings. Bluetooth does
not work well on the ESP32-S3 for this use. Do not add Bluetooth keys to
`NvsSettings` or to this menu.

## Storage

Keep the existing NVS namespace and keys in `NvsSettings`.
Add one key for the passive buzzer volume:

| Data | Key | Type | Size (bytes) | Default |
| ---- | --- | ---- | ------------ | ------- |
| Passive Buzzer Volume | `buzzer_volume` | `uint8_t` | 1 | 50 |

- `NvsSettings::Read()` reads the key and keeps the default when the key
  is missing. `Sync()` writes the key when the value differs.
- Use `INvsService::ReadUint8` and `WriteUint8`.
- A value above 50 read from NVS is clamped to 50.
- General settings are written when the user leaves `S070`, not on each
  joystick repeat. This limits wear on the NVS flash.

## M27 changes (implemented)

- `States::EState`: `S070_GeneralSettings = 70` and
  `S071_EditGeneralSetting = 71`.
- `M27::States::GeneralSettingsStates` holds the selected setting index,
  the value being edited and the old value for cancel. It uses
  `IApplicationCommands` to read and apply the settings.
- `ApplicationsManager` implements the general settings commands. The
  setters update `NvsSettings` and send the new value to the hardware.
- `States` sends the joystick and System button events for `S070` and
  `S071` to `GeneralSettingsStates`, the same way it does for `S060` to
  `S062`. `States::IsGeneralSettingsSelected()` reports the Settings row
  in `S010`.
- `States::OnJoystickLeft()` and the System button in `S070` save to NVS
  and return to `S010`.
- `StatesRenderer` renders `S070` and `S071` with the existing line and
  item helpers.
- `S010_SelectApplicationType` has the fifth row `Settings`. It opens
  `S070` when the user presses Right or the joystick button on it.

## See also

- [MENU](Menu.md)
- [Presets and Settings](PresetsAndSettings.md)
- [Permanent Storage](PermanentStorage.md)
- [PASSIVE BUZZER (SOFTWARE MODULE)](../SoftwareModules/PassiveBuzzer.md)
