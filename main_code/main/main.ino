#include <.\..\control_functions\control_functions.ino>

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(3,OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  writePWM(3,1455);
}
