#include "FeedBackServo.h"
// define feedback signal pin and servo control pin
#define FEEDBACK_PIN 2
#define SERVO_PIN 3

// set feedback signal pin number
FeedBackServo servo = FeedBackServo(FEEDBACK_PIN);

void setup() {
    // set servo control pin number
    servo.setServoControl(SERVO_PIN);
    servo.setKp(1.0);
    delay(1000);
    servo.rotate(0, 3);
}

void loop() {
    // rotate servo to 270 and -180 degrees(with contains +-4 degrees error) each 1 second.
    float ang = servo.Angle();
    delay(1000);
    servo.rotate(ang + 90, 3);
    delay(1000);
    servo.rotate(ang - 90, 3);
    delay(1000);
}
