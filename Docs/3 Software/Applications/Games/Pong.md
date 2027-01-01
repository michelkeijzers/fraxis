# PONG (MANUAL)

## Background

Pong is a two-player game on a 16 x 16 playfield. Both 16 x 16 LED matrices show the same playfield.
Each player defends a side and tries to hit the ball past the other paddle.

## TAGS

Arcade, Interactive, Time Based, Two Players, Dual Matrix, Ball, Bounce, Famous

## ORIENTATION

Square (16 x 16). `MatrixPlayer1` and `MatrixPlayer2` show the same image.

## CONTROLS

| Input | Action |
| ----- | ------ |
| Player 1 joystick Up / Down | Move the left paddle up / down. |
| Player 2 joystick Up / Down | Move the right paddle up / down. |
| Joystick buttons | No action. |
| System button | Opens the pause menu. Use Quit there to return to the menu. |

## CORE RULES

The left paddle is on column 0. The right paddle is on column 15.
The ball starts at the center and moves diagonally. It bounces against the top and bottom edges.
A paddle returns the ball when the ball hits the paddle.
A player scores one point when the opponent misses the ball.
After a point the ball returns to the center and the rally speed resets.
The game ends when a player reaches the Target Score, when the timer reaches zero, or when a player has no lives left.

## GAME SETTINGS

### Summary

| Setting | Values | Description |
| -------- | ------ | ----------- |
| Target Score | Unlimited, 1-99 | Game ends when a player reaches this score. 0 shows `Unlimited`. |
| Max Lives | Unlimited, 1-10 | Number of misses permitted before elimination. 0 shows `Unlimited`. |
| Timed | Off, 10-300 s | Ends the game when the match timer expires. 0 shows `Off`. |
| Ball Speed | Low, Medium, High, Dynamic | Base speed of the ball. |
| Paddle Size | Small (1 px), Medium (2 px), Large (3 px) | Height of both paddles in pixels. |
| Sound Enabled | Off, On | Buzzer sound on bounces and points. |
| Volume | 0-200% (step 10%) | Volume factor as percentage of the system Buzzer Volume. 0 shows `Off`. |
| Brightness | 0-200% (step 10%) | Brightness factor as percentage of the system display brightness. 0 shows `Off`. |

The default values are: Target Score 11, Max Lives Unlimited, Timed Off, Ball Speed Medium,
Paddle Size Medium, Sound Enabled On, Volume 100% and Brightness 100%.
The system settings `Buzzer Volume`, `7Seg Bright`, `Led Bright` and `Sound Enabled`
are scaled by the Pong factors. Volume 100% uses the system buzzer volume, 200%
doubles it up to the hardware maximum, and 0% is silent. Brightness works the same
way for both TM1637 and LED strips brightness. Sound is off when either system or
Pong `Sound Enabled` is Off.

### Target Score

When enabled, the first player to reach this score wins immediately.
Values 0 (Unlimited) and 1 to 99.

### Max Lives

Each player starts with this number of lives. A player loses one life on each miss.
A player with no lives left loses the game.
Values 0 (Unlimited) and 1 to 10.

### Timed

When enabled, the game ends when the timer reaches zero. The player with the highest score wins.
When the scores are equal, the game is a draw.
Values 0 (Off) and 10 to 300 seconds in steps of 10 seconds.

### Ball Speed

* Low: one move every 200 ms.
* Medium: one move every 100 ms.
* High: one move every 50 ms.
* Dynamic: starts at Medium and goes to High after a successful paddle hit in the rally.
  The speed resets at the start of each rally.

### Paddle Size

* Small: 1 pixel.
* Medium: 2 pixels.
* Large: 3 pixels.

Both players use the same paddle size.

### Sound Enabled

When On, the buzzer gives a short beep when the game opens, on wall bounces, paddle hits and points, and at the end of the game. When Off, the game is silent.

The buzzer duty cycle is calculated by `ApplicationsManager` from the system `Buzzer Volume` and the Pong `Volume` factor. Pong does not send its own duty cycle.

## FIXED PRESETS

Pong has two fixed presets. The user cannot edit, rename or delete them. Hold Right adds an editable copy.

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

## DISPLAY

* Both 16 x 16 LED matrices show the same frame. Only changed pixels are sent after the first frame.
* The left paddle is green, the right paddle is blue and the ball is white.
* TM1637 Player1 shows the score of player 1. TM1637 Player2 shows the score of player 2.
* When Timed is enabled, the central TM1637 shows the remaining time as minutes and seconds.

## SCORING

A player earns 1 point when the opponent fails to return the ball.

## END CONDITIONS

A match ends when:

* A player reaches the Target Score. That player wins.
* The timer expires. The player with the highest score wins. Equal scores give a draw.
* A player has no lives left. The other player wins.

The LCD shows `PLAYER 1 WINS`, `PLAYER 2 WINS` or `DRAW`.
The game stops moving the ball after the end. The score of the winner goes to the highscore flow when the user quits the game.
A draw has no highscore.

## See also

- [PONG (DESIGN)](PongDesign.md)
- [GAMES](_Summary.md)
- [Application Ideas](../../Framework/ApplicationIdeas.md)
- [Application Data](../../Framework/ApplicationData.md)
