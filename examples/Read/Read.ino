#include "FeedBackServo.h"
// define feedback signal pin
#define FEEDBACK_PIN 2
#define SERVO_PIN 3

// set feedback signal pin number
FeedBackServo servo = FeedBackServo(FEEDBACK_PIN);

void setup() {
    // serial communication start with 115200 bps
    Serial.begin(9600);

    // set servo control pin number
    servo.setServoControl(SERVO_PIN);
    servo.setKp(1.0);
}

void loop() {
      // servo.rotate(180, 1);
      Serial.print("Now angle: ");
      Serial.println(servo.Angle());
      delay(100);
      // servo.rotate(0, 1);
      // Serial.print("Now angle: ");
      // Serial.println(servo.Angle());
      // delay(2000);
    //move servo to 180 degrees then back again to 0 degrees
    
}