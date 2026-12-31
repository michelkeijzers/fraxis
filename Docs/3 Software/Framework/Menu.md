# MENU

Application menu (after selection)

| **StateName** | **State** | **Visible In <br/> Application State** | **Trigger** | **New Application State** | **Comments** |
| ----------------------------------------------------------- | ------------------------------------------------------- | -------------------------------------------------------------- | ----------------------------------------------------------- | ---------------------------------------------------- | ------------------------------------------------------- |
| Start                                                       | S040                                                    | Idle (initial)                                                 | Right                                                       | Running                                              | —                                                       |
| Running                                                     | S040                                                    | Running                                                        | System                                                      | Resume                                               | System‑initiated pause                                  |
| Resume                                                      | S040                                                    | Paused                                                         | Right                                                       | Running                                              | —                                                       |
| Quit                                                        | S040                                                    | Paused                                                         | Right                                                       | Confirm                                              | —                                                       |
| Settings                                                    | S040                                                    | Idle                                                           | Right                                                       | S050                                                 | —                                                       |
| HighScores                                                  | S040                                                    | Idle                                                           | Right                                                       | S050                                                 | —                                                       |
| UnFavorite/Favorite                                         | S040                                                    | Idle                                                           | Right                                                       | —                                                    | —                                                       |
| Reset Settings                                              | S040                                                    | Idle                                                           | System                                                      | Confirm                                              |
| Reset Highscores                                            | S040                                                    | Idle                                                           | System                                                      | —                                                    | Deletes the file directly
| Reset # Started                                             | S040                                                    | Idle                                                           | System                                                      | Confirm                                              |
| Reset Last St.Time                                          | S040                                                    | Idle                                                           | System                                                      | Confirm                                              |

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
