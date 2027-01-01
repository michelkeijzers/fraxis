# PONG (MANUAL)

## Background

Pong is a two-player game on a 16 x 16 playfield. Both 16 x 16 LED matrices show the same playfield.
Each player defends a side and tries to hit the ball past the other paddle.

## TAGS

2 Players, Action, Arcade, Bouncing, Reflex, Timed, Versus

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
| Sound | Off, On | Buzzer sound on bounces and points. |
| Volume | Low, Medium, High | Buzzer volume: Low 10%, Medium 25%, High 50% duty cycle. |
| Player Name | Up to 8 characters | Name on LCD line 1. Default is `PLAYER`. |

The default values are: Target Score 11, Max Lives Unlimited, Timed Off, Ball Speed Medium,
Paddle Size Medium, Sound On, Volume High and Player Name `PLAYER`.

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

* Low: one move every four ticks.
* Medium: one move every two ticks.
* High: one move every tick.
* Dynamic: starts at Medium and goes to High after a successful paddle hit in the rally.
  The speed resets at the start of each rally.

### Paddle Size

* Small: 1 pixel.
* Medium: 2 pixels.
* Large: 3 pixels.

Both players use the same paddle size.

### Sound

When On, the buzzer gives a short beep when the game opens, and on wall bounces, paddle hits and points. When Off, the game is silent.

### Volume

* Low: 10% duty cycle.
* Medium: 25% duty cycle.
* High: 50% duty cycle.

The duty cycle controls the buzzer volume. A square wave is loudest at 50%. Low is the quietest and High is the loudest.
Volume has no effect when Sound is Off.

### Player Name

The name is shown on LCD line 1 at start and resume. The maximum length is 8 characters.

## FIXED PRESETS

Pong has two fixed presets. The user cannot edit, rename or delete them. Hold Right adds an editable copy.

| Setting | Classic | Turbo |
| ------- | ------- | ----- |
| `Target Score` | 11 | 10 |
| `Max Lives` | Unlimited | Unlimited |
| `Timed` | Off | Off |
| `Ball Speed` | Medium | High |
| `Paddle Size` | Medium (2 px) | Small (1 px) |
| `Sound` | On | Off |
| `Volume` | High | High |
| `Player Name` | PLAYER | TURBO |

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
