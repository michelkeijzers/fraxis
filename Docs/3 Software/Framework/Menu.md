# MENU

Application menu (after selection)

| **StateName** | **State** | **Visible In <br/> Application State** | **Trigger** | **New Application State** | **Comments** |
| ----------------------------------------------------------- | ------------------------------------------------------- | -------------------------------------------------------------- | ----------------------------------------------------------- | ---------------------------------------------------- | ------------------------------------------------------- |
| Start                                                       | S040                                                    | Idle (initial)                                                 | Right                                                       | Running                                              | —                                                       |
| Running                                                     | S040                                                    | Running                                                        | System                                                      | Resume                                               | System‑initiated pause                                  |
| Resume                                                      | S040                                                    | Paused                                                         | Right                                                       | Running                                              | —                                                       |
| Quit                                                        | S040                                                    | Paused                                                         | Right                                                       | Confirm                                              | —                                                       |
| Settings                                                    | S040                                                    | Idle                                                           | Right                                                       | S050                                                 | —                                                       |
| HighScores                                                  | S040                                                    | Idle                                                           | Right                                                       | S060                                                 | —                                                       |
| UnFavorite/Favorite                                         | S040                                                    | Idle                                                           | Right                                                       | —                                                    | —                                                       |
| Reset Settings                                              | S040                                                    | Idle                                                           | System                                                      | Confirm                                              |
| Reset Highscores                                            | S040                                                    | Idle                                                           | System                                                      | Confirm                                              |
| Reset # Started                                             | S040                                                    | Idle                                                           | System                                                      | Confirm                                              |
| Reset Last St.Time                                          | S040                                                    | Idle                                                           | System                                                      | Confirm                                              |

High Scores
| List S061

Player Setup S080

## See also

- [RTOS](Rtos.md)
- [Modules](Modules.md)
- [Permanent Storage](PermanentStorage.md)
- [See also](Diagnostics.md)
