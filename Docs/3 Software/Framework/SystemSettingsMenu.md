# System Settings Menu

## Purpose

This document describes the menu in M27 for the system settings.
System settings belong to the device, not to one application.
They are stored in NVS by `M20::Nvs::NvsSettings`, not on the MicroSD card.

Application settings stay in `S060_SelectPreset`, `S061_SelectSetting` and
`S062_EditSetting`. See [Presets and Settings](PresetsAndSettings.md).

## Where the menu starts

The system settings menu is reached from `S010_SelectApplicationType`.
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
| `S070` | `S070_SystemSettings` | The list of system settings. |
| `S071` | `S071_EditSystemSetting` | The name, value and limits of one setting. |

The names fit the `RenderS070` and `RenderS071` placeholders in the renderer.

### S070_SystemSettings (select setting)

Line 0 shows the title `System settings`.
Lines 1..3 show up to three settings as `Name : Value`.
The selected row is marked. When the list is longer, it scrolls.

Example:

```
System settings
> 7Seg Bright: 7
  Led Bright: 100%
v Buzzer Volume: 50%
```

The fourth to sixth rows, `Sound Enabled`, `Lcd Backlight` and
`Reset Defaults`, scroll into view when the selection moves down. The scroll
marker follows the position in the list. `Reset Defaults` is an action row and
shows no value.

| Input | Action |
| ----- | ------ |
| Up / Down | Select the previous / next setting. The list wraps. |
| Right / joystick button | Open the selected setting in `S071`, or ask confirmation for `Reset Defaults`. |
| Left / System button | Return to `S010_SelectApplicationType` and save the changed values to NVS. |

Holding Up or Down repeats the selection move with the same timing as the
application settings menu: 500 ms start delay, 200 ms interval.
Holding Left does not delete or reset anything. Use `Reset Defaults` with
confirmation to restore the defaults.

A change made in `S071` takes effect at once on the device.
The value is written to NVS when the user leaves `S070`.
The existing periodic NVS sync in `SettingsStates` still runs.

### Reset Defaults confirmation

Selecting `Reset Defaults` and pressing Right or the joystick button asks for
confirmation before anything changes:

```
System settings
  Reset Defaults
Press again: confirm
Up/Down: cancel
```

| Input | Action |
| ----- | ------ |
| Right / joystick button | Reset all five system settings to their defaults, apply them and write them to NVS. |
| Up / Down | Cancel the confirmation and move the selection. |
| Left / System button | Cancel the confirmation and stay in `S070`. |

A confirmed reset restores the defaults of `7Seg Bright`, `Led Bright`,
`Buzzer Volume`, `Sound Enabled` and `Lcd Backlight` at once. The hardware
values are applied immediately and the default values are written to NVS.
The reset does not change `log_levels`, the last selected application, view
mode, type or tag, application presets, application settings or highscores.
A value that is changed again after the reset is saved as usual when the user
leaves `S070`.

### S071_EditSystemSetting (edit setting)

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
user sees or hears the result directly. The 7-segment brightness is sent to
all three TM1637 displays. The LED brightness is sent to all LED panels.
The buzzer volume is sent to the passive buzzer. The LCD backlight sends its
on/off state to the LCD2004. When the user cancels, the old value is sent
again. A value that is not accepted is not stored.

## Settings in the menu

| Order | Menu name | NVS key | Type | Range | Step | Default | Apply |
| ----- | --------- | ------- | ---- | ----- | ---- | ------- | ----- |
| 1 | `7Seg Bright` | `7_segments_bri` | `Int` | 0..7 | 1 | 7 | Send the effective TM1637 brightness to all three displays. 0 turns them off. |
| 2 | `Led Bright` | `led_strips_bri` | `Int` | 0..100 % | 5 | 100 % | Send the effective LED brightness to all LED panels. |
| 3 | `Buzzer Volume` | `buzzer_volume` | `Int` | 0..50 % | 5 | 50 % | Send the effective duty cycle to the passive buzzer. |
| 4 | `Sound Enabled` | `sound_enabled` | `On`/`Off` | Off or On | 1 | On | When Off, the effective buzzer duty cycle is 0 and previews are silent. |
| 5 | `Lcd Backlight` | `lcd_backlight` | `On`/`Off` | Off or On | 1 | On | Send the backlight on/off state to the LCD2004. |
| 6 | `Reset Defaults` | - | Action | - | - | - | After confirmation, restore all five settings above to their defaults, apply them and write them to NVS. |

These settings are device-wide. They apply at start-up, also when the stored
key is missing and the default is used, and directly when the user changes
them. The values are clamped to their range when they are read from NVS or set.

### Application factors

An application preset can set three output factors:

| App setting | Range | Step | Default | Meaning |
| ----------- | ----- | ---- | ------- | ------- |
| `Volume` | 0..200 % | 10 | 100 % | Percentage of the system `Buzzer Volume`. |
| `Brightness` | 0..200 % | 10 | 100 % | Percentage of the system `7Seg Bright` and `Led Bright`. |
| `Sound Enabled` | Off or On | 1 | On | Per-application sound switch. |

For an active application, `ApplicationsManager` calculates the effective
value:

```
effective = round(system value * app factor / 100)
```

The result is clamped to the hardware maximum: TM1637 brightness 0..7,
LED brightness 0..100% and passive buzzer duty cycle 0..50%. A factor of 0%
means off (TM1637 brightness 0 sends the display-off command), 100% uses the
system value and 200% doubles it up to the maximum.
The buzzer duty cycle is 0 when either system `Sound Enabled` or the
application `Sound Enabled` is Off. Applications do not send their own
brightness or buzzer duty cycle; the manager applies the effective values at
NVS read, system setting changes, application start and resume. When no
application is active (the menu), the factors are 100% and sound is enabled.
This also restores the system values when an application stops.
`Lcd Backlight` is device-wide and is not scaled by application factors.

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
- The system buzzer volume applies to all buzzer sounds in the device, scaled
  by the active application `Volume` factor. Pong has a `Volume` factor of
  0..200% and a `Sound Enabled` setting. When Pong sound is Off, the manager
  sets the buzzer duty cycle to 0. A volume factor of 0% is also off.
- AutoRun has `Volume`, `Brightness` and `Sound Enabled` factors in its
  preset. Its display output uses the effective brightness; the sound and
  volume factors are ready for audio output such as I2S.
- The buzzer preview in `S071` is silent when system `Sound Enabled` is Off.
  Sound Enabled is also the master switch for later I2S audio.

## Settings not in the first version

| Setting | Reason |
| ------- | ------ |
| LCD brightness dimming | The LCD2004 supports backlight on/off only (`Lcd Backlight`). Brightness dimming is not supported yet. |
| Speaker volume (`AmpVolume`) | The I2S speaker is not implemented yet. |
| Microphone volume (`MicVolume`) | The I2S microphone is not implemented yet. |
| WiFi SSID and password | No WiFi feature is implemented yet. |
| Debug flags / log levels | Technical setting, not for normal users. Can go in a service submenu later. |
| Last selected application, view mode, type and tag | Internal menu state, not a user setting. Keep it out of the menu. |

Bluetooth settings are removed from the system settings. Bluetooth does
not work well on the ESP32-S3 for this use. Do not add Bluetooth keys to
`NvsSettings` or to this menu.

## Storage

Keep the existing NVS namespace and keys in `NvsSettings`.
Use these keys:

| Data | Key | Type | Size (bytes) | Default |
| ---- | --- | ---- | ------------ | ------- |
| 7-Segment Brightness | `7_segments_bri` | `uint8_t` | 1 | 7 |
| LED Strips Brightness | `led_strips_bri` | `uint8_t` | 1 | 100 |
| Passive Buzzer Volume | `buzzer_volume` | `uint8_t` | 1 | 50 |
| Sound Enabled | `sound_enabled` | `uint8_t` | 1 | 1 (On) |
| LCD Backlight | `lcd_backlight` | `uint8_t` | 1 | 1 (On) |

- `NvsSettings::Read()` reads the keys and keeps the default when a key
  is missing. `Sync()` writes a key when the value differs.
- Use `INvsService::ReadUint8` and `WriteUint8`.
- A passive buzzer volume above 50 read from NVS is clamped to 50.
  Sound Enabled and LCD Backlight are stored as 0 (Off) or 1 (On).
- System settings are written when the user leaves `S070`, not on each
  joystick repeat. This limits wear on the NVS flash.
- `Reset Defaults` writes the five default values to NVS immediately after
  confirmation. It keeps `log_levels`, the NVS version and the last selected
  menu state.

## M27 changes (implemented)

- `States::EState`: `S070_SystemSettings = 70` and
  `S071_EditSystemSetting = 71`.
- `M27::States::SystemSettingsStates` holds the selected setting index,
  the value being edited and the old value for cancel. It uses
  `IApplicationCommands` to read and apply the settings.
- `ApplicationsManager` implements the system settings commands. The
  setters update `NvsSettings` and send the effective value to the hardware,
  using the active application factors where applicable. The LCD backlight
  is sent unscaled through `SendLcd2004BacklightEnabled()`. Its
  `ResetSystemSettings()` resets the five settings in `NvsSettings`, applies
  them and syncs them to NVS.
- `NvsSettings::ResetSystemSettings()` restores the five system setting
  defaults in memory. It keeps the log levels and the last selected menu keys.
- `States` sends the joystick and System button events for `S070` and
  `S071` to `SystemSettingsStates`, the same way it does for `S060` to
  `S062`. `States::IsSystemSettingsSelected()` reports the Settings row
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
