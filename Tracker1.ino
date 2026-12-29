#include <Servo.h>

Servo myServo;

int angle = 90;              // start in the middle
const int deadband = 30;     
const int step = 2;          // degrees per move
const int minAngle = 10;
const int maxAngle = 170;

void setup() {
  Serial.begin(9600);
  myServo.attach(9);
  myServo.write(angle);
}

void loop() {
  int left = analogRead(A0);
  int right = analogRead(A1);
  int diff = left - right;

  if (diff > deadband) {
    angle += step;
  } else if (diff < -deadband) {
    angle -= step;
  }

  angle = constrain(angle, minAngle, maxAngle);
  myServo.write(angle);

  Serial.print("L: "); Serial.print(left);
  Serial.print("  R: "); Serial.print(right);
  Serial.print("  Angle: "); Serial.println(angle);

  delay(50);
}
