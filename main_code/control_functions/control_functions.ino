#include <Servo.h>                           // For servo pulse control

int pinFeedback = 2;                         // P14 connected to feedback line
int pinControl = 3;                          // P12 connected to control line

volatile float angle, targetAngle;              // Global shared variables
volatile int Kp = 1;                          // Proportional constant  

float unitsFC = 360;                          // Units in a full circle
float dutyScale = 1000;                       // Scale duty cycle to 1/1000ths
float dcMin = 29;                             // Minimum duty cycle
float dcMax = 971;                            // Maximum duty cycle
float q2min = unitsFC/4;                      // For checking if in 1st quadrant
float q3max = q2min * 3;                      // For checking if in 4th quadrant
float turns = 0;                              // For tracking turns

float dc, theta, thetaP, tHigh, tLow;

float feedback360() { 
  // dc is duty cycle, theta is 0 to 359 angle, thetaP is theta from previous
  // loop repetition, tHigh and tLow are the high and low signal times for 
  // duty cycle calculations.
           
  // Measure high and low times, making sure to only take valid cycle
  // times (a high and a low on opposite sides of the 0/359 boundary
  // will not be valid.
  float tCycle = 0;                           // Clear cycle time

  while(1)                                  // Keep checking
  {
    tHigh = pulseIn(2, HIGH);       // Measure time high
    tLow = pulseIn(2, LOW);        // Measure time low
    tCycle = tHigh + tLow;
    if((tCycle > 1000) && (tCycle < 1200))  // If cycle time valid 
      break;                                // break from loop
  }      
  dc = (dutyScale * tHigh) / tCycle;        // Calculate duty cycle
  
  // This gives a theta increasing int the
  // counterclockwise direction.
  theta = (unitsFC - 1) - ((dc - dcMin) * unitsFC) / (dcMax - dcMin + 1);

  if(theta < 0)                             // Keep theta valid
    theta = 0; 
  else if(theta > (unitsFC - 1)) 
    theta = unitsFC - 1;

  // If transition from quadrant 4 to  
  // quadrant 1, increase turns count. 
  if((theta < q2min) && (thetaP > q3max))
    turns++;
  // If transition from quadrant 1 to  
  // quadrant 4, decrease turns count. 
  else if((thetaP < q2min) && (theta > q3max))
    turns--;

  // Construct the angle measurement from the turns count and
  // current theta value.
  if(turns >= 0)
    angle = (turns * unitsFC) + theta;
  else if(turns <  0)
    angle = ((turns + 1) * unitsFC) - (unitsFC - theta);

    thetaP = theta;                           // Theta previous for next rep
  // Serial.println(angle);
  return angle;
}

void writePWM(int pin, float tControl){
    digitalWrite(pin,HIGH);
    delayMicroseconds(tControl);
    digitalWrite(pin,LOW);
    delayMicroseconds(20000-tControl);
}

void control360(){

  float errorAngle, output, offset;             // Control system variables
  
  errorAngle = targetAngle - angle;         // Calculate error
  output = errorAngle * Kp;                 // Calculate proportional 
  if(output > 40) output = 65;            // Clamp output
  else if(output < -40) output = -65;
  else if(output>0) output = 30;
  else if(output<0) output = -30;
  else output = 0;
  // Serial.println(output+offset);
  // Serial.println(1485 + output);
  writePWM(3, (1485 + output));               // Set output
  delay(50);                                // Repeat after 20 ms
}

void setup() { // put your setup code here, to run once:
  pinMode(3,OUTPUT);
  pinMode(2,INPUT);

}

void loop() {
  Serial.begin(9600);

  bool success = false;

  angle = feedback360();
  Serial.println(angle);

  Serial.println("Enter angle: ");                   // Prompt user for angle
  while (Serial.available()==0){
    targetAngle = Serial.parseFloat();
  }                 // Get entered angle
  Serial.println("\r");                              // Next line

  while(success == false){
    angle = feedback360();
    while(abs(targetAngle - angle) > 3.0)       // Display until close to finish
    {
      // Serial.println("targetAngle = " + String(targetAngle) + ", angle = " + String(angle));
      control360();
      angle = feedback360();             
    } 
    delay(500);
    angle = feedback360();
    if(abs(targetAngle - angle) < 3){
      success = true;
    }
  }   
  Serial.end();
}  
