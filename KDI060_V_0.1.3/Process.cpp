#include "Arduino.h"
#include "Ext_Var.h"

//-----------------------------------------MAX TEMP SENSOR-----------------------------------------------//
//Adafruit_MAX31865 max = Adafruit_MAX31865(21);
Adafruit_MAX31865 max = Adafruit_MAX31865(7, 4, 5, 6);
#define RREF      470.0
#define RNOMINAL  100.0
uint8_t temp = 20;
uint8_t temp_prb_err = 0;

//-----------------------------------------REAGENT DOSING-------------------------------------------------//
const int Boiler_level = 18;
const int alkali_level = 21;
const int water_level = 19;
const int boric_level = 20;
const int boric_pump = 23;
const int alkali_pump = 25;
//const int water_pump = 27; //old stepper pump
const int flow_switch = 11;

const int water_sol = 10; //dosing water solenoid valve // for KDI060 v5.5 pin set at 10
//------------------------------------BUZZER / SSR / LIMIT SWITCH-----------------------------------------//
const int ssr = 39;
const int limit = 8;
const int limit1 = 9;
const int buzzer = 26;

//const int water_pump = 2;    //old
int error_reagent = 0;
const int boric_enb = 34;
const int alkali_enb = 0;
const int water_enb = 35;
//-------------------------------------SOLENOID VALVE CONNECTIONS-----------------------------------------//
const int clockPin = 30;                // Q7  Q6  Q3  Q2  Q0
const int latchPin = 31;               // NO  NC  CW  BF  BD
const int dataPin = 29;                //NO-Steam_open||NC-Steam_close||CW-Cooling_Water||BF-Boiler_Fill||BD-Boiler_Drain
// ---------------------------------------------------------------------------------------------------------
int last_state = 1;
int tube_count = 0;
uint8_t door_check = 0;
uint8_t tube_check = 0;
//int error_state = 0;
//int limit_state1 = 0;
uint8_t last_state1 = 0;
uint8_t tube_change = 0;

//---------------BOILER FILL & HEAT-----------------//
uint8_t buzz = 0;

//--------------------STEAM DOSING--------------------------//
uint8_t dosing_time = 0;
volatile unsigned int dose_time = 0;
//volatile unsigned int wait_time = 0;
//volatile unsigned int nc_no_delay = 0;
long nc_no_delay = 0;
//volatile unsigned int percent = 0;
const int drain_pump = 22;               //drain
const int water_pump = 1;               //distilled water pump (new DC pump)

//int process = 0;
uint8_t dosing = 0;
int dose = 0;
int end_dosTime = 0;
uint8_t dose_slow = 0;
uint8_t sample_remove = 0;
//int clean_refill = 0;
uint8_t clean = 0;
uint8_t clean_press = 0;
//int next_press = 0;
// int next = 0;
int dose_refill = 0;
int previous_dose_time = 0;
int add_alkali = 0;

//------------------CLEANING---------------//
uint8_t appr_check = 0;
uint8_t appr = 0;
uint8_t clean_appr = 0;

int stage = 0;
int heat_check = 0;
int heat = 0;
int error_state = 0;
int once = 0;
int Override = 0;
// int inc = 0;
int Exit  = 0;
int water_calb = 75;
int alkali_calb = 200;
long acid_calb = 1726;

uint8_t dilu_water = 0;
uint8_t dose_alkali = 0;
uint8_t dose_acid = 0;
//uint8_t dosing_time = 0;
uint8_t wait_time = 0;
uint8_t steam_power = 0;

int prime = 0;
int exe = 0;
uint8_t exe_proc = 0;
uint8_t drain_wait = 0;
int wait = 0;
uint8_t titra = 0;
int timeout = 0;
uint8_t connec_chk = 0;

///for autotitrator
const int titra_fill_pump = 17;
const int titra_drain_pump = 38;
int prob_err = 0;


Pclass::Pclass()
{}

void Pclass :: SETUP()
{
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(dataPin, OUTPUT);
  pinMode(ssr, OUTPUT);
  pinMode(limit, INPUT_PULLUP);
  pinMode(limit1, INPUT_PULLUP);
  pinMode(buzzer, OUTPUT);
  pinMode(drain_pump, OUTPUT);
  //  pinMode(water_pump, OUTPUT);
  pinMode(water_sol, OUTPUT);

  pinMode(Boiler_level, INPUT_PULLUP);
  pinMode(water_level, INPUT_PULLUP);
  pinMode(alkali_level, INPUT_PULLUP);
  pinMode(boric_level, INPUT_PULLUP);
  pinMode(boric_pump, OUTPUT);
  pinMode(alkali_pump, OUTPUT);
  pinMode(water_pump, OUTPUT);      //now using dc peristaltic pump

  pinMode(titra_fill_pump, OUTPUT);
  pinMode(titra_drain_pump, OUTPUT);
  digitalWrite(boric_pump, LOW);
  digitalWrite(alkali_pump, LOW);
  digitalWrite(water_pump, LOW);
  pinMode(boric_enb, OUTPUT);
  pinMode(alkali_enb, OUTPUT);
  pinMode(water_enb, OUTPUT);

  max.begin(MAX31865_3WIRE);

  digitalWrite(water_sol, LOW);                //dosing water solenoid off
  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, MSBFIRST, B00100000);
  digitalWrite(latchPin, HIGH);
}

void Pclass :: buzzer_beep()
{
  digitalWrite(buzzer, HIGH);
  delay(500);
  digitalWrite(buzzer, LOW);
  delay(500);
}

//--------------------------------PUMP PRIMING---------------------------------//
void Pclass :: pump_priming()
{
  /*
     This pump priming is used to fill the pump tube with liquid and or remove the air gaps in the dispensing line.
     Priming is done after starting the machine in the morning or when using it after some amount of time. Before starting the process user have to prime the pump
     to get the exact amount of liquid dispense.
     For the priming to start test tube has to be loaded and user should also put conical flask for acid priming.
     To start the priming of the pump user has to click on the pump to be primed the colour of the txt changes to white while primining and after priming is done.
     To stop the priming click on the STOP button.
     prime variable--> prime = 0 -> Initialize the display with the messages on the screen.
     prime = 1 -> Wait for user input to click on the pump tab.
     prime = 2 -> when acid pump tab is clicked then prime variable is set to 2 in button click function in Nex_disp.cpp (Button0, Page8)
     prime = 3 -> when alakli pump tab is clicked then prime variable is set to 3 in button click function in Nex_disp.cpp (Button1, Page8)
     prime = 4 -> when water pump tab is clicked then prime variable is set to 4 in button click function in Nex_disp.cpp (Button3, Page8)
  */
  if (digitalRead(limit1) == HIGH) //-------------if high tube is loaded
  {
    if (prime == 0) //----------------------------prime = 0 means 1st step of priming // One time execution loop
    {
      Nextion.print("vis p2,1");//--------unhide image 2 -> p2 is for message display box image
      Nex_disp.NextionEndCommand();
      /////
      Nextion.print("vis t3,1");//---------unhide text box 3 'Test tube loaded' message
      Nex_disp.NextionEndCommand();
      Nextion.print("vis t4,1");//---------unhide text box 4 'Press Pump to Prime' message
      Nex_disp.NextionEndCommand();
      Nextion.print("t4.txt=\"Press Pump to Prime\"");  //---------unhide text box 4 'Press Pump to Prime' message
      Nex_disp.NextionEndCommand();
      Nextion.print("vis p1,0");//----------------------------hide image p1-> warning message image
      Nex_disp.NextionEndCommand();
      Nextion.print("vis t2,0");//---------------------------hide text box 2
      Nex_disp.NextionEndCommand();
      Nextion.print("vis t5,0");//---------------------------hide text box 5 t5 -> used to message user how to stop pump after priming is done.
      Nex_disp.NextionEndCommand();
      digitalWrite(boric_enb, HIGH);//-----disable the acid pump IC
      digitalWrite(alkali_enb, HIGH);//-----disable the alklai pump IC
      digitalWrite(water_enb, HIGH);//-----disable the water pump IC
      digitalWrite(latchPin, LOW);
      shiftOut(dataPin, clockPin, MSBFIRST, B00110011);//-----------set the direction of the pump
      digitalWrite(latchPin, HIGH);
      digitalWrite(water_pump, LOW);//------------------turn off the water pump
      //NEW
      Wire.beginTransmission(8); // transmit to device #8
      //         Wire.write("x is ");        // sends five bytes
      Wire.write("1");              // sends one byte
      Wire.endTransmission();    // stop transmitting
      Serial3.println("1 sent");

      prime = 1;    //-------------------------set to 1 for not entering again in this loop
      exe = 0;
    }
    else if (prime == 2) //--------------------------Priming Acid Pump
    {
      /*
         the exe variable becomes zero when the button pressed or click is detected and it goes in the button press action loop in Nex_disp.cpp tab
      */
      if (exe == 0)
      {
        Nextion.print("vis t5,1");//------------------unhide the txt box5 and display the message to guide user how to syop the pump after priming is done.
        Nex_disp.NextionEndCommand();
        Nextion.print("vis b4,1");//-----------------unhide the 'STOP' button now
        Nex_disp.NextionEndCommand();
        Nextion.print("t4.txt=\"Priming Acid Pump.. \"");//--------Display message on screen that pump is priming
        Nex_disp.NextionEndCommand();
        Nextion.print("b0.pco=65535");//---------------------------Change the colour of the pump to white to indicate the user the pump is under prime or has been primined.
        Nex_disp.NextionEndCommand();
        exe = 1;//---------------------------set variable to 1 to exit from the loop and not enter again
        digitalWrite(boric_enb, LOW);//------------enable the stepper driving IC
      }
      while (prime == 2 || exe == 1) //-------------prime until the stop button is clicked or another pump button is clicked
      {
        digitalWrite(boric_pump, HIGH);//------HIGH Pulse
        delayMicroseconds(20);
        digitalWrite(boric_pump, LOW);//-------LOW Pulse
        delayMicroseconds(1000);
      }
      digitalWrite(boric_pump, LOW);//------turn off pump
      digitalWrite(boric_enb, HIGH);//------disable IC
    }
    else if (prime == 3) //---------------------Priming Alkali Pump
    {
      if (exe == 0)
      {
        /*
           the exe variable becomes zero when the button pressed or click is detected and it goes in the button press action loop in Nex_disp.cpp tab
        */
        Nextion.print("vis t5,1");  //------------------unhide the txt box5 and display the message to guide user how to syop the pump after priming is done.
        Nex_disp.NextionEndCommand();
        Nextion.print("vis b4,1");  //-----------------unhide the 'STOP' button now
        Nex_disp.NextionEndCommand();
        Nextion.print("t4.txt=\"Priming Alkali Pump.. \"");  //--------Display message on screen that pump is priming
        Nex_disp.NextionEndCommand();
        Nextion.print("b1.pco=65535");//---------------------------Change the colour of the pump to white to indicate the user the pump is under prime or has been primined.
        Nex_disp.NextionEndCommand();
        exe = 1;//---------------------------set variable to 1 to exit from the loop and not enter again
        digitalWrite(alkali_enb, LOW);
      }
      while (prime == 3 || exe == 1) //-------------prime until the stop button is clicked or another pump button is clicked
      {
        digitalWrite(alkali_pump, HIGH);//------HIGH Pulse
        delayMicroseconds(20);
        digitalWrite(alkali_pump, LOW);//-------LOW Pulse
        delayMicroseconds(1000);
      }
      digitalWrite(alkali_pump, LOW);//------turn off pump
      digitalWrite(alkali_enb, HIGH);//------disable IC
    }
    else if (prime == 4) //-------------------------Priming Water Pump
    {
      if (exe == 0)
      {
        /*
           the exe variable becomes zero when the button pressed or click is detected and it goes in the button press action loop in Nex_disp.cpp tab
        */
        Nextion.print("vis t5,1");//------------------unhide the txt box5 and display the message to guide user how to syop the pump after priming is done.
        Nex_disp.NextionEndCommand();
        Nextion.print("vis b4,1");//-----------------unhide the 'STOP' button now
        Nex_disp.NextionEndCommand();
        Nextion.print("t4.txt=\"Priming Water Pump.. \"");//--------Display message on screen that pump is priming
        Nex_disp.NextionEndCommand();
        Nextion.print("b3.pco=65535");//---------------------------Change the colour of the pump to white to indicate the user the pump is under prime or has been primined.
        Nex_disp.NextionEndCommand();
        digitalWrite(latchPin, LOW);
        shiftOut(dataPin, clockPin, MSBFIRST, B00110011);//----------
        digitalWrite(latchPin, HIGH);
        exe = 1;//---------------------------set variable to 1 to exit from the loop and not enter again
        //        digitalWrite(water_enb, LOW);
      }
      while (prime == 4 || exe == 1) //-------------prime until the stop button is clicked or another pump button is clicked
      {
        digitalWrite(water_sol, HIGH);//----------Turn ON solenoid valve
        digitalWrite(water_pump, HIGH);//--------Turn ON pump
        //        delayMicroseconds(20);
        //        digitalWrite(water_pump, LOW);
        //        delayMicroseconds(1000);
      }
      digitalWrite(water_sol, LOW);//----------Turn Off solenoid valve
      digitalWrite(water_pump, LOW);//--------Turn OFF pump
    }
    //NEW
    else if (prime == 5) //-------------------------Priming titrator Pump
    {
      if (exe == 0)
      {
        /*
           the exe variable becomes zero when the button pressed or click is detected and it goes in the button press action loop in Nex_disp.cpp tab
        */
        Nextion.print("vis t5,1");//------------------unhide the txt box5 and display the message to guide user how to syop the pump after priming is done.
        Nex_disp.NextionEndCommand();
        Nextion.print("vis b4,1");//-----------------unhide the 'STOP' button now
        Nex_disp.NextionEndCommand();
        Nextion.print("t4.txt=\"Priming Titrator Pump.. \"");//--------Display message on screen that pump is priming
        Nex_disp.NextionEndCommand();
        Nextion.print("b5.pco=65535");//---------------------------Change the colour of the pump to white to indicate the user the pump is under prime or has been primined.
        Nex_disp.NextionEndCommand();

        //NEW
        Wire.beginTransmission(8); // transmit to device #8
        //         Wire.write("x is ");        // sends five bytes
        Wire.write('p');              // sends one byte
        Wire.endTransmission();    // stop transmitting
        //        Serial3.println("p sent");
        exe = 1;//---------------------------set variable to 1 to exit from the loop and not enter again
      }
      //      while (prime == 5 || exe == 1)
      //      {
      //        Wire.beginTransmission(8); // transmit to device #8
      //        //         Wire.write("x is ");        // sends five bytes
      //        Wire.write('p');              // sends one byte
      //        Wire.endTransmission();    // stop transmitting
      //      }
    }
  }
  else//------------------------------------Test Tube not loaded
  {
    if (exe == 0) //-------one time execution loop
    {
      Nextion.print("vis p1,1");//-----------unhide image p1 -> Warning symbol image
      Nex_disp.NextionEndCommand();
      Nextion.print("vis t2,1");//-----------unhide text box t2 -> 'Please Load Test Tube' message is displayed
      Nex_disp.NextionEndCommand();
      prime = 0;//------reset variable
      exe = 1;
    }
  }

}

void Pclass :: page_selec()
{
  if (curr_page == 3) //----------------if on page 3 then enter
  {
    Nextion.print("vis p2,1");//-------unhide p2 i.e. warning image
    Nex_disp.NextionEndCommand();
    Nextion.print("vis t4,1");//-------unhide text t4 to display tube error
    Nex_disp.NextionEndCommand();
    Nextion.print("t4.ycen=0");//------Bring the text to center
    Nex_disp.NextionEndCommand();
  }
}

//-----------------------------------------------Test Tube Detect------------------------------------//
void Pclass :: wait_loop()
{
  //  lcd.clear();
  while (tube_check == 1 && curr_page >= 3)
  {
    /*
       Remain in this loop and give error on the screen unit tube is loaded
    */
    if (stage == 3) //-----------if error has occured when in steam dosing process
    {
      digitalWrite(latchPin, LOW);
      shiftOut(dataPin, clockPin, MSBFIRST, B00100000);//----------turn off all the solenoid valves
      digitalWrite(latchPin, HIGH);
      dosing = 0;//------------------turn off the timer or pause the timer
      heat = 0;//--------------------turn off heater
      heat_check = 0;//--------------turn off heater
      digitalWrite(ssr, LOW);//------turn off heater
      error_state = 1;  //-----------set the variable as 1
    }
    page_selec();//----------text and image setting to display error
    //---error_state becomes 1 only when error is occured in steam dosing process
    if (error_state == 0) //---------if on page 3 then enter in this loop
    {
      Nextion.print("t8.txt=\"Test Tube not Loaded\"");//-------------display error
      Nex_disp.NextionEndCommand();
      Nextion.print("t10.txt=\"Please load Test Tube to Continue\"");//--------display error message
      Nex_disp.NextionEndCommand();
    }
    else if (error_state == 1) //------if on steam dosing process
    {
      Nextion.print("t16.pco=63488");//---chenge the text color to red
      Nex_disp.NextionEndCommand();
      Nextion.print("t16.txt=\"LOAD TUBE ! \"");//------print text
      Nex_disp.NextionEndCommand();
    }
    buzzer_beep();//-------buzzer beep indication for error
    tube_sense();//-------continous checking of tube status
  }
}

//-------------------------------Test tube Sensor Check------------------//
void Pclass :: tube_sense()
{
  if (digitalRead(limit1) == HIGH) //----tube inserted
  {
    tube_check = 0;
    if (stage == 3 && error_state == 1) //--------if test tube is removed in between the steam dosing process then enter
    {
      //          check_boiler_temp();
      dosing = 1;//----------------start the paused timer
      heat = 1;//------------------start the heating of heater
      heat_check = 1;//------------------start the heating of heater
    }
  }
  if (digitalRead(limit1) == LOW) //-----tube removed
  {
    tube_check = 1;//----------set this variable to 1 which indicates that test tube is not loaded
    if (tube_change == 0)
    {
      wait_loop();//--------get into wait loop until the tube is loaded again
    }
  }
}

//-------------------------------------------------------------DOOR SENSE---------------------------------------------------------------//
void Pclass :: door_sense()
{
  if (digitalRead(limit) == LOW) //-------Door closed
  {
    door_check = 0;
    if (stage == 3 && error_state == 1) //--------if door opened in between the steam dosing process then enter
    {
      //          check_boiler_temp();
      dosing = 1;//----------------start the paused timer
      heat = 1;
      heat_check = 1;//------------------start the heating On and OFF cycle of heater
    }
  }
  if (digitalRead(limit) == HIGH) //------Door open
  {
    door_check = 1;//----------set this variable to 1 which indicates that door is opened
    wait_response();//--------get into wait loop until the door is closed again
  }
}


void Pclass :: wait_response()
{
  while ( door_check == 1 && curr_page >= 3) //--------if door is opened in between the steam dosing process then enter
  {
    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, B00100000);//----------turn off all the solenoid valves
    digitalWrite(latchPin, HIGH);
    dosing = 0;//------------------turn off the timer or pause the timer
    heat = 0;
    heat_check = 0;
    digitalWrite(ssr, LOW);//------turn off the heater
    if (stage == 3)
    {
      error_state = 1;  //----if error occured in between steam dosing process then set this variable as 1
    }
    page_selec();//----------text and image setting to display error
    if (error_state == 0) //---------if on page 3 then enter in this loop
    {
      Nextion.print("t8.txt=\"DOOR OPEN ! \"");//--------------------------Display error on display
      Nex_disp.NextionEndCommand();
      Nextion.print("t10.txt=\"Please Close the Door to Continue\"");//-----Display error message
      Nex_disp.NextionEndCommand();
    }
    else if (error_state == 1) //------if on steam dosing process
    {
      Nextion.print("t16.pco=63488");//-----------Change the color to RED
      Nex_disp.NextionEndCommand();
      Nextion.print("t16.txt=\"DOOR OPEN ! \"");//-----Display error
      Nex_disp.NextionEndCommand();
    }
    buzzer_beep();//----------Buzzer beep indication
    door_sense();//------------Continous check of door status
  }
}

///////////////////////////////////////////Sensor Override Check////////////////////////////////////
void Pclass :: sensor_override_check()
{
  if (exe == 0) //-----------------execute only once
  {
    /*
       Check the sensor status setted by user and then if the sensor is enabled then check the sensor and if not ok then give error on display
       status of 4 sensor is stored in 1 variable, if all sensor are enabled then the value is 15. For detailed explaination please check comments of
       'Override_sensor' loop in Settings.cpp tab.
    */
    int check_override = 0;//------create local variables
    int alkali_flag;
    int water_flag;
    int boric_flag;
    check_override = EEPROM.read(0);//---------Read Sensor override status from EEPROM
    //water_flag = 0 means sensor enable and water_flag = 1 means sensor disable
    ((check_override & 4) == 4) ? water_flag = 0 : water_flag = 1;
    ((check_override & 2) == 2) ? alkali_flag = 0 : alkali_flag = 1;
    ((check_override & 1) == 1) ? boric_flag = 0 : boric_flag = 1;
    int i = 0;
    //    Nextion.print("vis t4,1");
    //    Nex_disp.NextionEndCommand();
    if (water_flag == 1) //------------------------------if water level sensor disabled
    {
      Nextion.print("t4.txt=\"Water Level Sensor\"");//-----Display sensor name on screen below Sensor Override tag to indicate the user that the sensor is overrided
      Nex_disp.NextionEndCommand();
    }
    if (alkali_flag == 1) //------------------------------if alkali level sensor disabled
    {
      Nextion.print("t5.txt=\"Alkali Level Sensor\"");
      Nex_disp.NextionEndCommand();
    }
    if (boric_flag == 1) //------------------------------if acid level sensor disabled
    {
      Nextion.print("t6.txt=\"Acid Level Sensor\"");
      Nex_disp.NextionEndCommand();
    }
    //The below loop will be executed continously until Override variable is 1
    level_check(water_flag, alkali_flag, boric_flag);//--------check level sensor
    exe = 1;
  }
  //Override flag is set to 0 after it was setted to 1 in the above loop when the user fills the Can with liquid and clicks 'OK' button.
  if (Override == 0) //------this loop will execute after all the sensors level are OK.
  {
    digitalWrite(buzzer, LOW);//-------------turn off buzzer
    Nextion.print("t10.txt=\" \"");
    Nex_disp.NextionEndCommand();
  }
  else
  {
    buzzer_beep();//------Continous buzzer beep for indication
  }
}

void Pclass :: level_check(int water_flag, int alkali_flag, int boric_flag)
{
  //--Take the sensor status of all the sensor as input
  int8_t indic = 0;
  Nextion.print("vis p2,1");//-----unhide the image i.e. 'Caution' image
  Nex_disp.NextionEndCommand();
  Nextion.print("vis t7,1");//-----unhide the text t7
  Nex_disp.NextionEndCommand();
  Nextion.print("vis t8,1");//-----unhide the text t8
  Nex_disp.NextionEndCommand();
  Nextion.print("vis t9,1");//-----unhide the text t9
  Nex_disp.NextionEndCommand();
  Nextion.print("vis t10,1");//-----unhide the text t10
  Nex_disp.NextionEndCommand();
  if (water_flag == 0) //--------------if water sensor is enabled then enter
  {
    if (digitalRead(water_level) == LOW) //---------------Check for sensor status
    {
      //if sensor detects LOW then liquid level is less give indication to user
      Nextion.print("t7.txt=\"WATER LEVEL LOW\"");
      Nex_disp.NextionEndCommand();
      indic = 1;//-------set variable as 1
    }
  }
  if (alkali_flag == 0) //--------------if alakli sensor is enabled then enter
  {
    if (digitalRead(alkali_level) == LOW) //---------------Check for sensor status
    {
      //if sensor detects LOW then liquid level is less give indication to user
      Nextion.print("t8.txt=\"ALKALI LEVEL LOW\"");
      Nex_disp.NextionEndCommand();
      indic = 1;//-------set variable as 1
    }
  }
  if (boric_flag == 0) //--------------if acid sensor is enabled then enter
  {
    if (digitalRead(boric_level) == LOW) //---------------Check for sensor status
    {
      //if sensor detects LOW then liquid level is less give indication to user
      Nextion.print("t9.txt=\"ACID LEVEL LOW\"");
      Nex_disp.NextionEndCommand();
      indic = 1;//-------set variable as 1
    }
  }
  if (indic == 1) //--------if 1 then enter
  {
    Nextion.print("t10.txt=\"Please Fill the bottle.Press OK when done.\"");//---Display message to user i.e. action that user has to take to remove the error
    Nex_disp.NextionEndCommand();
    Nextion.print("vis b0,1");//--------unhide the b0 buttob i.e. 'OK'
    Nex_disp.NextionEndCommand();
    Override = 1;//---------------set variable as 1
  }
}


//-----------------------------------FLOW RATE CHECK-----------------------------------//
void Pclass :: flow_check()
{
  int flow_flag ;
  once = 0;
  page_selec();//----------text and image setting to display error
  int read_flag;
  read_flag = EEPROM.read(0);//-----------------------------read sensor status from eeprom
  //flow_flag = 0 means sensor enable and flow_flag = 1 means sensor disable
  ((read_flag & 8) == 8) ? flow_flag = 0 : flow_flag = 1;//---check if sensor is overrided or not
  if (flow_flag == 0 && curr_page == 3) //----if sensor is enabled and display is on page 3
  {
    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, B00101000);//--------turn ON the cooling water solenoid valve
    digitalWrite(latchPin, HIGH);
    if (digitalRead(flow_switch) == HIGH) //----------check for flow using flow switch(if HIGH then flow is not OK if LOW then flow is OK)
    {
      while (digitalRead(flow_switch) == HIGH && curr_page >= 3) //----remain in loop until flow is not OK
      {
        if (once == 0) //----------------------execute once
        {
          digitalWrite(latchPin, LOW);
          shiftOut(dataPin, clockPin, MSBFIRST, B00101000);//------------turn ON the cooling water solenoid valve
          digitalWrite(latchPin, HIGH);
          Nextion.print("t8.txt=\"Low Water Flow Rate\"");//--------------flow rate low error message display
          Nex_disp.NextionEndCommand();
          Nextion.print("t10.txt=\"Please Increase the Flow\"");//--------Action to be taken to remove the error displayed for user
          Nex_disp.NextionEndCommand();
          once = 1;
        }
        buzzer_beep();//----------------continous buzzer beep for indication
      }
      if (curr_page == 2) //-------------if user pressed 'BACK' button and page variable is 2 then enter
      {
        digitalWrite(latchPin, LOW);
        shiftOut(dataPin, clockPin, MSBFIRST, B00100000);//----------turn off the solenoid valve
        digitalWrite(latchPin, HIGH);
        //        digitalWrite(buzzer, LOW);
      }
      else if (curr_page >= 3) //---------if flow is ok and display is on page 3 then execute this loop
      {
        digitalWrite(latchPin, LOW);
        shiftOut(dataPin, clockPin, MSBFIRST, B00100000);//---------turn OFF the solenoid valve
        digitalWrite(latchPin, HIGH);
        Nextion.print("page 4");//----------Go to page 4
        Nex_disp.NextionEndCommand();
        curr_page = 4;//---------------update page variable
        stage = 1;//-------------------set stage as 1
        //When stage is set to 1 that means the steam dosing process steps is started
      }
    }//-----------------------------------------
    else
    {
      digitalWrite(latchPin, LOW);
      shiftOut(dataPin, clockPin, MSBFIRST, B00100000);//---------turn OFF the solenoid valve
      digitalWrite(latchPin, HIGH);
      Nextion.print("t8.txt=\"Checking Flow Rate\"");//-----------message user that flow is OK
      Nex_disp.NextionEndCommand();
      Nextion.print("t10.txt=\"Flow Rate OK\"");
      Nex_disp.NextionEndCommand();
      delay(2000);
      Nextion.print("page 4");//----------------------------------Go to page 4
      Nex_disp.NextionEndCommand();
      curr_page = 4;  //---------------update page variable
      stage = 1;    //-------------------set stage as 1
      //      delay(1000);
    }

  }
  if (flow_flag == 1 && curr_page == 3) //-----------if flow sensor is overrided
  {
    Override = 1;
    while (Override == 1 && curr_page >= 3) //---------remain in loop until Override is 1
    {
      /*
         The Override variable remains to 1 until user input is received.
         When flow sensor is overrided then we ask user to check the flow manually and provide the feedback
         by clicking on the 'OK' button on screen to go further in process.
         When 'OK' button is clicked then the Override variable is set to 0.
      */
      if (once == 0) //-------------------execute this loop once
      {
        digitalWrite(latchPin, LOW);
        shiftOut(dataPin, clockPin, MSBFIRST, B00101000);//---------Turn ON cooling water solenoid valve
        digitalWrite(latchPin, HIGH);
        Nextion.print("vis b0,1");//-------------------------------unhide button b0 i.e. 'OK'
        Nex_disp.NextionEndCommand();
        Nextion.print("t8.txt=\"Flow Sensor Override! \"");//-------Display message
        Nex_disp.NextionEndCommand();
        Nextion.print("t10.txt=\"Please Check the Flow manually\\rPress OK to Continue \"");//--Guide user for action to be taken
        Nex_disp.NextionEndCommand();
        once = 1;//---------------------set variable to 1
      }
      buzzer_beep();//--------------buzzer beep indication
    }
    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, B00100000);//---------------------Turn OFF cooling water solenoid valve
    digitalWrite(latchPin, HIGH);
    if (Override == 0)
    {
      Nextion.print("page 4");//-----------Go to page 4
      Nex_disp.NextionEndCommand();
      curr_page = 4;//---------------------update page variable
      stage = 1;//-------------------------set stage as 1 to start the process
      once = 0;
    }
  }
  //  stage = 1;
  digitalWrite(buzzer, LOW);//-----------turn off buzzer
}

//-------------------------------------------------------------------BOILER FILLING-------------------------------------------------------//
void Pclass :: boiler_fill()
{
  buzz = 0;
  Nextion.print("t3.txt=\"Boiler Filling\"");//------text display for indication of boiler filling process start
  Nex_disp.NextionEndCommand();
  buzzer_start();  //--------------------------------Process start buzzer indication
  while (digitalRead(Boiler_level) == HIGH && Exit == 0) //---------check if boiler is filled
  {
    if (digitalRead(water_level) == HIGH) //----------------------if distilled
    {
      dosing = 1;//--------------------start timer
      digitalWrite(latchPin, LOW);
      shiftOut(dataPin, clockPin, MSBFIRST, B00100100);//-------turn ON Boiler fill solenoid valve
      digitalWrite(latchPin, HIGH);
      digitalWrite(water_pump, HIGH);//-------------------------turn ON peristaltic pump
    }
    else if (digitalRead(water_level) == LOW) //------------------if distilled water level sensor is low
    {
      while (digitalRead(water_level) == LOW && Exit == 0) //----remain in loop until water level is low in the water can/bottle
      {
        /*
           If water level low is detected then remain in this loop until the user refillis the bottle/can
        */
        Nextion.print("vis p3,1");//------------unhide error or message display window
        Nex_disp.NextionEndCommand();
        Nextion.print("vis t16,1");//----------unhide text window
        Nex_disp.NextionEndCommand();
        Nextion.print("t16.font=6");//---------set font size
        Nex_disp.NextionEndCommand();
        Nextion.print("t16.txt=\"Water Level Low\"");//------display error or message
        Nex_disp.NextionEndCommand();
        buzzer_beep();//-------------------------------------buzzer beep indication
      }
      Nextion.print("vis p3,0");//------------hide error or message display window
      Nex_disp.NextionEndCommand();
      Nextion.print("vis t16,0");//-----------hide text window
      Nex_disp.NextionEndCommand();
      Nextion.print("t16.font=5");//----------reset the font size
      Nex_disp.NextionEndCommand();
      Nextion.print("t16.txt=\" \"");//------remove the message
      Nex_disp.NextionEndCommand();
      digitalWrite(buzzer, LOW); //------------turn off the buzzer
    }
  }
  if (digitalRead(Boiler_level) == LOW) //--------------if boiler is filled then enter
  {
    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, B00100000);//-----turn off the boiler fill solenoid valve
    digitalWrite(latchPin, HIGH);
    digitalWrite(water_pump, LOW);//------------------------turn off the peristaltic pump
    dosing = 0;//-------------------------------------------turn off the timer counter
    dose_time = 0;//----------------------------------------reset the counter
    buzz = 0;//----------------set variable to zero
    Nextion.print("vis p4,1");//----------------------------unhide the image which is a tuck mark in front of 'Boiler Fill' text that indicates that process is completed
    Nex_disp.NextionEndCommand();
    check_boiler_temp();//------------------------------check the temperature of boiler and heat if temp is less than required
  }
}

////----------------------------------------------------------------BOILER HEATING-----------------------------------------------------------//
void Pclass :: check_boiler_temp()
{
  /*
     Check the temperature and heat the boiler water if temperature is less than 98 degree celcius.
     For generating the steam for the distillation process the water has to be heated to boiling point.
     The boiling point of water is around 98 to 99 degree celcius. Hence heat the boiler water till 98 for generating steam.
  */
  error_state = 0;
  buzzer_start();//--------------------process start buzzer beep
  check_temp_error();//---------------check for temperature probe failure or not connected
  Nextion.print("t4.txt=\"Heater ON \"");//---------Heater ON display message
  Nex_disp.NextionEndCommand();
  Nextion.print("vis p5,1");//---------------------If heater turned On then show tick mark
  Nex_disp.NextionEndCommand();
  Nextion.print("t5.txt=\"Boiler Temperature\"");//----------Boiler temperature message
  Nex_disp.NextionEndCommand();
  //    temp = 98;
  while (temp <= 97 && Exit == 0) //-------untiltemperature is below 97
  {
    Temp_read();//------------------------Continous temperature read
    digitalWrite(buzzer, LOW);
    Nextion.print("t10.txt=\"" + String(temp) + " " + char(176) + "C\"");//-------Display current temperature on screen
    Nex_disp.NextionEndCommand();
    digitalWrite(ssr, HIGH);//------------Turn ON heater
  }

  if (temp >= 97 && Exit == 0) //--------------if temperature is above 97 then enter
  {
    Nextion.print("t10.txt=\"" + String(temp) + " " + char(176) + "C\"");//-------temperature display on screen
    Nex_disp.NextionEndCommand();
    Nextion.print("vis p6,1");//--------------------Show tick mark
    Nex_disp.NextionEndCommand();
    digitalWrite(ssr, LOW);//-----------------------turn Off heater
    heat = 1;//----------------heating duty cycle on by setting this variable 1
    heat_check = 1;//----------------heating duty cycle on by setting this variable 1
    if (dose_time == 0 && clean == 0)
    {
      /*
         There are two conditions this loop of boiler hetaing will be executed
         1) When user starts the new process then this loop of boiler heating is executed
         2) When user opens the door in between the steam dosing process then the process is paused and error is displayed on screen.
            When the door is closed again then it goes through the boiler heating loop again.
            Hence there are two conditions now when new process is started then the stage has to be set as 2.
            When process is paused and started again then the stage has to be set to 3.
      */
      stage = 2;           //----go to reagent dosing
    }
    else
    {
      stage = 3;//---------when process paused and started again then set stage as 3
    }
  }
}

//------------------------------Read Current temperature of probe-----------------//
void Pclass :: Temp_read()
{
  temp = max.temperature(RNOMINAL, RREF);//---------read temperature from MAX31865
  prob_err >= 200 ? temp = temp - (256 - prob_err) : temp  = temp + prob_err;//---------add the probe error to temperature read
  if (temp < 0 || temp >= 600)
  {
    temp_prb_err = 1;//----if temperature probe is not connected or faulty then set this variable as 1
  }
  else
  {
    temp_prb_err = 0;//-----set variable to zero
  }
  // boiler_water_error();
}

//void boiler_water_error()
//{
//  if(temp > 105 && temp <= 500)
//  {
//    Exit = 1;
//    Nextion.print("t11.font=4");
//    NextionEndCommand();
//    Nextion.print("t11.txt=\"BOILER EMPTY\"");
//    NextionEndCommand();
//    buzzer_beep();
//    digitalWrite(ssr, LOW);
//  }
//}

void Pclass :: check_temp_error()
{
  Temp_read();//---------Currnent temperature read
  while (temp_prb_err == 1 && Exit == 0) //-----------remain inside until probe error
  {
    if (stage == 1) //inside boiler heating process
    {
      Nextion.print("vis p3,1");//--------unhide the message display box
      Nex_disp.NextionEndCommand();
      Nextion.print("vis t16,1");//-------unhide the message print text box
      Nex_disp.NextionEndCommand();
    }
    else if (stage == 3)  //inside steam dosing process
    {
      dosing = 0;//--------stop the timer counter
      heat = 0;//---------stop heating
      heat_check = 0;//-----stop heating
      digitalWrite(ssr, LOW);//-------turn off heater
      digitalWrite(latchPin, LOW);
      shiftOut(dataPin, clockPin, MSBFIRST, B00100000);//----------turn off all the solenoid valve
      digitalWrite(latchPin, HIGH);
    }
    Nextion.print("t16.font=6");//---------Set the font size of text
    Nex_disp.NextionEndCommand();
    Nextion.print("t16.txt=\"Temperature Probe Error\"");//-------Display error message on the display
    Nex_disp.NextionEndCommand();
    buzzer_beep();//-------------------buzzer beep indication
    digitalWrite(ssr, LOW);//----------heater Off
    Temp_read();//---------------------read current temperature
  }
  digitalWrite(buzzer, LOW); //----------Buzzer Off
  Nextion.print("t16.font=5");//--------reset font
  Nex_disp.NextionEndCommand();
  if (stage == 1) //------------------if in boiler fill or heat stage/process
  {
    Nextion.print("vis p3,0");//-----------hide the image after error is gone
    Nex_disp.NextionEndCommand();
    Nextion.print("vis t16,0");//----------hide the text
    Nex_disp.NextionEndCommand();
  }
  else if (stage == 3)//--------When in steam dosing process
  {
    dosing = 1;//-------restart the timer counter
    heat = 1;//---------start the ON off duty cycle of heater
    heat_check = 1;//---------start the ON off duty cycle of heater
    //     digitalWrite(ssr, LOW);
  }
  temp_prb_err = 0;//--------reset variable to 0
}


//---------------------------------------------DOSING REAGENT------------------------------------//

void Pclass :: dose_reagent()
{
  /*
     Dose or dispense the reagents in quantity specified by the user
  */
  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, MSBFIRST, B00110011);//---set pump direction
  digitalWrite(latchPin, HIGH);
  dosing_water();//----------------Distilled Water dispense
  dosing_boric();//----------------Acid dsipense
  dosing_alkali();//---------------Alakli dispense
}
//----------------------------------------------DOSE WATER--------------------------------------//
void Pclass :: dosing_water()
{
  if (dilu_water >= 1) //---------if user has setted the dispense greater than 0 then enter
  {
    buzzer_start();//---------dispense start buzzer beep
    Nextion.print("t6.txt=\"Dosing Water\"");//------------ongoing process message display on screen
    Nex_disp.NextionEndCommand();
    Nextion.print("t11.txt=\"");
    Nextion.print(String(dilu_water) + " ml\"");//---------Display the volume setted by user
    Nex_disp.NextionEndCommand();
    //    pump_dose(water_pump, dilu_water, water_calb, water_enb);
    digitalWrite(water_sol, HIGH); //------------turn ON the test tube water solenoid valve ON
    while (nc_no_delay <= 200) //---------until the variable is less than 200
    {
      digitalWrite(water_pump, HIGH); //---------Turn ON the peristaltic pump
      delay(dilu_water * water_calb); //----------wait till the specified amount is dispensed
      nc_no_delay = 201;//---------------------set variable tp 201 to get out of while loop
    }
    digitalWrite(water_pump, LOW); //----------turn off the peristaltic pump
    digitalWrite(water_sol, LOW); //-----------turn off the solenoid valve
    Nextion.print("vis p7,1");//-------------show tick mark to indicate completion
    Nex_disp.NextionEndCommand();
    delay(wait_time * 1000); //---------------wait if wait time is setted greater than zero by user
  }
}
//-------------------------DOSE ALKALI(NaoH)----------------//
void Pclass :: dosing_alkali()
{
  if (dose_alkali >= 1) //---------if user has setted the dispense greater than 0 then enter
  {
    buzzer_start();//---------dispense start buzzer beep
    Nextion.print("t8.txt=\"Dosing Alkali\"");//------------ongoing process message display on screen
    Nex_disp.NextionEndCommand();
    Nextion.print("t13.txt=\"");
    Nextion.print(String(dose_alkali) + " ml\"");//---------Display the volume setted by user
    Nex_disp.NextionEndCommand();
    //--------pass variables(pump pin no., liquid volume to be dispensed, calibration/step value, pump IC enable pin no.)
    pump_dose(alkali_pump, dose_alkali, alkali_calb, alkali_enb);//----function to dispense reagent
    //    delay(2000);
    Nextion.print("vis p9,1");//-------------show tick mark to indicate completion
    Nex_disp.NextionEndCommand();
    delay(wait_time * 1000); //---------------wait if wait time is setted greater than zero by user
  }
  if (Exit == 0)
  {
    stage = 3;
  }
}
//-----------------------DOSE ACID-----------------//
void Pclass :: dosing_boric()
{
  if (dose_acid >= 1 ) //---------if user has setted the dispense greater than 0 then enter
  {
    buzzer_start();//---------dispense start buzzer beep
    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, B00010011);//-------set direction of pump
    digitalWrite(latchPin, HIGH);
    Nextion.print("t7.txt=\"Dosing Acid\"");//------------ongoing process message display on screen
    Nex_disp.NextionEndCommand();
    Nextion.print("t12.txt=\"");
    Nextion.print(String(dose_acid) + " ml\"");//---------Display the volume setted by user
    Nex_disp.NextionEndCommand();
    //    digitalWrite(pump_enable, LOW);
    //    while(nc_no_delay <= (dose_acid*acid_calb))
    //    {
    //      motor.start
    //    }
    //     disp_int_stop_start(1);
    //--------pass variables(pump pin no., liquid volume to be dispensed, calibration/step value, pump IC enable pin no.)
    pump_dose(boric_pump, dose_acid, acid_calb, boric_enb);
    //     disp_int_stop_start(0);
    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, B00110011);
    digitalWrite(latchPin, HIGH);
    //     nc_no_delay = 0;
    //     delay(2000);
    Nextion.print("vis p8,1");//-------------show tick mark to indicate completion
    Nex_disp.NextionEndCommand();
    delay(wait_time * 1000); //---------------wait if wait time is setted greater than zero by user
  }
}

void Pclass :: pump_dose(int pump, long dose_val, int cal_val, int pump_enable)
{
  //  int val = (dose_val*cal_val);
  digitalWrite(pump_enable, LOW);//---------------------------Enable the stepper motor driver IC
  while (nc_no_delay <= (dose_val * cal_val) && Exit == 0) //-----remain inside until the dosing steps are less than required steps to dispense specified liquid
  {
    digitalWrite(pump, HIGH);//------Steppermotor high pulse
    delayMicroseconds(20);
    digitalWrite(pump, LOW);//------Steppermotor low pulse
    delayMicroseconds(1000);
    nc_no_delay++;//-------------increment the step counter
    //     Serial3.println(nc_no_delay);
  }
  digitalWrite(pump, LOW);//---------------turn off stepper pump
  digitalWrite(pump_enable, HIGH);//-------disable driving IC
  nc_no_delay = 0;//-----------------------reset the variable
}

//---------------------------------------------Convert single digit interger to double digit-----------------//
String Pclass :: number2Digit(int number)
{
  /*
     Eg -> If 1 is send to this loop it will return 01
  */
  char localString[] = "00";
  sprintf(localString, "%02d", number);
  return localString;
}

//------------------------------------------------STEAM DOSING-----------------------------------------------//
void Pclass :: steam_dosing()
{ //STEAM DOSING
  int incr, terminate, flow_value, Status, mint, sec, previous_display_dose = 0;
  int flow_flag = 1;
  //  if(Exit == 0)
  //  {
  buzz = 0;
  //  int incr, terminate, flow_value, Status, mint, sec, previous_display_dose = 0;
  //  int flow_flag = 1;
  int read_flag;
  read_flag = EEPROM.read(0);//----------read sensor status from eeprom
  ((read_flag & 8) == 8) ? flow_flag = 0 : flow_flag = 1;//--------------check if flow sensor is overrided or not
  int display_dose = 60;//-------set variable to 60 for sec count
  int previous_sec = 0;
  add_alkali = 0;//-------------variable used to add alkali in between the steam dosing process
  dose = 0;
  dose_refill = 0;
  duty_cycle();//-----------------set heater duty cycle according to the steam power setted by user
  previous_dose_time = 0;
  nc_no_delay = 0;
  heat = 1;//--------------set 1 to start heater on off cycle
  heat_check = 1;//--------------set 1 to start heater on off cycle
  exe_proc = 0;
  if (dose_time == 0 && clean == 0) //-----------------if new process has been started and the time is zero then enter
  {
    /*
       When the process is started we display the time in minutes : Seconds in countdown fashion.
       As the seconds reaches 0 then the minutes is subtracted by 1 and sec is again set to 60.
       Hence for this purpose we set 'mint' variable as (time - 1) and 'display_dose' set to 60.
    */
    end_dosTime = (dosing_time) * (60); //----------convert the steam dosing process time in seconds
    mint = dosing_time - 1;//----------------------substract time by 1 and transfer to minute variable(read above explanation)
    Nextion.print("vis b0,1");//-------------------unhide button b0 'DOSE ALKALI'
    Nex_disp.NextionEndCommand();
    Nextion.print("vis b1,0");//-------------------hide button b1 'OK'
    Nex_disp.NextionEndCommand();
    Nextion.print("vis p3,1");//-------------------unhide image for display remaining time
    Nex_disp.NextionEndCommand();
    Nextion.print("vis t15,1");//-----------------unhide the text box to display time
    Nex_disp.NextionEndCommand();
    Nextion.print("vis t16,1");//-----------------unhide the text box to display time
    Nex_disp.NextionEndCommand();
  }
  if (clean == 1) //-------------------------------If cleaning cycle is selected
  {
    /*
       After completion of the process user can select for 2 option that is for New Process or Cleaning Cycle.
       When user selects the Cleaning cycle then this loop is executed. The time is set to 4 min for clean cycle.
       At the start of the cycle we ask user to load the test tube with distilled water for cleaning.
       After receiveing the input from user i.e. when user clicks on 'OK' button then proceed for process.
    */
    end_dosTime = (4) * (60); //---------set cleaning cycle time to 4 min
    mint = 3;//------------------set minute variable to 3
    y1 = 6;//---------------set steam power
    x1 = 2;//---------------set steam power
    Nextion.print("t1.txt=\"Cleaning Cycle in Process\"");//-----------display process heading on screen
    Nex_disp.NextionEndCommand();
    Nextion.print("vis b0,0");//-------------------------hide b0 'ADD ALKALI'
    Nex_disp.NextionEndCommand();
    Nextion.print("vis b1,1");//------------------------unhide b1 'OK'
    Nex_disp.NextionEndCommand();
    Nextion.print("vis p3,1");//------------------------Unhide the picture
    Nex_disp.NextionEndCommand();
    Nextion.print("vis t16,1");//----------------------unhide text box
    Nex_disp.NextionEndCommand();
    while (tube_load == 0) //------remain in this loop until user clicks on 'OK' button on display
    {
      /*
         Test tube load instruction to user(Guiding user to load tube)
      */
      Nextion.print("t16.font=0");
      Nex_disp.NextionEndCommand();
      Nextion.print("t16.txt=\"Load test tube with distilled water!\\rPress OK when done\"");
      Nex_disp.NextionEndCommand();
      buzzer_beep();//-----------------continous buzzer beep
    }
    tube_load = 0;//-----reset the variable
    tube_check = 0;
    Nextion.print("t16.txt=\" \"");
    Nex_disp.NextionEndCommand();
    Nextion.print("t16.font=5");//-----------change font size
    Nex_disp.NextionEndCommand();
    Nextion.print("vis t15,1");//-----------unhide text box
    Nex_disp.NextionEndCommand();
    Nextion.print("vis b1,0");//------------hide button "OK"
    Nex_disp.NextionEndCommand();
  }
  Nextion.print("t9.txt=\"Steam Dosing\"");//-----------display text on process summary
  Nex_disp.NextionEndCommand();
  Nextion.print("t14.txt=\"");
  Nextion.print(String(steam_power) + " %\"");//---------print current steam power on which process is going to run
  Nex_disp.NextionEndCommand();
  Nextion.print("vis p10,1");//-------------------------unhide the tick mark image
  Nex_disp.NextionEndCommand();
  buzzer_start();//-------------------------------------buzzer beep for process start indication
  while (end_dosTime > dose_time && Exit == 0) //-----------remain in this loop until time is completed and user has not forcefully exited the process
  {
    dosing = 1;//------setting this to 1 will start the counter to calculate the time of process
    //    tube_sense();
    door_sense();//-------continous door safety check
    check_temp_error();//------check for temperature probe
    if (error_state == 1)
    {
      /*
         If returning from an error state condition then enter in this loop
         Change the font color.
         For Eror the font color is RED and for normal process font color is BLACK
      */
      Nextion.print("t16.pco=0");//----change the color
      Nex_disp.NextionEndCommand();
      error_state = 0;//--------------reset variable
      exe_proc = 0;
    }
    //---dose_time is the counter which is getting incremented in timer after every second
    sec = display_dose - dose_time;//-----check for time completed
    if (sec <= 0)
    {
      mint = mint - 1; //-------------------if 60 sec is completed then decrement the min
      display_dose = display_dose + 60;//---set sec variable to 60 again
    }
    if (sec != previous_sec) //----when sec count is not equal to previous then display the current chnged time
    {
      previous_sec = sec;
      Nextion.print("t16.txt=\"" + String(mint) + " : " + number2Digit(sec) + "\"");//-----Process time display
      Nex_disp.NextionEndCommand();
    }
    //    }
    //    digitalWrite(Steam_NC, HIGH);
    if (exe_proc == 0) //--------execute only once
    {
      /*
         This loop is to turn ON and off the solenoid valves. It has to be done once at the start of the process
      */
      digitalWrite(latchPin, LOW);
      shiftOut(dataPin, clockPin, MSBFIRST, B10100000);//-------Steam NC solenoid valve ON
      digitalWrite(latchPin, HIGH);
      digitalWrite(latchPin, LOW);
      shiftOut(dataPin, clockPin, MSBFIRST, B11111011);//------Steam NC solenoid ON, Steam NO solenoid OFF, Cooling water solenoid ON
      digitalWrite(latchPin, HIGH);
      exe_proc = 1;
    }
    Temp_read();//-----temperature read
    //---------flow check---------//
    if (flow_flag == 0) //------------------------if flow sensor is not overrided then enter
    {
      if (digitalRead(flow_switch) == HIGH) //---------check for flow sensor state. HIGH means less flow
      {
        Nextion.print("t16.font=6");//----change the font to display the error
        Nex_disp.NextionEndCommand();
        Nextion.print("t16.txt=\"Increase the flow\"");//---error message to user
        Nex_disp.NextionEndCommand();
        while (digitalRead(flow_switch) == HIGH && Exit == 0) //------remain inside until the state of flow is changed
        {
          /*
             Give flow error to user and remain in this loop until user sets the appropriate flow required or wait till 60 sec i.e. 1 min
             and terminate the process or exit the process.
             Because without cooling water the nitrogen analysis will not get correct results
          */
          if (dose_time != flow_value)
          {
            flow_value = dose_time;
            terminate  ++;
            if (terminate == 60) //------------if equals 60 sec then exit
            {
              dose_time = end_dosTime + 1;
              Exit = 1;
            }
          }
          buzzer_beep();//-----------------continous buzzer beep
        }
        Nextion.print("t16.font=6");//-------set foont when exiting from the loop
        Nex_disp.NextionEndCommand();
        terminate = 0;
      }
    }
    else
    {
      terminate = 0;
    }
    if (add_alkali == 1) //--------add 5ml alakli in between the process
    {
      /*
         There is a button given on the display to add alakli in between the process if user reqires
         It will add 5ml each time clicked
      */
      buzz = 0;
      //      buzzer_start();
      nc_no_delay = 0;
      digitalWrite(alkali_enb, LOW);
      while (nc_no_delay < (5 * alkali_calb)) //------5ml alkali addition
      {
        digitalWrite(alkali_pump, HIGH);
        delayMicroseconds(20);
        digitalWrite(alkali_pump, LOW);
        delayMicroseconds(1000);
        nc_no_delay++;
      }
      digitalWrite(alkali_pump, LOW);
      digitalWrite(alkali_enb, HIGH);
      add_alkali = 0;
      nc_no_delay = 5;
    }
  }
  //  }
  //------------------------------------------------ END DOSING ---------------------------------------//
  if ( end_dosTime <= dose_time || Exit == 1)
  {
    buzzer_beep();
    heat = 0;
    heat_check = 0;
    dose_time = 0;
    sample_remove = 0;
    dosing = 0;
    end_dosTime = 0;
    if (Exit == 0) //--------if process is completed
    {
      if (clean == 0) //-------------if not in cleaning process then eneter
      {
        /*
           Display the summary of the process on screen
        */
        Nextion.print("page 5");//-----go to page 5
        Nex_disp.NextionEndCommand();
        Nextion.print("t5.txt=\"NO\"");
        Nex_disp.NextionEndCommand();
        Nextion.print("t7.txt=\"" + String(dilu_water) + " ml\"");
        Nex_disp.NextionEndCommand();
        Nextion.print("t9.txt=\"" + String(dose_alkali) + " ml\"");
        Nex_disp.NextionEndCommand();
        Nextion.print("t11.txt=\"" + String(dose_acid) + " ml\"");
        Nex_disp.NextionEndCommand();
        Nextion.print("t13.txt=\"" + String(steam_power) + " %\"");
        Nex_disp.NextionEndCommand();
        Nextion.print("t15.txt=\"" + String(dosing_time) + " min\"");
        Nex_disp.NextionEndCommand();
        curr_page = 5;//-----------------update page variable
      }
      else//-----------------------------if cleaning process is completed then enter
      {
        Nextion.print("page 5");
        Nex_disp.NextionEndCommand();
        Nextion.print("t1.txt=\"Cleaning Cycle Completed\"");
        Nex_disp.NextionEndCommand();
        Nextion.print("t4.txt=\"Steam Power\"");
        Nex_disp.NextionEndCommand();
        Nextion.print("t5.txt=\"100%\"");
        Nex_disp.NextionEndCommand();
        Nextion.print("t6.txt=\"Dosing Time\"");
        Nex_disp.NextionEndCommand();
        Nextion.print("t7.txt=\"4 min\"");
        Nex_disp.NextionEndCommand();
        for (int i = 8 ; i <= 15 ; i++)
        {
          Nextion.print("vis t" + String(i) + ",0");
          Nex_disp.NextionEndCommand();
        }
        Nextion.print("vis b1,0");
        Nex_disp.NextionEndCommand();
        Nextion.print("vis b0,0");
        Nex_disp.NextionEndCommand();
        curr_page = 5;
        clean = 0;
      }
      //Update the cycle count and cycle total time in eeprom
      long cycle = Setting.eeprom_cycle_read(167, 168, 169, 170); //----read previous value from eeprom
      long timE = Setting.eeprom_cycle_read(171, 172, 173, 174); //eeprom location - 171,172,173,174 for time read
      cycle = cycle + 1;//--------update the value
      timE = timE + dosing_time;//-----update the value
      //Write updated value on EEPROM
      EEPROM.write(167, (cycle >> 24) & 0xFF);
      EEPROM.write(168, (cycle >> 16) & 0xFF);
      EEPROM.write(169, (cycle >> 8) & 0xFF);
      EEPROM.write(170, (cycle) & 0xFF);
      EEPROM.write(171, (timE >> 24) & 0xFF);
      EEPROM.write(172, (timE >> 16) & 0xFF);
      EEPROM.write(173, (timE >> 8) & 0xFF);
      EEPROM.write(174, (timE) & 0xFF);
    }
    else//----------if process is exited in between
    {
      Nextion.print("page 6");
      Nex_disp.NextionEndCommand();
      Nextion.print("t5.txt=\"" + String(dilu_water) + " ml\"");
      Nex_disp.NextionEndCommand();
      Nextion.print("t7.txt=\"" + String(dose_alkali) + " ml\"");
      Nex_disp.NextionEndCommand();
      Nextion.print("t9.txt=\"" + String(dose_acid) + " ml\"");
      Nex_disp.NextionEndCommand();
      Nextion.print("t11.txt=\"" + String(steam_power) + " %\"");
      Nex_disp.NextionEndCommand();
      Nextion.print("t13.txt=\"" + String(mint) + ":" + String(sec) + " min\"");
      Nex_disp.NextionEndCommand();
      curr_page = 6;
      Previous_page = 6;
    }
    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, B00101000);    // Steam_NC, Steam_NO OFF
    digitalWrite(latchPin, HIGH);
    delay(2000);
    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, B00100000);  //Steam_NC ON, Cooling_water OFF
    digitalWrite(latchPin, HIGH);
    Nextion.print("vis t16,1");
    Nex_disp.NextionEndCommand();
    if (drain_en == 1 && Exit == 0) //---------enter if drain is enable and process is completed not exited
    {
      Nextion.print("t16.txt=\"Tube Draining!\\rPlease Wait\"");
      Nex_disp.NextionEndCommand();
      drain_wait = 1;//---------------------start the counter in timer
      while (wait <= 40 && Exit == 0) //-------drain test tube start the pump
      {
        digitalWrite(drain_pump, HIGH); //--------turn ON peristaltic pump
      }
//      drain_wait = 0;//-------turn off the counter increment
      digitalWrite(drain_pump, LOW);    //--------turn OFF the pump
      wait = 0;
      delay(1000);
      //        delay(40000);
     Nextion.print("t16.txt=\"Distilled Water Filling!\\rPlease Wait\"");
      Nex_disp.NextionEndCommand();
      digitalWrite(latchPin, LOW);
      shiftOut(dataPin, clockPin, MSBFIRST, B00110011);  //-----------set the direction of the pump
      digitalWrite(latchPin, HIGH);
      digitalWrite(water_sol, HIGH);
      digitalWrite(water_pump, HIGH);
      delay(4500);  //delay for 65 ml water dispense :: *water_calb :: 6 sec= 90 ml , 5.5SEC = 80 ml:: initially =  100 ml
      digitalWrite(water_pump, LOW);  //------------------turn off the water pump
      digitalWrite(water_sol, LOW);   //-----------turn off the solenoid valve
      delay(1000);  //Wait for 1 sec

      //100 ml Draining Distilled Water
      Nextion.print("t16.txt=\"Tube Draining!\\rPlease Wait\"");
      Nex_disp.NextionEndCommand();
      drain_wait = 1;                  //---------------------start the counter in timer
      while (wait <= 20 && Exit == 0)  //-------drain test tube start the pump
      {
        digitalWrite(drain_pump, HIGH);  //--------turn ON peristaltic pump
      }
      digitalWrite(drain_pump, LOW);  //--------turn OFF the pump
      drain_wait = 0;  //-------turn off the counter increment
      wait = 0;
      //-------------------------------------------------------------------------------------------------

    }
    /*
      titra = 1;//------set variable to 1
      if(hnd_shk == 1 && titra == 1 && Exit == 1)//-----if handshake is done and if process is exited in between then enter
      {
      Serial3.println(":TABT:");
      chk_ack(":ACK:");//----------check for :ACK: this will be received from Titrator side after sending the :TABT:
      }
      if(hnd_shk == 1 && titra == 1 && Exit == 0)
      {
      Serial3.println(":TON:");
      //        titra = 2;
      chk_ack(":ACK:");
      }
      if(hnd_shk == 1 && titra == 2 && Exit == 0)
      {
      Nextion.print("t16.txt=\"Titration\\rIn Process..\"");
      Nex_disp.NextionEndCommand();
      chk_ack(":TEND:");

      }
      if(hnd_shk == 1 && titra == 3 && Exit == 0)
      {
      Serial3.println(":ACK:");
      Nextion.print("t16.txt=\"Titration\\rCompleted\"");
      Nex_disp.NextionEndCommand();
      delay(2000);
      }*/
    //      beaker_rinsing();
    titra = 0;
    Exit = 0;
    stage = 4;
    tube_remove();
    if (clean == 0)
    {
      //       next_process();
    }
    ///////////////////////////////////for autotitrator/////////////////////////
    //send process completion signal to titrator
    //wait for titration completion msg from titrator
    //start the pump for beaker washing
    //     digitalWrite(titra_drain_pump, HIGH);
    //     delay(4000);
    //     digitalWrite(titra_drain_pump, LOW);
    //     digitalWrite(titra_fill_pump, HIGH);
    //     delay(4000);
    //     digitalWrite(titra_fill_pump, LOW);
  }
}
/*
  void Pclass :: chk_ack(String receive)
  {
  uint8_t pre_titra = titra;
  connec_chk = 1;
  int time_out_t =120;
  if(titra == 2)
  {
    time_out_t = 1200;
  }
  while(titra == pre_titra && timeout <= time_out_t)
  {
    //wait till serial or ACK is received.
    unsigned int upto = receive.length();
    if(Serial3.available() >= upto)
    {
      String in_str;
  //      unsigned int upto = strlen(receive);

      for(int i=0; i < upto ; i++)
      {
        in_str += char(Serial3.read());
      }
      if(in_str.indexOf(receive) != -1)
      {
        titra = titra + 1;
      }
      else
      {
        while(Serial3.available() > 0)
        {
          char waste = Serial3.read();
        }
      }
    }
    else
    {
      if(titra == 1 && Exit == 1)
      {
        Serial3.println(":TABT:");
      }
      else if(titra == 1 && Exit == 0)
      {
        Serial3.println(":TON:");
      }
    }
  }
  if(timeout >= time_out_t)
  {
    hnd_shk = 0;
    titra = 0;
  }
  timeout = 0;
  connec_chk = 0;
  }
*/
//void Pclass :: beaker_rinsing()
//{
//
//}

//----------------------------------------------------------------------------------------------------------------
/*                                           AUTO TITRATOR                                                       */


void Pclass ::ATT_Start(char x)
{
  Wire.beginTransmission(8); // transmit to device #8
  Wire.write(x);              // sends one byte
  Wire.endTransmission();    // stop transmitting
  
}

void Pclass ::ATT_Stop()  //NOT REQUIRED
{
  Wire.beginTransmission(8); // transmit to device #8
  Wire.write('1');              // sends one byte
  Wire.endTransmission();    // stop transmitting
}

void Pclass ::ATT_clean()
{
  if (cln == 1)
  {
    Wire.beginTransmission(8); // transmit to device #8
    Wire.write('c');              // sends one byte
    Wire.endTransmission();    // stop transmitting
    cln = 0;
  }
  if (drain_status == 1)
  {
    digitalWrite(drain_pump, HIGH);  //--------turn ON peristaltic pump
  }
  else if (drain_status == 0)
  {
    digitalWrite(drain_pump, LOW);  //--------turn OFF peristaltic pump
  }
}

//-------------------------------------------------------------------------------------------------------------------

void Pclass :: tube_remove()
{
  while (tube_check == 0)
  {
    tube_change = 1;
    //    Nextion.print("vis t16,1");
    //    NextionEndCommand();
    Nextion.print("t16.txt=\"Remove Test Tube !\"");
    Nex_disp.NextionEndCommand();

    //NEW
    //         Wire.beginTransmission(8); // transmit to device #8
    //        //         Wire.write("x is ");        // sends five bytes
    //        Wire.write('s');              // sends one byte
    //        Wire.endTransmission();    // stop transmitting

    buzzer_beep();
    tube_sense();
  }
  tube_change = 0;
  Nextion.print("vis t16,0");
  Nex_disp.NextionEndCommand();
  Nextion.print("b2.pco=0");
  Nex_disp.NextionEndCommand();
  Nextion.print("b0.pco=0");       //for cleaning cycle enable
  Nex_disp.NextionEndCommand();
  if (att_on == 1)
  {
    Nextion.print("page 23");
    Nex_disp.NextionEndCommand();
    curr_page = 23;
    att_on = 0;
  }

}

void Pclass :: end_wait()
{
  curr_page = 1;
  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, MSBFIRST, B00100000);
  digitalWrite(latchPin, HIGH);
  digitalWrite(ssr, LOW);
  digitalWrite(water_sol, LOW);
  digitalWrite(boric_pump, LOW);
  digitalWrite(alkali_pump, LOW);
  digitalWrite(water_pump, LOW);
  digitalWrite(boric_enb, HIGH);
  digitalWrite(alkali_enb, HIGH);
  digitalWrite(water_enb, HIGH);
  dosing = 0;
  dose_time = 0;
  heat_check = 0;
  heat = 0;
  Nextion.print("page 1");
  Nex_disp.NextionEndCommand();
  nc_no_delay = 0;
  clean = 0;
  Exit = 0;
  stage = 0;
}

//--------------------STEAM DUTY SELECTION-------------//
void Pclass :: duty_cycle()
{
  if (steam_power >= 10 && steam_power < 100)
  {
    if (steam_power >= 10 && steam_power <= 30)
    {
      y1 = 3;
      x1 = 7;
    }
    else
    {
      y1 = (steam_power / 10);
      x1 = 10 - (steam_power / 10);
    }
  }
  else if (steam_power == 100)
  {
    y1 = 9;
    x1 = 1;
  }
  else if (steam_power <= 0 || steam_power >= 101)
  {
    y1 = 3;
    x1 = 7;
    steam_power = 30;
  }
}

//----------------------------------------------------------------BUZZER START------------------------------------------------------------//
void Pclass :: buzzer_start()
{
  digitalWrite(buzzer, HIGH);
  delay(500);
  digitalWrite(buzzer, LOW);
  delay(200);
  digitalWrite(buzzer, HIGH);
  delay(500);
  digitalWrite(buzzer, LOW);
}


Pclass Proc = Pclass();
