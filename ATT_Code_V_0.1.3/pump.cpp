#include "Arduino.h"
#include "external.h"
#include "pump.h"
#define drain 25
#define fil 24
byte stirrer= 26;

#define dirPin 17//13        //direction pin
 byte stepPin= 15;//11 
#define M0 14
#define M1 13
#define M2 12
const byte enablem =16;//12;
//#define stepsPerRevolution 200



int yPos = 5;

 

 


dc_pump::dc_pump() {

}

void dc_pump::pump_setup() {
  pinMode(drain, OUTPUT);
  pinMode(fil, OUTPUT);
  pinMode(stirrer, OUTPUT);

//  pinMode(stirrer, LOW);
}


void dc_pump:: stepper_setup()
{
  pinMode(stepPin, OUTPUT);
  pinMode(dirPin, OUTPUT);
  pinMode(M0, OUTPUT);
  pinMode(M1, OUTPUT);
  pinMode(M2, OUTPUT);
  pinMode(enablem, OUTPUT);
  digitalWrite(dirPin, HIGH);//-----  motor pins low to high
  digitalWrite(M0, LOW);
  digitalWrite(M1, LOW);
  digitalWrite(M2, LOW);
  digitalWrite(enablem, HIGH);
}

void dc_pump :: drain_pump() {
  if (timer1 == 1) {
//    Serial.println(timer1);
    digitalWrite(drain, HIGH );
//    Serial.println("drain on");
  }
  if (timer1 == 71) //drain 2   61
  {
//    Serial.println(timer1);
    digitalWrite(drain, HIGH );
//    Serial.println("drain2 on");
  }
  else if (timer1 == 120)
  {
//    Serial.println(timer1);
    digitalWrite(drain, LOW );   
    flag = 1;
    
//   digitalWrite(fil, HIGH );
//   delay(10000);
//   digitalWrite(fil, LOW );
         Serial3.print("page 22");
       Serial3.print("\xFF\xFF\xFF");        
  }
}

void dc_pump :: fil_pump() {

  if (timer1 == 30) {
//    Serial.println(timer1);
    digitalWrite(drain, LOW );
    digitalWrite(fil, HIGH );
//    Serial.println("drain off");
  }
}

void dc_pump :: stirrer_pump() {

  if (timer1 == 50) {
//    Serial.println(timer1);
    digitalWrite(fil, LOW );
    digitalWrite(stirrer, HIGH );
//    Serial.println("Fill off");
  }
  else if (timer1 == 70) {
    digitalWrite(stirrer, LOW);
//    Serial.println("stirrer off");

  }
}



void dc_pump :: titrateModeSpeed(int modeSpeed)//-----------------Stepper Motor Microstepping
{
  /*Changing the modeSpeed from amey code as per my variable
              Previous | Now
     modeSpeed =  3    |  1 -  Slow
     modeSpeed =  2    |  2 -  Moderate
     modeSpeed =  1    |  3 -  High
     modeSpeed =  0    |  0 -  Highest
  */
  if (modeSpeed == 3) //----------------High Speed(1/4 step)
  {
    digitalWrite(M0, LOW);
    digitalWrite(M1, HIGH);
    digitalWrite(M2, LOW);
  }
  else if (modeSpeed == 2) //-----------Moderate Speed(1/16 step)
  {
    digitalWrite(M0, LOW);
    digitalWrite(M1, LOW);
    digitalWrite(M2, HIGH);
  }
  else if (modeSpeed == 1) //-----------Low Speed(1/32 step)
  {
    digitalWrite(M0, LOW);
    digitalWrite(M1, HIGH);
    digitalWrite(M2, HIGH);
  }
  else if (modeSpeed == 0) //-----------Highest Speed(full step)// probably stop
  {
    digitalWrite(M0, LOW);
    digitalWrite(M1, LOW);
    digitalWrite(M2, LOW);
  }
}
