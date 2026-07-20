#include <Servo.h>                           // For servo pulse control
// #include <FeedBackServo.h>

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

int UControl = 10;
int RControl = 11;
int FControl = 6;
int LControl = 5;
int BControl = 3;
int DControl = 9;

int UFeedback = 8;
int RFeedback = 12;
int FFeedback = 4;
int LFeedback = 2;
int BFeedback = 13;
int DFeedback = 7;

float feedback(int feedbackPin) { 
  // dc is duty cycle, theta is 0 to 359 angle, thetaP is theta from previous
  // loop repetition, tHigh and tLow are the high and low signal times for 
  // duty cycle calculations.
           
  // Measure high and low times, making sure to only take valid cycle
  // times (a high and a low on opposite sides of the 0/359 boundary
  // will not be valid.
  float tCycle = 0;                           // Clear cycle time

  while(1)                                  // Keep checking
  {
    tHigh = pulseIn(feedbackPin, HIGH);       // Measure time high
    tLow = pulseIn(feedbackPin, LOW);        // Measure time low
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

float UTarget = feedback(UFeedback);
float RTarget = feedback(RFeedback);
float FTarget = feedback(FFeedback);
float LTarget = feedback(LFeedback);
float BTarget = feedback(BFeedback);
float DTarget = feedback(DFeedback);

struct {
  float Umin = 1462;
  float Umax = 1511;
  float Fmin = 1459;
  float Fmax = 1511;
  float Lmin = 1460;
  float Lmax = 1506;
  float Rmin = 1460;
  float Rmax = 1521;
  float Bmin = 1464;
  float Bmax = 1514;
  float Dmin = 1457;
  float Dmax = 1510;
} motorCal;

void write_PWM(int pin, float tControl){
    digitalWrite(pin,HIGH);
    delayMicroseconds(tControl);
    digitalWrite(pin,LOW);
    delayMicroseconds(20000-tControl);
}

void set_speed(int controlPin, float angle, float targetAngle){

  float errorAngle, output;             // Control system variables
  
  errorAngle = targetAngle - angle;         // Calculate error
  output = errorAngle * Kp;                 // Calculate proportional

  if (controlPin == UControl) {
    if(output > 40) output = ((motorCal.Umax-motorCal.Umin)/2.0 + 30.0);            // Clamp output
    else if(output < -40) output = ((motorCal.Umin-motorCal.Umax)/2.0 - 30.0);
    else if(output>0) output = ((motorCal.Umax-motorCal.Umin)/2.0 + 10.0);
    else if(output<0) output = ((motorCal.Umin-motorCal.Umax)/2.0 - 10.0);
    else output = 0;
    // Serial.println(output+offset);
    // Serial.println(1485 + output);
    write_PWM(controlPin, (float)((motorCal.Umax+motorCal.Umin)/2.0 + output));               // Set output
    delay(50);}
  else if (controlPin == FControl) {
    if(output > 40) output = ((motorCal.Fmax-motorCal.Fmin)/2.0 + 30.0);            // Clamp output
    else if(output < -40) output = ((motorCal.Fmin-motorCal.Fmax)/2.0 - 30.0);
    else if(output>0) output = ((motorCal.Fmax-motorCal.Fmin)/2.0 + 10.0);
    else if(output<0) output = ((motorCal.Fmin-motorCal.Fmax)/2.0 - 10.0);
    else output = 0;
    // Serial.println(output+offset);
    // Serial.println(1485 + output);
    write_PWM(controlPin, (float)((motorCal.Fmax+motorCal.Fmin)/2.0 + output));               // Set output
    delay(50);}
  else if (controlPin == LControl) {
    if(output > 40) output = ((motorCal.Lmax-motorCal.Lmin)/2.0 + 30.0);            // Clamp output
    else if(output < -40) output = ((motorCal.Lmin-motorCal.Lmax)/2.0 - 30.0);
    else if(output>0) output = ((motorCal.Lmax-motorCal.Lmin)/2.0 + 10.0);
    else if(output<0) output = ((motorCal.Lmin-motorCal.Lmax)/2.0 - 10.0);
    else output = 0;
    // Serial.println(output+offset);
    // Serial.println(1485 + output);
    write_PWM(controlPin, (float)((motorCal.Lmax+motorCal.Lmin)/2.0 + output));               // Set output
    delay(50);}
  else if (controlPin == RControl) {
    if(output > 40) output = ((motorCal.Rmax-motorCal.Rmin)/2.0 + 50.0);            // Clamp output
    else if(output < -40) output = ((motorCal.Rmin-motorCal.Rmax)/2.0 - 50.0);
    else if(output>0) output = ((motorCal.Rmax-motorCal.Rmin)/2.0 + 30.0);
    else if(output<0) output = ((motorCal.Rmin-motorCal.Rmax)/2.0 - 30.0);
    else output = 0;
    // Serial.println(output+offset);
    // Serial.println(1485 + output);
    write_PWM(controlPin, (float)((motorCal.Rmax+motorCal.Rmin)/2.0 + output));               // Set output
    delay(50);}
  else if (controlPin == BControl) {
    if(output > 40) output = ((motorCal.Bmax-motorCal.Bmin)/2.0 + 30.0);            // Clamp output
    else if(output < -40) output = ((motorCal.Bmin-motorCal.Bmax)/2.0 - 30.0);
    else if(output>0) output = ((motorCal.Bmax-motorCal.Bmin)/2.0 + 10.0);
    else if(output<0) output = ((motorCal.Bmin-motorCal.Bmax)/2.0 - 10.0);
    else output = 0;
    // Serial.println(output+offset);
    // Serial.println(1485 + output);
    write_PWM(controlPin, (float)((motorCal.Bmax+motorCal.Bmin)/2.0 + output));               // Set output
    delay(50);}
  else if (controlPin == DControl) {
    if(output > 40) output = ((motorCal.Dmax-motorCal.Dmin)/2.0 + 30.0);            // Clamp output
    else if(output < -40) output = ((motorCal.Dmin-motorCal.Dmax)/2.0 - 30.0);
    else if(output>0) output = ((motorCal.Dmax-motorCal.Dmin)/2.0 + 10.0);
    else if(output<0) output = ((motorCal.Dmin-motorCal.Dmax)/2.0 - 10.0);
    else output = 0;
    // Serial.println(output+offset);
    // Serial.println(1485 + output);
    write_PWM(controlPin, (float)((motorCal.Dmax+motorCal.Dmin)/2.0 + output));               // Set output
    delay(50);}
}

float rotate(int controlPin, int feedbackPin, float targetAngle, float degree) {

  bool success = false;

  angle = feedback(feedbackPin);
  targetAngle = (angle + degree);
  Serial.println(targetAngle);
  Serial.println(angle);

  while(success == false){
    // float targetAngle = (angle + degree);
    while(abs(targetAngle - angle) > 3.0)       // Display until close to finish
    {
      // Serial.println("targetAngle = " + String(targetAngle) + ", angle = " + String(angle));
      set_speed(controlPin,angle,targetAngle);
      angle = feedback(feedbackPin);             
    } 
    delay(500);
    Serial.println(targetAngle - angle);
    angle = feedback(feedbackPin);
    if(abs(targetAngle - angle) < 3){
      success = true;
      Serial.println(angle);
      Serial.println("success");
    }
  }   
  return targetAngle;
}  

char csolve[22][3] = {"R2", "D3", "B2", "D1", "R2", "U1", "L2", "B2", "U1", "B3", "R3", "D3", "B3", "D2", "L3", "D3", "R1", "F3", "D3", "U2"};

void setup() {
  pinMode(UControl, OUTPUT);
  pinMode(RControl, OUTPUT);
  pinMode(FControl, OUTPUT);
  pinMode(LControl, OUTPUT);
  pinMode(BControl, OUTPUT);
  pinMode(DControl, OUTPUT);

  pinMode(UFeedback, INPUT);
  pinMode(RFeedback, INPUT);
  pinMode(FFeedback, INPUT);
  pinMode(LFeedback, INPUT);
  pinMode(BFeedback, INPUT);
  pinMode(DFeedback, INPUT);

  Serial.begin(9600);
}


float UR(char o) {
  if (o == 'c') {
    return rotate(UControl, UFeedback, UTarget, 90);
    delay(1000);
  }
  if (o == 'w') {
    return rotate(UControl, UFeedback, UTarget, -90);
    delay(1000);
  }
  if (o == 'd') {
    return rotate(UControl, UFeedback, UTarget, 180);
    delay(1000);
  }
}

float FR(char o) {
  if (o == 'c') {
    return rotate(FControl, FFeedback, FTarget, 90);
    delay(1000);
  }
  if (o == 'w') {
    return rotate(FControl, FFeedback, FTarget, -90);
    delay(1000);
  }
  if (o == 'd') {
    return rotate(FControl, FFeedback, FTarget, -180);
    delay(1000);
  }
}

float LR(char o) {
  if (o == 'c') {
    return rotate(LControl, LFeedback, LTarget, 90);
    delay(1000);
  }
  if (o == 'w') {
    return rotate(LControl, LFeedback, LTarget, -90);
    delay(1000);
  }
  if (o == 'd') {
    return rotate(LControl, LFeedback, LTarget, 180);
    delay(1000);
  }
}

float RR(char o) {
  if (o == 'c') {
    return rotate(RControl, RFeedback, RTarget, 90);
    delay(1000);
  }
  if (o == 'w') {
    return rotate(RControl, RFeedback, RTarget, -90);
    delay(1000);
  }
  if (o == 'd') {
    return rotate(RControl, RFeedback, RTarget, 180);
    delay(1000);
  }
}

float BR(char o) {
  if (o == 'c') {
    return rotate(BControl, BFeedback, BTarget, 90);
    delay(1000);
  }
  if (o == 'w') {
    return rotate(BControl, BFeedback, BTarget, -90);
    delay(1000);
  }
  if (o == 'd') {
    return rotate(BControl, BFeedback, BTarget, 180);
    delay(1000);
  }
}

float DR(char o) {
  if (o == 'c') {
    return rotate(DControl, DFeedback, DTarget, 90);
    delay(1000);
  }
  if (o == 'w') {
    return rotate(DControl, DFeedback, DTarget, -90);
    delay(1000);
  }
  if (o == 'd') {
    return rotate(DControl, DFeedback, DTarget, 180);
    delay(1000);
  }
}

int count = 0;

void loop() {
  if (count == 0) {
    for (int i = 0; i < 20; i++) {
      if (csolve[i][0] == 'U') {
        if (csolve[i][1] == '1') {
          UTarget = UR('c');
        }
        if (csolve[i][1] == '2') {
          UTarget = UR('d');
        }
        if (csolve[i][1] == '3') {
          UTarget = UR('w');
        }
      }
      if (csolve[i][0] == 'F') {
        if (csolve[i][1] == '1') {
          FTarget = FR('c');
        }
        if (csolve[i][1] == '2') {
          FTarget = FR('d');
        }
        if (csolve[i][1] == '3') {
          FTarget = FR('w');
        }
      }
      if (csolve[i][0] == 'L') {
        if (csolve[i][1] == '1') {
          LTarget = LR('c');
        }
        if (csolve[i][1] == '2') {
          LTarget = LR('d');
        }
        if (csolve[i][1] == '3') {
          LTarget = LR('w');
        }
      }
      if (csolve[i][0] == 'R') {
        if (csolve[i][1] == '1') {
          RTarget = RR('c');
        }
        if (csolve[i][1] == '2') {
          RTarget = RR('d');
        }
        if (csolve[i][1] == '3') {
          RTarget = RR('w');
        }
      }
      if (csolve[i][0] == 'B') {
        if (csolve[i][1] == '1') {
          BTarget = BR('c');
        }
        if (csolve[i][1] == '2') {
          BTarget = BR('d');
        }
        if (csolve[i][1] == '3') {
          BTarget = BR('w');
        }
      }
      if (csolve[i][0] == 'D') {
        if (csolve[i][1] == '1') {
          DTarget = DR('c');
        }
        if (csolve[i][1] == '2') {
          DTarget = DR('d');
        }
        if (csolve[i][1] == '3') {
          DTarget = DR('w');
        }
      }
    }
    count = 1;
  }
}

