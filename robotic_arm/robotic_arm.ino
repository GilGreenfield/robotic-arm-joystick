// Joystick-controlled robotic arm (Arduino Uno, Keyestudio 4DOF kit).
// Each joystick axis moves one servo in small steps, within limits that were
// measured by hand on the assembled arm.

#include <Servo.h>

// Servo pins (analog pins also work as digital outputs)
const int CLAW_PIN = 9;
const int BASE_PIN = A1;
const int ARM_PIN = A0;

// Joystick pins
const int JOY_RIGHT_Y = A5;
const int JOY_RIGHT_X = A2;  // reserved for the fourth axis, not used yet
const int JOY_LEFT_Y = A4;
const int JOY_LEFT_X = A3;

// Which joystick axis controls which servo
const int JOYSTICK_BASE_PIN = JOY_LEFT_X;
const int JOYSTICK_CLAW_PIN = JOY_RIGHT_Y;
const int JOYSTICK_ARM_PIN = JOY_LEFT_Y;

Servo baseServo;
Servo clawServo;
Servo armServo;

// Starting angles, in degrees
int baseAngle = 80;
int clawAngle = 5;  // closed, but not pressed shut
int armAngle = 90;

// Safe range of each servo, in degrees
const int BASE_MIN = 0;
const int BASE_MAX = 110;

const int CLAW_MIN = 5;
const int CLAW_MAX = 90;

const int ARM_MIN = 40;
const int ARM_MAX = 140;

const int step = 1;  // degrees per loop; small steps keep the motion smooth

void setup() {
  Serial.begin(9600);

  baseServo.attach(BASE_PIN);
  clawServo.attach(CLAW_PIN);
  armServo.attach(ARM_PIN);

  baseServo.write(baseAngle);
  clawServo.write(clawAngle);
  armServo.write(armAngle);
}

void loop() {
  // Readings run from 0 to 1023. Above 600 the angle grows, below 270 it
  // shrinks, and anything in between is a dead zone with no motion.
  int baseReading = analogRead(JOYSTICK_BASE_PIN);
  int clawReading = analogRead(JOYSTICK_CLAW_PIN);
  int armReading = analogRead(JOYSTICK_ARM_PIN);

  if (baseReading > 600) {
    if (baseAngle < BASE_MAX) {
      baseAngle += step;
    }
  } else if (baseReading < 270) {
    if (baseAngle > BASE_MIN) {
      baseAngle -= step;
    }
  }

  if (clawReading > 600) {
    if (clawAngle < CLAW_MAX) {
      clawAngle += step;
    }
  } else if (clawReading < 270) {
    if (clawAngle > CLAW_MIN) {
      clawAngle -= step;
    }
  }

  if (armReading > 600) {
    if (armAngle < ARM_MAX) {
      armAngle += step;
    }
  } else if (armReading < 270) {
    if (armAngle > ARM_MIN) {
      armAngle -= step;
    }
  }

  baseServo.write(baseAngle);
  clawServo.write(clawAngle);
  armServo.write(armAngle);

  // Raw joystick readings, used to choose the thresholds above
  Serial.print("Base: "); Serial.print(baseReading);
  Serial.print(" | Claw: "); Serial.print(clawReading);
  Serial.print(" | Arm(A0): "); Serial.println(armReading);

  delay(20);
}
