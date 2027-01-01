# PONG (DESIGN)

## Purpose

This document explains how Pong is built. For the player rules and settings, see [PONG (MANUAL)](Pong.md).

## Overview

Pong is an application in module `M21_Games`. It inherits from `M20::Games::Game`.
The class `M21::Pong::Pong` holds the game state and runs one match.

Main files:

- `main/M21_Games/Pong/Pong.hpp`: class interface and state fields.
- `main/M21_Games/Pong/Pong.cpp`: game logic, rendering and sound.
- `Simulator/UnitTests/M21_Games/Pong/PongTests.cpp`: game tests.
- `main/M20_Applications/Settings/SettingsSchemas.cpp`: settings schema and fixed presets.
- `main/M27_Menu/States/SettingsMenuStates.cpp`: shows `Unlimited` and `Off` for value 0.

## Game field

The field is 16 x 16 pixels. `FIELD_SIZE` is 16.

Coordinates use origin (0, 0) at the top left:

- X runs from 0 (left) to 15 (right).
- Y runs from 0 (top) to 15 (bottom).

The LED matrix panels use (0, 0) at the left bottom.
`RenderFrame()` sends row `15 - y` to the panels, so Pong's row 0 appears at the top.

The left paddle of player 1 is on column 0. The right paddle of player 2 is on column 15.
A paddle has a height of `_paddleSize` pixels (1, 2 or 3) and a top row `_paddle1Top` or `_paddle2Top`.
The top row stays between 0 and `16 - _paddleSize`.

The ball has position `_ballX`, `_ballY` and direction `_ballDx`, `_ballDy`.
Each direction value is -1 or 1. The ball starts at (8, 8) with direction (-1, 1).

## State and lifecycle

`Start()` does these steps:

1. Calls `Game::Start()`.
2. Reads the settings with `ApplySettings()`.
3. Sets up the match with `ResetRound()`.
4. Draws the first frame with `RenderFrame()`.
5. Plays a short opening beep with `PlayTone(880)`.

`Resume()` reads the settings again and forces a full redraw.
`Pause()` and `Stop()` call `StopTone()` first when a tone is still running.
`StopTone()` sends `BuzzerStop(SystemPassiveBuzzer)` and clears the tone counter.
When no tone is running, `StopTone()` sends nothing.
The first frame and every resume send all 256 pixels to both matrices.
Normal ticks only send pixels that changed since the last frame.
Each changed frame ends with `FrameReady` for both matrices.

`Tick()` runs on each application tick (about 1 ms):

1. Turns on the three TM1637 displays.
2. Shows the score on the player displays.
3. Shows the remaining time on the central display when Timed is on.
4. Stops the game logic when `_gameOver` is true.
5. Counts milliseconds for the timer.
6. Moves the ball when `_tickCount` is a multiple of `_moveInterval`.
7. Draws the frame.

## Input

`OnJoystickDirectionChanged` moves the paddle of the joystick owner:

- `EJoystickId::Player1` moves `_paddle1Top`.
- `EJoystickId::Player2` moves `_paddle2Top`.
- Up decreases the top row. Down increases the top row.
- The top row is clamped to the field.

Joystick buttons and the system button have no game action.
The system button is handled by the application framework and opens the pause menu.

Input is ignored after the game ends.

## Ball movement

`MoveBall()` adds the direction to the ball position and then checks the edges.

- Top edge: the ball moves to row 1 and `_ballDy` becomes 1. A wall sound plays.
- Bottom edge: the ball moves to row 14 and `_ballDy` becomes -1. A wall sound plays.
- Left edge: if the left paddle covers the ball row, the ball returns with `_ballDx = 1`. A hit sound plays.
- Right edge: if the right paddle covers the ball row, the ball returns with `_ballDx = -1`. A hit sound plays.
- Miss on the left edge: player 2 scores, player 1 may lose a life, a point sound plays.
- Miss on the right edge: player 1 scores, player 2 may lose a life, a point sound plays.

After a point, the ball goes back to the center with `ResetBall()`.
`ResetBall()` also restores `_moveInterval` for the current Ball Speed setting.

## Speed

`InitialMoveInterval()` maps the Ball Speed index to a move interval in ticks.
One ball step lasts 50 ms (50 ticks).

| Index | Name | Move interval |
| ----- | ---- | ------------- |
| 0 | Low | 4 steps (200 ticks) |
| 1 | Medium | 2 steps (100 ticks) |
| 2 | High | 1 step (50 ticks) |
| 3 | Dynamic | Starts at 2 steps (100 ticks) |

For Dynamic, a successful paddle hit sets `_moveInterval` to 1 step (50 ticks).
The rally then moves at High speed until the next point.

## Settings

`ApplySettings()` reads the settings from the highscore repository by name.
Each value is clamped to its valid range. Missing or old values fall back to the defaults.

Defaults:

- Target Score: 11
- Max Lives: 0 (Unlimited)
- Timed: 0 (Off)
- Ball Speed: 1 (Medium)
- Paddle Size: 2 (Medium, 2 pixels)
- Sound Enabled: true
- Volume factor: 100%
- Brightness factor: 100%

Value 0 for Target Score, Max Lives and Timed means Unlimited or Off.
The settings schema sets `intZeroText` for these settings.
`SettingsMenuStates::FormatValue` shows that text when the value is 0.

## End conditions

`FinishGame()` ends the match one time only. It sets `_gameOver` and `_winner`:

- 1: player 1 wins.
- 2: player 2 wins.
- 3: draw.

The match ends when:

- A player reaches Target Score (when Target Score is not 0).
- A player runs out of lives (when Max Lives is not 0).
- The timer reaches 0 (when Timed is not 0). The higher score wins. Equal scores give a draw.

On the end, LCD line 2 shows `PLAYER 1 WINS`, `PLAYER 2 WINS` or `DRAW`.
The winner score goes to `ReportHighscore()`. A draw has no highscore.

The application stays in state `Running` after the game ends. The ball stops and the player can use the system button to open the pause menu and quit.

## Display colors

- Left paddle: green (0, 255, 0).
- Right paddle: blue (0, 128, 255).
- Ball: white (255, 255, 255).
- Empty field: black (0, 0, 0).

Both matrices show the same frame.
Player score is on TM1637 Player1 and Player2. Time is on the central TM1637 as minutes and seconds.

## Sound

`PlayTone()` does nothing when the Pong `Sound Enabled` setting is off.
When sound is on, it sends two messages to the passive buzzer queue:

1. `BuzzerFrequency(SystemPassiveBuzzer, frequency)`
2. `BuzzerPlay(SystemPassiveBuzzer)`

Pong does not set the buzzer duty cycle. `ApplicationsManager` sets the
effective duty cycle from the system `Buzzer Volume` and the Pong `Volume`
factor: `round(Buzzer Volume * Volume / 100)`, clamped to 0..50%. The duty
cycle is 0 when system `Sound Enabled` or Pong `Sound Enabled` is off. Pong's
`Brightness` factor scales both TM1637 and LED strip brightness in the same
way; Pong does not send brightness messages itself.

When no tone is playing, `PlayTone()` sets `_toneTicksRemaining` to `TONE_DURATION_TICKS` (150 ticks, about 150 ms).
Each running `Tick()` decreases this counter.
When the counter reaches 0, `Tick()` sends `BuzzerStop(SystemPassiveBuzzer)`.
So each tone is a short beep.

Frequencies used by Pong:

- 880 Hz: opening beep, wall bounce and paddle hit.
- 440 Hz: point and end of game.

How the buzzer chain works:

- `PassiveBuzzerTaskBuilder` gives the shared PWM service to `PassiveBuzzerDeviceDriver` and connects the domain model, device model and driver to `PassiveBuzzerTaskDeviceDriversDelegate`.
- `PassiveBuzzerContext::Initialize()` initializes the device model, the driver and the delegate. This happens before the Passive Buzzer task starts.
- `PassiveBuzzerDeviceDriver::Initialize()` configures the PWM service on pin 4 (`DeviceSettings::PIN_PASSIVE_BUZZER`) with the default 50% duty cycle.
- The queue reader updates the domain model with the requested frequency, duty cycle and play state.
- `PassiveBuzzerTaskDeviceDriversDelegate::Run()` compares the domain model with the device model. It calls the driver to set the frequency and duty cycle, start or stop the tone, and then updates the device model.
- Frequency 0 stops a playing tone and sets the play state to false.

So Pong sends the buzzer messages on the queue, and the Passive Buzzer task applies them to the PWM output on the ESP32.

## Tests

`PongTests.cpp` checks:

- Both matrices receive the same pixels.
- Joystick control of both paddles.
- Ball speed for Low, Medium, High and Dynamic.
- Score, time and lives end conditions, winner text and highscore.
- Unlimited and Off behavior.
- Buzzer messages for hits, points and the Sound Enabled setting.
- Tones do not change the buzzer duty cycle; the manager applies the effective volume.
- Volume and Brightness factor settings are read from the preset.
- The opening beep starts at game open and stops after a short time.
- Pause and Stop end a running tone right away.
- Input is ignored after the game ends.

Settings tests check the zero text, presets and schema values.
