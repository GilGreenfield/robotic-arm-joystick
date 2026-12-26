# Joystick-Controlled Robotic Arm

A robotic arm that picks up small objects, controlled with two analog joysticks through an Arduino Uno. Most of the work was debugging: the kit's calibration instructions didn't match the real arm, and the arm was too heavy for its motors.

![Demo: the arm lifts a metal ring and drops it into a cup](docs/demo.gif)

*The arm takes a ring off a stand and drops it into a cup.*

## How it works

In every loop, the Arduino reads one joystick axis per servo (0-1023) and decides:

| Reading | Action |
|---|---|
| Above 600 | Increase the angle by 1 degree |
| 270 to 600 | Hold still (dead zone) |
| Below 270 | Decrease the angle by 1 degree |

An angle never goes past the safe range measured for its servo:

| Joint | Servo pin | Joystick pin | Start | Range |
|---|---|---|---|---|
| Base (turn) | A1 | A3 | 80° | 0-110° |
| Arm (up/down) | A0 | A4 | 90° | 40-140° |
| Claw | 9 | A5 | 5° | 5-90° |

## Problems we found and what we did

| Problem | Cause | What we did |
|---|---|---|
| Base and arm moved to the wrong angles | The kit's calibration instructions didn't match the assembled arm, and its sample code allowed angles our arm couldn't safely reach | Measured each joint's limits by hand and set them in the code |
| Claw servo burned out during calibration | One servo opens both sides of the claw, so the 0-180° range tried to open it too far | Replaced the servo and limited it to 5-90° |
| Motors struggled and wore out | The arm was too heavy for them, with its weight too far forward | Replaced servos and built a support frame with rubber bands that carries part of the weight |
| Small joystick movements made the arm jump | The control was too sensitive | Added a wide dead zone, 1-degree steps and a delay, and reassigned the joystick axes |

### Compared with the kit's sample code

| | Kit's joystick example | This project |
|---|---|---|
| Base range | 1-180° | 0-110° |
| Arm range | 0-180° | 40-140° |
| Claw range | 2-108° | 5-90° |
| Claw step | 8° opening, 2° closing | 1° both ways |
| Limit check | After moving the servo, so it can overshoot | Before moving the servo |
| Joystick thresholds | Below 50 / above 1000 | Below 270 / above 600 |

<img src="docs/support-frame.jpg" alt="The wooden support frame behind the arm" width="400">

*The support frame behind the arm.*

## Known limitation

Three of the four axes work. The servo that pushes the arm forward could not move it reliably because of the mechanical problems above, so it is not controlled by the code. A joystick pin is reserved for it (`JOY_RIGHT_X`).

## Hardware

- Arduino Uno compatible board (Keyestudio)
- Keyestudio 4DOF acrylic robot arm kit, with 4 servos
- Two dual-axis analog joysticks
- 5 V supply
- Homemade support frame: wooden sticks and rubber bands

## Running it

Open `robotic_arm/robotic_arm.ino` in the Arduino IDE and upload it. The angle limits fit our arm, so measure your own before using them: start with small movements and be ready to cut the power.

## Credits

Built by Gil Greenfield and Shai Katz Knoll as the final project of the Hardware Lab course at Tel Aviv University, July 2026. The arm is a [Keyestudio KS0198 kit](https://docs.keyestudio.com/projects/KS0198/en/latest/). The pin layout follows the kit's [joystick example](https://docs.keyestudio.com/projects/KS0198/en/latest/docs/4.%20Arduino/Project/Project3.html); the control code was rewritten.
