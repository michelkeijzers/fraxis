# MENU

Application menu (after selection)

| **StateName** | **State** | **Visible In <br/> Application State** | **Trigger** | **New Application State** | **Comments** |
| ----------------------------------------------------------- | ------------------------------------------------------- | -------------------------------------------------------------- | ----------------------------------------------------------- | ---------------------------------------------------- | ------------------------------------------------------- |
| Start                                                       | S040                                                    | Idle (initial)                                                 | Right                                                       | Running                                              | —                                                       |
| Running                                                     | S040                                                    | Running                                                        | System                                                      | Resume                                               | System‑initiated pause                                  |
| Resume                                                      | S040                                                    | Paused                                                         | Right                                                       | Running                                              | —                                                       |
| Quit                                                        | S040                                                    | Paused                                                         | Right                                                       | Confirm                                              | —                                                       |
| Settings                                                    | S040                                                    | Idle                                                           | Right                                                       | S060                                                 | Select preset, see below                                |
| HighScores                                                  | S040                                                    | Idle                                                           | Right                                                       | S050                                                 | —                                                       |
| UnFavorite/Favorite                                         | S040                                                    | Idle                                                           | Right                                                       | —                                                    | —                                                       |
| Reset Settings                                              | S040                                                    | Idle                                                           | Right                                                       | —                                                    | Resets the settings of all presets to their default values; preset names, presets and highscores stay. |
| Reset Highscores                                            | S040                                                    | Idle                                                           | System                                                      | Confirm                                              | Clears the highscores of all presets; presets and settings stay. Press the joystick button again to confirm. |
| Reset # Started                                             | S040                                                    | Idle                                                           | System                                                      | Confirm                                              |
| Reset Last St.Time                                          | S040                                                    | Idle                                                           | System                                                      | Confirm                                              |

Settings S060, S061, S062

* S060 Select preset: the list of presets of the selected application. Up/down selects a preset. Short Right opens the settings (S061) and marks the preset as last used. Left returns to S040. Hold Right 0.5 s adds a copy of the selected preset and opens the name editor for it directly. System opens the name editor: up/down changes a character, left/right moves the cursor, the joystick button saves, System cancels. Hold Left 0.5 s deletes the selected preset; hold Left again to confirm. The last used preset cannot be deleted.
* S061 Select setting: the setting names and current values of the selected preset. Right edits the setting (S062). Left or System stores the values and returns to S060.
* S062 Edit setting: line 1 shows the value, line 2 shows the limits or the enum position. Up/down changes the value, left/right moves the cursor for Int, Float and String, the joystick button accepts, the System button cancels. An Int setting can show a text for value 0, for example Unlimited or Off. Up/down then changes 0 to the first allowed value.
* Holding Up or Down repeats the change. With less than 10 possible values the value changes by one step. With 10 or more values the step grows when the joystick is held longer: one step for the first 1.5 s, then 2 steps, then 10 steps per 0.2 s.
* Settings have a type: Int, Float, String, Bool or Enum. Enum names and values are defined per application. See [Presets and Settings](PresetsAndSettings.md).

System Settings S070, S071

* Reached from `S010_SelectApplicationType` through the `Settings` row. These settings are for the device, not for one application; they are stored in NVS. See [System Settings Menu](SystemSettingsMenu.md).
* S070 System settings: the list of system settings (7-segment brightness, LED strips brightness, passive buzzer volume, sound enabled, LCD backlight, reset defaults). The six rows scroll in the three visible rows. Up/down selects, right or joystick button edits the setting (S071) or asks confirmation for Reset Defaults, left or System returns to S010 and saves the changed values.
* S071 Edit system setting: up/down changes the value by the step, left/right has no action, the joystick button accepts and returns to S070, the System button cancels, restores the old value and returns to S070. A changed value applies to the hardware at once, also in applications. 7-segment brightness applies to all three displays and LED brightness to all LED panels.
* Passive buzzer volume is a PWM duty cycle of 0% to 50% (0% is Off, 50% is loudest), with steps of 5%. Sound Enabled is Off or On and mutes the buzzer when Off. Lcd Backlight turns the LCD2004 backlight Off or On; it is not scaled by application factors. Applications scale the other system values with their per-preset Volume and Brightness factors (0% to 200%, steps of 10%, default 100%). Reset Defaults asks confirmation with `Press again: confirm`; after confirmation all five system settings return to their defaults, apply to the hardware and are saved in NVS. Up/down cancels and moves the selection; left or System cancels and stays in S070. Reset keeps application presets, settings, highscores, log levels and the last selected menu state. Bluetooth settings are removed.

High Scores S050

* Lists up to 10 scores per application: `> Name    :    12345` (name 8 characters, score right aligned in 9 digits, clamped on 999.999.999).
* Messages on line 1: `Loading...`, `No SD card`, `Read error`, `No highscores`.
* Up/down selects an entry, left returns to S040.

Player initials S903

* Shown after quitting a game that handed over a score (`Game::ReportHighscore`).
* Line 0: `Enter initials`, line 1: 3 characters, line 2: `^` under the selected character, line 3: `Score: <score>`.
* Up/down changes the character (A-Z, 0-9, space), left/right moves the cursor, joystick button stores the score and returns to S040.
* System button cancels and returns to S040 without storing the score.

Player Setup S080

## See also

- [RTOS](Rtos.md)
- [Modules](Modules.md)
- [Permanent Storage](PermanentStorage.md)
- [See also](Diagnostics.md)
