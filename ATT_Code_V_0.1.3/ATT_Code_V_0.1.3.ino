/*--------------motor ticker issue resolved on vol. cross check page-----------------*/
/*------------Low vol. fuction is created............................................*/
/*------------Switch case is applied for i2c fuction---------------------------------*/
/*------------Low vol. code merge with ATT main code.................................*/
/*------------this code is production release version of ATT_code_27-1 --------------*/


#include "external.h"
#include "pump.h"
#include "adc.h"
#include<Wire.h>
#include <EEPROM.h>

#define PERIOD_EXAMPLE_VALUE (0x00C2)//----timer overflow flag value
#define buzzer     39

byte cln = 35;
byte att = 36;

int buzz = 0;

char x;
char data;
int  receivedInt;
int estval = 0;
String receivedString;
int d;
void printCounter();
void myfuction();
void stepperPulse();
void stopBuzzer();

unsigned int timer1 = 0;
unsigned int count = 0;
bool flag, flag2, cflag = 0, myflag = 0, temp = 0, tflag = 0, estflag = 0, tickoff = 0, LowValFlag = 0;

int titrationSteps = 900;
float totalDispense = 0.0, dispval = 0.0, ep = 0.0, titrateDispense = 0.0;
float tempVal = 0;
unsigned long stepperCount = 0;
unsigned long prev_stepperCount = 0;
uint8_t titrateMode = 0;

bool once = false;

float dv = 0.10;
float values, epvalue, BR, Double_Dx;
static float predata = 1.00;//normal volume
static float LowPredata = 10;//0.1ml & 100 = 1 ml
bool eflag = 0;
bool epflag = 0, spd;
int currentValue;
float processedData;
int previous = 0;
int sample = 0;
int ep1 = 0, BR1 = 0;
float Nitrogen = 0.0;
static int Dadc, prederivativeADC;

uint8_t cal_flag = 0;
uint8_t cal_mode = 0;
int CalVal = 0;
bool change_flag = true, cal_enable = 0, pri = 0, tempfg = 0;
int dispense_calb = 0;
float rawLow, rawHigh = 0.0;
long calbSteps = 0;


String receivedData;
String expectedlowval = "lowval";
String expectedhighval = "highva";
String expectedestval = "estval";
Ticker timer2(printCounter, 1000, 0, MILLIS); // internal resolution is milli seconds
Ticker timer11(myfuction, 1000, 0, MILLIS); // internal resolution is milli seconds
Ticker motor(stepperPulse, 1000, 0, MICROS_MICROS);
Ticker Buzz(stopBuzzer, 100, 1);

void setup() {
  Serial.begin(115200);
  Wire.begin(8);
  Wire.onReceive(receiveEvent);
  Wire.onRequest(requestEvent);
  pinMode(buzzer, OUTPUT);
  pinMode(cln, INPUT_PULLUP);
  pinMode(att, INPUT_PULLUP);
  pumps.pump_setup();
  EEPROM.get(1, titrationSteps);
  Serial.print(titrationSteps);
  adc.adc_setup();
  pumps.stepper_setup();
  cli();
  /* enable overflow interrupt */
  TCA0.SINGLE.INTCTRL = TCA_SINGLE_OVF_bm;

  /* set Normal mode */
  TCA0.SINGLE.CTRLB = TCA_SINGLE_WGMODE_NORMAL_gc;

  /* disable event counting */
  TCA0.SINGLE.EVCTRL &= ~(TCA_SINGLE_CNTEI_bm);

  /* set the period */
  TCA0.SINGLE.PER = PERIOD_EXAMPLE_VALUE;

  TCA0.SINGLE.CTRLA = TCA_SINGLE_CLKSEL_DIV1024_gc | TCA_SINGLE_ENABLE_bm;
  sei();
  Buzz.start();
}
void loop() {
  uart();
  blinkled();
  if (cal_enable == 1) {
    pump_check();
  }
  priming ();
  clean();
  burette_readings();
  Low_burette_readings();
  titrate();
  adc.volt(1);
  MotorOff();
}
void receiveEvent(int howMany) {
  while (1 < Wire.available()) {
    char receivedChars[7];
    Wire.readBytes(receivedChars, 6);
    Serial.println(receivedChars);
    for (int i = 0; i < 6; i++)
    {
      char c = receivedChars[i];
      receivedString += c;
    }
    byte highByte = Wire.read(); // read the high byte
    byte lowByte = Wire.read();  // read the low byte
    receivedInt = word(highByte, lowByte);
  }
  if (receivedString.equals(expectedlowval)) {
    rawLow = receivedInt;
    Serial.print("rawLow: ");
    Serial.println(rawLow);
    pump_calibration();
  }
  else if (receivedString.equals(expectedhighval)) {
    rawHigh = receivedInt;
    Serial.print("rawHigh: ");
    Serial.println(rawHigh);
    pump_calibration();
  }
  else if (receivedString.equals(expectedestval)) {
    estval = receivedInt;
    estvalueCal();
    Serial.print("estval: ");
    Serial.println(estval);
  }
  else {
    x = Wire.read();    // receive byte as an integer
    Serial.println(x);         // print the integer
  }
  receivedString = '\0';

  i2c();

}

void requestEvent() {
  byte combinedData[8]; // Buffer to combine two ints into a byte array

  if (temp == 1) {
    combinedData[0] = (ph >> 12) & 0xFF;
    combinedData[1] = (ph >> 8) & 0xFF;
    combinedData[2] = (ph >> 4) & 0xFF;
    combinedData[3] = ph & 0xFF;

    combinedData[4] = (ep1 >> 12) & 0xFF;
    combinedData[5] = (ep1 >> 8) & 0xFF;
    combinedData[6] = (ep1 >> 4) & 0xFF;
    combinedData[7] = ep1 & 0xFF;

    temp = 0;
    Wire.write(combinedData, 8);
  }
  else
    combinedData[0] = (ph >> 12) & 0xFF;
  combinedData[1] = (ph >> 8) & 0xFF;
  combinedData[2] = (ph >> 4) & 0xFF;
  combinedData[3] = ph & 0xFF;
  Wire.write(combinedData, 2); // Send the combined byte array of two ints
}

ISR(TCA0_OVF_vect)//---10ms timer interrupt
{
  TCA0.SINGLE.INTFLAGS = TCA_SINGLE_OVF_bm;//---------update timer flag
}

void uart()
{
  if (Serial.available() > 0) {
    data = Serial.read();
    Serial.println(data);

    if (x == 'c' || data == 'c' ) {
      timer2.start();
    }
    if (x == 'f' || data == 'f') {

      timer11.start();
    }
    if (x == 's' || data == 's') {
      totalDispense = 0.0;
      digitalWrite(stirrer, HIGH );
      //      myflag = 1;
      LowValFlag = 1;
    }
    if ( data == 'j') {// 1 is set for stop

      stopDispense();
      pri = 0;
      cal_flag = 0;
      digitalWrite(stirrer, LOW );
      myflag = 0;
      LowValFlag = 0;
      tempVal = 0;
      ep1 = totalDispense;
      Serial.println(totalDispense / 100);
      totalDispense = 0;
      tflag = 0;
      Serial.println("stopped");
    }
    if (x == 'p' || data == 'p') {

      Serial.println("Priming started");
      digitalWrite(enablem, LOW);
      pri = 1;
    }

    if (data == 'g') {
      Serial.println("dispensing");
      cal_flag = 1;
      pump_calibration();
    }
    if (data == 't') {
      Serial.println("titrating");
      titrateMode = 1;
      tflag = 1;
    }
    if (data == 'q')
    {
      motor.pause();
      delay(2000);
      motor.resume();
    }
  }
}
void printCounter() {
  timer1++;
  if (flag == 1) {
    timer1 = 0;
    timer2.stop();
    Serial.println("cleaning completed");
    flag = 0;
  }
}

void MotorOff() {
  if (motor.state() ==  RUNNING && tickoff == 1 && tflag == 0)
  {
    tickoff = 0;
    stopDispense();
  }
}

void myfuction() {
  count++;
  if (flag2 == 1) {
    count = 0;
    timer11.stop();
    flag2 = 0;
  }
}
void blinkled() {
  timer2.update();//for dc pumps
  timer11.update();
  motor.update();//for stepper pump
  Buzz.update();//
  if (count == 5 ) {
    digitalWrite(13, HIGH);
  }
  else if (count == 10)
  {
    digitalWrite(13, LOW);
    flag2 = 1;
  }
}
void clean() {
  pumps.drain_pump();
  pumps.fil_pump();
  pumps.stirrer_pump();
}

void stepperPulse()
{
  digitalWrite(stepPin, HIGH);
  delayMicroseconds(20);
  digitalWrite(stepPin, LOW);
  stepperCount++;
}

void startDispense()
{
  motor.start(); //timer for motor
  digitalWrite(enablem, LOW);    //active low


}
void stopDispense()
{

  motor.stop(); //timer for motor
  digitalWrite(stepPin, LOW);
  digitalWrite(enablem, HIGH);  //active low

}



void burette_readings() {
  if (myflag == 1)
  {
    titrateMode = 1;
    pumps.titrateModeSpeed(titrateMode);
    if (motor.state() == STOPPED && totalDispense <= 9999) //---------restrict the titration to 99.9ml
    {

      startDispense();
    }
    if (once == false) {
      once = true;
    }
    if (stepperCount % 20 == 0 && stepperCount > 0 && prev_stepperCount != stepperCount) //-----total liquid dispense calculation
    {
      prev_stepperCount = stepperCount;
      if (titrateMode == 3) //--------------------High speed 1/4
        tempVal += 20.0 / (titrationSteps / 100.0);
      //    tempVal += 20.0/(831/10.0);
      else if (titrateMode == 2) //---------------Moderate speed 1/16
        tempVal += 20.0 / ((titrationSteps) * 4 / 100.0);
      //    tempVal += 20.0/(3427/10.0);
      else if (titrateMode == 1) //--------------Slow speed    1/32
        tempVal += 20.0 / (titrationSteps * 8 / 100.0); //previous   titrationSteps = 800

      totalDispense = tempVal;
      float totalDispense1 = totalDispense / 100;
      once = false;
      if (totalDispense >= 9998) //--------------restict the titration to 99.99 ml
      {
        stopDispense();
      }
      if (totalDispense1 >=  predata)
      {
        predata = totalDispense1;
        if ( ph >= 1850)
        {
          predata = predata + 0.1;
          dv = 0.1;
          motor.pause();
          delay(4000);
          motor.resume();
        }
        else
        {
          predata = predata + 1.00;
          dv = 1.0;
        }
        processedData = totalDispense / 100;
        eflag = 1;
      }
    }
    if (eflag == 1)
    {
      Dadc =  ph - previous;
      previous =  ph;
      Double_Dx = Dadc - prederivativeADC / dv;
      prederivativeADC = Dadc;
      values = Dadc / dv;
      //    }
      if ( ph >= 2000)
      {

        if (epvalue < values)
        {
          epvalue = values;
          ep = totalDispense / 100;
          Serial.println(ep);
          epflag = 1;
        }
        else if (epvalue > values && epflag == 1 && ph > 2300)
        {
          stopDispense();
          digitalWrite(stirrer, LOW );
          Serial.println("END POINT");
          Serial.println(ep);
          myflag = 0;
          BR = totalDispense / 100;
          Serial.println("BR");
          Serial.println(BR);
          ep1 = ep * 100;
          temp = 1;
          Buzz.interval(1000);
          digitalWrite(buzzer, HIGH);
          Buzz.start();
          timer2.start();// Clean is started
        }
      }

      Serial.print("\t\t");
      Serial.print( ph);
      Serial.print("\t\t");
      Serial.println(Dadc);
      eflag = 0;
    }
  }
}


void Low_burette_readings() {
  if (LowValFlag == 1)
  {
    titrateMode = 1;
    pumps.titrateModeSpeed(titrateMode);
    if (motor.state() == STOPPED && totalDispense <= 9999) //---------restrict the titration to 99.9ml
    {

      startDispense();
    }
    if (once == false) {
      once = true;
    }
    if (stepperCount % 20 == 0 && stepperCount > 0 && prev_stepperCount != stepperCount) //-----total liquid dispense calculation
    {
      prev_stepperCount = stepperCount;
      if (titrateMode == 3) //--------------------High speed 1/4
        tempVal += 20.0 / (titrationSteps / 100.0);
      //    tempVal += 20.0/(831/10.0);
      else if (titrateMode == 2) //---------------Moderate speed 1/16
        tempVal += 20.0 / ((titrationSteps) * 4 / 100.0);
      //    tempVal += 20.0/(3427/10.0);
      else if (titrateMode == 1) //--------------Slow speed    1/32
        tempVal += 20.0 / (titrationSteps * 8 / 100.0); //previous   titrationSteps = 800

      totalDispense = tempVal;
      float totalDispense1 = totalDispense / 100;
      once = false;
      if (totalDispense >= 9998) //--------------restict the titration to 99.99 ml
      {
        stopDispense();
      }
      if (totalDispense >=  LowPredata)
      {
        LowPredata = totalDispense;//1;
        if ( ph >= 1850)//2500//1900
        {
          LowPredata = LowPredata + 10;
          //          spd = 1;
          dv = 0.1; //New
          motor.pause();
          delay(4000);
          motor.resume();
        }
        processedData = totalDispense / 100;
        eflag = 1;
      }
    }
    if (eflag == 1)
    {
      Dadc =  ph - previous;
      previous =  ph;
      Double_Dx = Dadc - prederivativeADC / dv;
      prederivativeADC = Dadc;
      values = Dadc / dv;
      if ( ph >= 2000)//max initial voltage of solution
      {
        if (epvalue < values)
        {
          epvalue = values;
          ep = totalDispense / 100;
          Serial.println(ep);
          epflag = 1;
        }
        else if (epvalue > values && epflag == 1 && ph > 2300)
        {
          stopDispense();
          digitalWrite(stirrer, LOW );
          Serial.println("END POINT");
          Serial.println(ep);
          LowValFlag = 0;
          BR = totalDispense / 100;
          Serial.println("BR");
          Serial.println(BR);
          ep1 = ep * 100;
          temp = 1;
          Buzz.interval(1000);
          digitalWrite(buzzer, HIGH);
          Buzz.start();
          timer2.start();// Clean is started
        }
      }

      Serial.print("\t\t");
      Serial.print( ph);
      Serial.print("\t\t");
      Serial.println(Dadc);
      eflag = 0;
    }
  }
}

void priming () {
  if (pri == 1)
  {
    titrateMode = 3;
    pumps.titrateModeSpeed(titrateMode);
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(20);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(1000);
  }
}

void titrate()
{

  if (tflag == 1)
  {
    pumps.titrateModeSpeed(titrateMode);
    if (motor.state() == STOPPED && totalDispense <= 9999) //---------restrict the titration to 99.9ml
    {
      startDispense();
    }
    if (stepperCount % 20 == 0 && stepperCount > 0 && prev_stepperCount != stepperCount) //----total liquid dispense calculation
    {
      prev_stepperCount = stepperCount;
      if (titrateMode == 3) //--------------------High speed 1/4
        tempVal += 20.0 / (titrationSteps / 100.0);
      else if (titrateMode == 2) //---------------Moderate speed 1/16
        tempVal += 20.0 / ((titrationSteps) * 4 / 100.0);
      else if (titrateMode == 1) //--------------Slow speed    1/32
        tempVal += 20.0 / (titrationSteps * 8 / 100.0); //previous   titrationSteps = 800
      totalDispense = tempVal;
      titrateDispense = totalDispense / 100;
    }
    if (titrateDispense >= estval &&  estflag == 1) //--------------restict the titration to est. volume
    {
      motor.pause();
      tflag = 0;
      myflag = 1;
      motor.resume();
      estflag = 0;
      estval = 0;
    }
    else if (titrateDispense >= 9998) //--------------restict the titration to 99.99 ml
    {
      stopDispense();
    }


  }
}

void i2c() {
  switch (x) {
    case 'c': // for clean
      timer2.start();
      Serial.println("Cleaning In process");
      break;

    case 'f':
      timer11.start();
      break;

    case 's':
      x = 0;
      totalDispense = 0.0;
      digitalWrite(stirrer, HIGH);
      Serial.println("ATT started");
      Wire.write(ph);
      flag = 0;
      cflag = 0;
      myflag = 0;
      LowValFlag = 0;
      temp = 0;

      dispval = 0.0;
      ep = 0.0;
      tempVal = 0;
      stepperCount = 0;
      prev_stepperCount = 0;
      titrateMode = 0;
      once = false;
      values = 0;
      epvalue = 0;
      BR = 0;
      predata = 1.00;
      LowPredata = 1.00;
      eflag = 0;
      epflag = 0;
      spd;
      processedData;
      previous = 0;
      sample = 0;
      ep1 = 0;
      BR1 = 0;
      Dadc = 0;
      tempfg = 1;//est calculation flag

      break;

    case '1': // stop
      stopDispense();
      digitalWrite(stirrer, LOW);
      myflag = 0;
      LowValFlag = 0;
      tempVal = 0;
      pri = 0;
      Serial.println("stopped");
      break;

    case 'p': // priming
      Serial.println("Priming started");
      digitalWrite(enablem, LOW);
      pri = 1;
      break;

    case 'g': // pump calibration
      cal_flag = 1;
      change_flag = true;
      pump_calibration();
      x = 0;
      Serial.println("dispensing");
      break;

    case 't': // titrating
      Serial.println("titrating");
      ep1 = 0;
      totalDispense = 0;
      titrateDispense = 0;
      BR = 0;
      dispval = 0.0;
      ep = 0.0;
      tempVal = 0;
      prev_stepperCount = 0;
      stepperCount = 0;
      titrateMode = 1;
      tflag = 1;
      break;

    case 'j': // stop and log
      stopDispense();
      pri = 0;
      cal_flag = 0;
      myflag = 0;
      LowValFlag = 0;
      tempVal = 0;
      ep1 = totalDispense;
      temp = 1;
      Serial.println(ep1);
      totalDispense = 0;
      tflag = 0;
      tickoff = 1;
      Serial.println("stopped");
      break;

    default:
      break;
  }
}
void estvalueCal()
{
  if (estval == 0 && tempfg == 1) {
    myflag = 1;
    Serial.print("Normal estval:");
    tempfg == 0;
  }
  else  if (estval >= 5 && tempfg == 1) {
    estval = estval - 5;
    Serial.print("High estval:");
//    Serial.println(estval);
    titrateDispense = 0;
    titrateMode = 3;
    tflag = 1;
    estflag = 1;
    tempfg == 0;
  }
  else if (estval >= 1 && estval <= 3 && tempfg == 1) {
    Serial.print("Low estval:");
//    Serial.println(estval);
    LowValFlag = 1;
    tempfg = 0;
  }

}



void pump_calibration()
{
  switch (cal_flag)
  {

    case 1://-------------dispense rawlow volume i.e 1 ml

      if (change_flag == true)
      {
        startDispense();
        cal_enable = 1;
        dispense_calb = 1;
        pumps.titrateModeSpeed(3);//------High Speed
        calbSteps = 800;// do not change this value
        change_flag = false;

      }
      break;

    case 2://--------------dispense rawhigh volume 100 ml
      startDispense();
      cal_enable = 1;
      dispense_calb = 60;
      pumps.titrateModeSpeed(3);//------High Speed
      calbSteps = 800;
      change_flag = false;

      break;

    case 3://---------------User input volume 2 - 100 ml
      if (change_flag == true)
      {
//        Serial.println("case 3");
//        Serial.print("rawHigh: ");
//        Serial.println(rawHigh);
        rawHigh = rawHigh / 10;
        rawLow = rawLow / 100;
        titrationSteps = round(47200 / (rawHigh - rawLow)); //---we get rawhigh - 1000 and rawlow - 10 hence divide by 10 to get proper value.
//        Serial.print("titrationSteps: ");
//        Serial.println(titrationSteps);
        EEPROM.put(1, titrationSteps); //-------save calibrated value in eeprom address 1
        cal_flag = 0;
        change_flag = false;
      }
      break;
  }
}

void pump_check()
{
  if (stepperCount >= (dispense_calb * calbSteps) && motor.state() == RUNNING) //-----(stepper_count >= (dispense_val*dispenseSteps))
  {
    stopDispense();//-------------------stop the stepper motor
    stepperCount = 0;//-----------------reset cycle count
    cal_flag++;//--------------flag increment
    CalVal = 0;//---------------reset the variable value
    change_flag = true;
    cal_enable = 0;
  }
}

void stopBuzzer()
{
  Buzz.stop();
  digitalWrite(buzzer, LOW);
  buzz = 0;
}
