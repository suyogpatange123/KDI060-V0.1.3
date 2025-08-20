/*
   74HC595 Multiplexing bits function:-
      Bit0   |   Bit1    |    Bit2     |    Bit3       |  Bit4     |      Bit5     |   Bit6   |  Bit7
   Direction | Direction | Boiler Fill | Cooling Water | Direction | Not Connected | Steam NO | Steam NC
   -> Communication between TFT Touch display and Controller is UART
   -> Communication between RTC and Controller is I2C
   -> Communication between Temperature sense IC i.e. MAX31865 is SPI
*/

#include "Arduino.h"
#include "Ext_Var.h"

#define PERIOD_EXAMPLE_VALUE (0x00C2)//----timer overflow flag value

//void date_time_refresh();

//Ticker refresh(date_time_refresh, 5000, 0, MILLIS);

void Nextion_disp_chk();//----Ticker function
//void I2c_Reader();
//void stepperPulse();
//----This checks the input or data received from Touch display
Ticker refresh(Nextion_disp_chk, 100, 0, MILLIS);//------Nextion display touch event monitor (100 ms)

//Ticker motor(stepperPulse, 1000, 0, MICROS_MICROS);

int inc = 0;
volatile unsigned int y1 = 0;
volatile unsigned int x1 = 0;
int x = 0, y = 0;
boolean toggle1 = 0;
int tube_load = 0;
int pump_cal = 0;
uint8_t calb = 0;
int amt = 10;
uint8_t drain_en = 0;
uint8_t chek = 0;
byte Est_ep=0;

bool attFlag = 0, attExit = 0,estFlag=0,TitrateFlag=0,TitrateVal=0,titrateExit=0; //NEW
bool attLoopFlag = 0;

boolean drain_status = 0;

int mV_i2c = 0; //NEW
int ep_i2c = 0; //NEW

int Override_flag = 15;
uint8_t save = 0;
uint8_t date_time_run = 1;
uint8_t back_status = 0;

void setup()
{
  Wire.pins(2, 3);
  Wire.begin();
  //  Nextion.pins(12,13);
  Nextion.begin(115200);//--------for communication with touch screen display
  Serial3.pins(12, 13); //----------for auto titrator and pc communication
  Serial3.begin(115200);//--------for auto titiator and pc communication
//  Serial3.println("Started!");
  Proc.SETUP();
  Nex_disp.SETUP();
  Setting.SETUP();
  preset.SETUP();
  cli();
  /* enable overflow interrupt */
  TCA0.SINGLE.INTCTRL = TCA_SINGLE_OVF_bm;

  /* set Normal mode */
  TCA0.SINGLE.CTRLB = TCA_SINGLE_WGMODE_NORMAL_gc;

  /* disable event counting */
  TCA0.SINGLE.EVCTRL &= ~(TCA_SINGLE_CNTEI_bm);

  /* set the period */
  TCA0.SINGLE.PER = PERIOD_EXAMPLE_VALUE;

  TCA0.SINGLE.CTRLA = TCA_SINGLE_CLKSEL_DIV1024_gc | TCA_SINGLE_ENABLE_bm;/* set clock
  source (sys_clk/256) */
  /* start timer */
  sei();
  refresh.start();
  drain_en = EEPROM.read(5);//-----------Test Tube drain enable disable status flag(read status from eeprom)
  Override_flag = EEPROM.read(0);//------Sensor enable disable status flag(read status from eeprom)
  int val = 0;//--to only get value from 2 address location intialized a variable of data type int(temperory variable)
  EEPROM.get(1, val); //-------------------Read calibration value of Acid peristaltic pump
  acid_calb = val;//---------------------Transfer value to actual variable used in code
  //   acid_calb = EEPROM.read(1); //-------only for testing
  alkali_calb = EEPROM.read(3);//--------Alkali(NaOH)peristaltic pump calibration value read from eeprom
  water_calb = EEPROM.read(4);//---------Distilled Water peristaltic pump calibration value read from eeprom
  prob_err = EEPROM.read(166);//---------Temperature probe error value read from eeprom
  alkali_calb=alkali_calb*2;
  prob_err = prob_err;
  //   checkbox_count = EEPROM.read(164);

  //NEW
  //  Wire.beginTransmission(8); // transmit to device #8
  //  Wire.write("I2C started");   // sends five bytes
  //  Wire.endTransmission();    // stop transmitt



  //new
  //   Nextion.print("page 1");//----------------go to page 1
  //   Nex_disp.NextionEndCommand();
  //   curr_page = 1;//


}

//-------------------------Ticker to check the data received from the touch display----------------------------//
void Nextion_disp_chk()
{
  Nex_disp.Nextion_serial_listen();//------------check for data from display
}

//void stepperPulse()
//{
//  digitalWrite(boric_pump, HIGH);
//  delayMicroseconds(20);
//  digitalWrite(boric_pump, LOW);
//  nc_no_delay++;
//}

//------------------------------------------------TIMER INTERRUPT-------------------------------------------------------------//
ISR(TCA0_OVF_vect)//---10ms timer interrupt
{
  //  Nex_disp.Nextion_serial_listen();
  refresh.update();//---ticker update for nextion disp check
  inc++;
  if (inc >= 100) //-----enter after 1 sec completion.
  {
    inc = 0;
    chek++;
    if (date_time_run == 0) //-----date_time check update loop
    {
      if (chek >= 60) //-------Enter loop after every 60 sec.
      {
        date_time_run = 1;//----if this variable is 1 then the date time is updated on the display
        chek = 0;
      }
    }
    if (curr_page == 8 || pump_cal == 4) //-------background boiler fill off when inside pump priming function and also turn off the heater
    {
      digitalWrite(latchPin, LOW);
      shiftOut(dataPin, clockPin, MSBFIRST, B00110011);//------turn OFF boiler fill
      digitalWrite(latchPin, HIGH);
      digitalWrite(water_pump, LOW);//-------------------------Peristaltic pump off
      digitalWrite(ssr, LOW); //---------------------------------heater Off
    }
    if (dosing == 1) //--------steam dosing time updation loop
    {
      dose_time = dose_time + 1;//----increament variable after every 1 sec
    }
    if (drain_wait == 1) //------wait time update loop
    {
      wait ++;//---------increment after every 1 sec
    }
    if (connec_chk == 1) //------auto titrator timeout time updation loop
    {
      timeout ++;//---------increment after every 1 sec
    }
    if (toggle1)//-------------heater on off duty cycle loop
    {
      if (!heat)
      {
        digitalWrite(ssr, LOW);
        toggle1 = 1;
      }
      else
      {
        digitalWrite(ssr, LOW);
        x++;
        if (x == x1 || x >= x1)
        {
          toggle1 = 0;
          x = 0;
        }
        else
          toggle1 = 1;
      }
    }
    else
    {
      if (heat_check)
      {
        digitalWrite(ssr, HIGH);
      }
      y++;
      if (y == y1 || y >= y1)
      {
        toggle1 = 1;
        y = 0;
      }
      else
        toggle1 = 0;
    }
  }
  TCA0.SINGLE.INTFLAGS = TCA_SINGLE_OVF_bm;//---------update timer flag
}


void loop()
{
//    Serial3.println(alkali_calb); 
//    I2c_Reader();
  //NEW
  if (attLoopFlag == 1) //-------------------if page 5 and clean process button is pressed then execute this loop
  {

    I2c_Reader();

  }
  if (curr_page >= 1) //------If display page is 1(HOME Screen)
  {
//        Serial3.println("Borosil");
    if (date_time_run == 1 || curr_page != Previous_page) //-------check for time and update it when page is changed and update flag is 1
    {
      Nex_disp.rtc_check();//-------rtc time check and update loop
      Previous_page = curr_page;//-----previous value update with current value //--if page is changed then update date time
      date_time_run = 0;//-------------reset update flag
    }
  }
  ////////////////////////// Background boiler fill and heater ////////////////////
  if (stage == 0 && curr_page != 8 && pump_cal != 4)
  {
    if (curr_page >= 1)
    {
      back_ground_process();//------back ground fill and heat check loop
    }
  }
  /////////////////////////////////////////////////////////////////////////////////
  switch (curr_page) //-----------Execute loops according to the display page
  {
    case 0://---------------------------------Welcome screen / Version display
      delay(500);
      Nextion.print("t0.txt=\"V_0.1.3\"");//-----version name display on screen
      Nex_disp.NextionEndCommand();//-----------send end command bits
      delay(5000);//----------------------------delay 5 sec
      Nextion.print("page 1");//----------------go to page 1
      Nex_disp.NextionEndCommand();
      curr_page = 1;//----------------update page status variable
      //////////////////
      break;
    //////////////////////////////////////////////////////////////////////////////////////////
    case 1://---------------------------------------HOME Screen
      //       if(hnd_shk == 1)//-------------------------Use this if auto titrator is been used with KDI unit
      //       {
      //          Nextion.print("t0.txt=\"HND\"");
      //          Nex_disp.NextionEndCommand();
      //       }
      break;
    ////////////////////////////////////////////////////////////////////////////////////////
    case 2://----------------------------------------User Input
      if (preset_stg >= 2) //----------------if a preset is selected then it will go to user input/edit screen to run or edit the values.
      {
        preset.preset_selc();//------------edit mode of preset
      }
      else if (preset_stg == 0) //-----------if not in preset then enter
      {
        if (once == 0) //--------------------------------------------Execute only once
        {
          Nextion.print("t0.txt=\"Home > New Process\"");//--------Print or send the text to display on t0 ID text box
          Nex_disp.NextionEndCommand();//--------------------------Communication or command END func.
          Nextion.print("vis b1,0");//-----------------------------hide/invisible button b1 on the screen(This is used for save preset option)
          Nex_disp.NextionEndCommand();
          Nextion.print("n0.val=" + String(dose_alkali));//---------Alkali value display in numerical box n0
          Nex_disp.NextionEndCommand();
          Nextion.print("n1.val=" + String(dose_acid));//-----------Acid value display in numerical box n1
          Nex_disp.NextionEndCommand();
          Nextion.print("n2.val=" + String(dilu_water));//----------Distilled water value display in numerical box n2
          Nex_disp.NextionEndCommand();
          Nextion.print("n3.val=" + String(steam_power));//---------Steam Power value display in numerical box n3
          Nex_disp.NextionEndCommand();
          Nextion.print("n4.val=" + String(wait_time));//-----------Wait time value display in numerical box n4
          Nex_disp.NextionEndCommand();
          Nextion.print("n5.val=" + String(dosing_time));//---------Steam dosing time value display in numerical box n5
          Nex_disp.NextionEndCommand();
          once = 1;
        }
        Override = 0;
      }
      if (change_page == 1) //----------if BACK is pressed while on user input screen then enter in this loop
      {
        /*
           This variable change_page is set as 1 in Nex_disp.cpp line no. 402(button 2 - case 2)
        */
        if (preset_stg == 0) //-----------if its not in preset then enter in this loop
        {
          /*
             When pressed NEW Process and entered in the user input thenexecute this loop
          */
          printt = 0;
          once = 0;
          Nextion.print("page 1");//-------Go to page 1 i.e. HOME screen
          Nex_disp.NextionEndCommand();
          curr_page = 1;//-----------------Update current page variable
        }
        else if (preset_stg >= 2)
        {
          /*
             When gone to user input screen through presets then execute this loop
          */
          Nextion.print("page 14");//-------Go to page 14 i.e. Preset screen
          Nex_disp.NextionEndCommand();
          curr_page = 14;//-----------------update page variable
          preset_stg = 1;//----------------set preset_stg to 1
          exe = 0;
        }
        change_page = 0;//-------reset the variable
      }
      break;
    ///////////////////////////////////////////////////////////////////////////////////////////////
    case 3://------------------------------------------Sensor override warning and door and tube sense
      if (dosing_time <= 20 && dosing_time >= 1) //-----------if steam dosing time is under the range then execute
      {
        digitalWrite(water_pump, LOW);//--------------------Turn off the boiler fill peristaltic pump

        /*
           Check if the sensor is disabled and give the message on the display for user to understand.
           If sensor is not disabled then check the sensor status.
           For Eg -> IF reagent level sensor is enabled then check the level and if not ok then give warning message to user.
           Check for the Door and test tube sensor status and if not ok then give error message on the display.
        */
        Proc.sensor_override_check();//---------Check the level sensor status of reagents bottle
        if (Override == 0)
        {
          Proc.tube_sense();//---------test tube sense
          Proc.door_sense();//---------Door sensor / limit switch sense
          Proc.flow_check();//---------Inlet water flow sense
        }
      }
      else//--------------------------------------else stay on the same page do not proceed
      {
        curr_page = 2;//----------------------update variable
        Nextion.print("page 2");//-----------Go to page 2
        Nex_disp.NextionEndCommand();
        once = 0;
      }
      break;
    /////////////////////////////////////////////////////////////////////////////////////////////
    case 4://----------------------------------complete process execution
      if (stage == 1)
      {
        Proc.boiler_fill();//-------------------Boiler fill loop
      }
      else if (stage == 2)
      {
        Proc.dose_reagent();//-----------------Dose reagent
      }
      else if (stage == 3)
      {
        Proc.steam_dosing();//-----------------Steam dosing
      }
      break;
    ////////////////////////////////////////////////////////////////////////////////////////////
    case 5://----------------------------------------clean process screen
      //      back_ground_process();
      if (clean == 1) //-------------------if page 5 and clean process button is pressed then execute this loop
      {
        stage = 1;//------------------repeat all the stages and execute the clean process
        curr_page = 4;
        Nextion.print("page 4");//--------------go to page 4
        Nex_disp.NextionEndCommand();
      }
      //      else if(clean == 3)
      //      {
      //        stage = 0;
      //        curr_page = 1;
      //        Nextion.print("page 1");
      //        Nex_disp.NextionEndCommand();
      //        clean = 0;
      //      }
      break;
    //////////////////////////////////////////////////////////////////////////////////////
    case 6://--------------------------------Process Completed or terminate screen
      //      back_ground_process();
      break;
    //////////////////////////////////////////////////////////////////////////////////////
    case 7://--------------------------Settings Screen
      if (attExit == 1) //Exit From ATT//NEW
      {
        Proc.ATT_Stop();
        attExit = 0;
      }

      break;
    ////////////////////////////////////////////////////////////////////////////////////////
    case 8://------------------------SETTINGS --> PUMP priming screen
      Proc.pump_priming();
      //      Nex_disp.rtc_check();
      break;
    //////////////////////////////////////////////////////////////////////////////////////
    case 9://------------------------SETTINGS --> PUMP calibration screen
      /*
         Wait for the user input
         User selects the pump it wants to calibrate by clicking on the pump name on the display
      */
      //      Nex_disp.rtc_check();  //new
      break;
    //////////////////////////////////////////////////////////////////////////////////////
    case 10://------------------------SETTINGS --> PUMP calibration screen
      /*
         3 Pumps to calibrate:-
         1) Acid (Stepper motor peristaltic pump)- 2 point calibration
         2) Alkali(NaOH) (Stepper motor peristaltic pump)- 1 point calibration
         3) Distilled Water (24V DC motor peristaltic pump)- 1 point calibration
      */
      Setting.Pump_calb();//---------Calibrate the selected pump by user
      break;
    //////////////////////////////////////////////////////////////////////////////////////
    case 11://------------------------SETTINGS --> Sensor override
      /*
         User can enable and disable the sensor.
         Click on the sensor name tab to enable or disable the sensor
         By clicking on save the status is store on eeprom permanently
      */
      Setting.Override_sensor();//---------------Sensor enable or disable
      break;
    //////////////////////////////////////////////////////////////////////////////////////
    case 12:
      /*
         Set or change the date and time.
         User can change the date and time if there is a time lag or other issue
      */
      Setting.set_date_time();//------Change date and time
      break;
    /////////////////////////////////////////////////////////////////////////////////////
    case 13://------------------------Customer help screen
      /*
         This screen contains the QR code of the operating manual and the customer care no.
      */
      //    Nex_disp.rtc_check();
      break;
    ///////////////////////////////////////////////////////////////////////////////////////
    case 14://----------------------preset
      /*
         It contains pre defined programs for different samples.
         User can scroll through different samples and select 1 to start the process.
         It contains 40 predefined presets and 10 user defined presets
         User can edit its own method of analysis by editing the user defined presets.
         User can click on the check box preset on the left of the sample tab to make it as favorates.
         User can select 6 such samples maximum as favoraites.
         This selected samples will be seen in the favorates tab which is present on Home screen
      */
      preset.preset_selc();
      break;
    //////////////////////////////////////////////////////////////////////////////////////
    case 15://----------------------------------DATA
      /*
         Option display:-
         1) Nitrogen Calculation 2) Protein Calculation
         This screen will display and wait for user to select between 2 option
      */
      break;
    ////////////////////////////////////////////////////////////////////////////////////
    case 16://-------------------------------Parameter / Type of sample Selection for data calculation
      /*
             Display the list of type of sample for user to select for calculation
      */
      Setting.data_selection();
      break;
    /////////////////////////////////////////////////////////////////////////////////////
    case 17://--------------------------------Nitrogen calculation
      /*
          Calculate the percent Nitrogen of the sample selected.
          User have to input the following paramenters:-
          1) Sample Weight 2) Burret Reading 3) Normality
          By Clicking on calculate this parameters are put in formula and %Nitrogen is calculated and display on the screen
      */
      Setting.nitrogen_calculation();
      break;
    /////////////////////////////////////////////////////////////////////////////////////
    case 18://--------------------------------Protein calculation
      /*
          Calculate the percent Nitrogen and Protein of the sample selected.
          User have to input the following paramenters:-
          1) Sample Weight 2) Burret Reading 3) Normality 4) Protein factor
          By Clicking on calculate this parameters are put in formula and %Nitrogen and %Protein is calculated and display on the screen
      */
      Setting.protein_calculation();
      break;

    case 20://------------------------------Reset all the eeprom values to default
      /*
         It contains 3 setting option:-
         1) Factory Reset - Reset all the setting to default
         2) Temperature probe error - Enter the error value in temperature probe.
         3) Cycle count - Get the track of the no. of cycle and time the machine is operated. It calculate the cycle time / process time
      */
      Setting.factory_reset();
      break;
      case 22://-----------------------------ATT ON/OFF page
      /*
         */
//          Serial3.println("On ATT page");
      
      break;
    case 23 :
      if (attFlag == 1) //-------------------if page 5 and clean process button is pressed then execute this loop
      {
        Proc.ATT_Start('s');
        I2c_Reader();
        Nextion.print("n0.val=" + String(mV_i2c));//---------mV value display in numerical box n0
        Nex_disp.NextionEndCommand();
        attLoopFlag = 1;
        //        Nextion.print("x1.val=" + String(ep_i2c));//--------- value display in numerical box n0
        //        Nex_disp.NextionEndCommand();
  
        if(estFlag == 1)
        {
         Wire.beginTransmission(8); // transmit to device #8
            //Wire.write("lowval");
            String ev = "estval";
            Wire.write(ev.c_str());
            Wire.write(highByte(Est_ep)); 
            Wire.write(lowByte(Est_ep));
           // Wire.write(cal_val);            
            Wire.endTransmission();    // stop transmitting
            estFlag=0;
        }   
        attFlag = 0;
      }//later ==0
      //    if(attExit==1)
      //      {
      //        Proc.ATT_Stop();
      //        attExit=0;
      //      }
//      Proc.ATT_clean();
      break;

    //NEW
    case 24 :    //Pump calibration for ATT Pump


      Setting.Pump_calb();

//          if(newflag==1)
//         {
//           Wire.beginTransmission(8); // transmit to device #8
//           Wire.write('k');
//           Wire.endTransmission();
//           newflag
//         }
       break;

        case 25://-----------------------------New process 
      /*
       * User will select from two options namely Nitrogen or protein
         */
//       Serial3.println("On KDI060 page");
      break;
      case 26://-------------------------------Parameter / Type of sample Selection for data calculation
      /*
             Display the list of type of sample for user to select for calculation
      */
     Setting.data_selection();
      break;
      case 27://-------------------------------Set Parameters for process init.
      /*
             Display the list of type of sample for user to select for calculation
      */
    
      break;

      case 28://-------------------------------Titration completed
      /*
             Display the calculation for nitrogen samples
      */
      if(pro == 1){Setting.protein_calculation();}//pro =0;}//if protein is enable
        else
        Setting.nitrogen_calculation();// if nitrogen is enable
      break;
        case 29://-------------------------------Parameter / Type of sample Selection for data calculation
      /*
             Display the list of type of sample for user to select for calculation
      */
    
      break;
      case 30://------------------------------ volume cross check page
      /*
             volume cross check page
      */
      if(TitrateFlag== 1)
      {
       Proc.ATT_Start('t');
//       I2c_Reader();
//       attLoopFlag = 1;
       TitrateFlag=0;
      }
      if(TitrateVal== 1)
      {
        Proc.ATT_Start('j');
         I2c_Reader();
//         TitrateVal=0;
      }
      else if(titrateExit==1)
      {
        Proc.ATT_Start('1');
        titrateExit=0;
        curr_page = 1;
        }
      break;
       case 31://------------------------------clean page
      /*
             Clean page
      */
        Proc.ATT_clean();
      break;
      
  }
 

//}
if ( Exit == 1) //------when process is exit in between
{
  printt = 0;
  once = 0;
  temp_prb_err = 0;
  Proc.end_wait();
}
}

//------------------------------------Background Boiler Filling and heating-------------------------//
void back_ground_process()
{
  /*
     If boiler is not filled or temperature is under 98 then execute this loop
     It continously checks the status of the sensor.
     back_status = 1 -> Start boiler fill. Boiler fill starts after turning ON solenoid valve ON and running the peristaltic pump
     back_status = 2 -> Stop boiler fill.
     After filling the boiler turn ON the heater if temp is below 98 degree and the probe is OK.
  */
  if (digitalRead(Boiler_level) == HIGH && digitalRead(water_level) == HIGH) //----if boiler level is low and water in Can/bottle is OK then enter
  {
    back_status = 1;//-----set variable to 1
  }
  if (back_status == 1 && Exit == 0) //-----only when back_status is 1
  {
    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, B00100100);//---------------Boiler fill solenoid ON
    digitalWrite(latchPin, HIGH);
    digitalWrite(water_pump, HIGH);//---------------------------------Turn ON peristaltic pump
    back_status = 2;
    if (curr_page == 1) //--------if its on Home page
    {
      Nextion.print("t1.txt=\"Boiler Filling\"");//-------------Display Boiler filling message on Home screen at the right up corner of display
      Nex_disp.NextionEndCommand();
    }
  }
  else if (digitalRead(Boiler_level) == LOW && back_status == 2)
  {
    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, B00110011);//----------Boiler fill solenoid off
    digitalWrite(latchPin, HIGH);
    digitalWrite(water_pump, LOW);//-----------------------------Peristaltic pump Off
    back_status = 0;
  }
  if (temp >= 98 || temp_prb_err == 1) //-----if temp is greater than 98 or probe is faulty
  {
    digitalWrite(ssr, LOW);//---------------turn OFF the heater
    if (back_status == 0 && curr_page == 1) //----if boiler filled and temp is greater than 98 then execute
    {
      Nextion.print("t1.txt=\" \"");//------Clear the display or text box t1
      Nex_disp.NextionEndCommand();
    }
  }
  if (temp < 98 && Exit == 0 && digitalRead(Boiler_level) == LOW) //----Check for temp and boiler fill condition
  {
    if (temp_prb_err == 0) //----if probe is ok
    {
      digitalWrite(ssr, HIGH);//---------Turn ON heater
      if (curr_page == 1) //--------if its on Home page
      {
        Nextion.print("t1.txt=\"Boiler Heating\"");
        Nex_disp.NextionEndCommand();
      }
    }
  }
  Proc.Temp_read();//-------Read the current temperature
}

void I2c_Reader()
{
  //   Wire.requestFrom(8,2 );    // request 6 bytes from slave device #8 //6 :: 2byte->mv, byte->BR
  //  while (Wire.available()) // slave may send less than requested
  //  {
  //     mV_i2c = Wire.read() << 8; // receive a byte as character
  //     mV_i2c |= Wire.read();
  //
  //    Serial3.print(mV_i2c);         // print the character
  //  }


  // Request 8 bytes from slave with address 9
  Wire.requestFrom(8, 8);

  if (Wire.available() >= 8)
  {
    byte receivedData[8];
    for (int i = 0; i < 8; i++) {
      receivedData[i] = Wire.read();
    }

    mV_i2c = (receivedData[0] << 12) | (receivedData[1] << 8) | (receivedData[2] << 4) | (receivedData[3]);
    ep_i2c = (receivedData[4] << 12) | (receivedData[5] << 8) | (receivedData[6] << 4) | (receivedData[7]);

//    Serial3.print("Received Int mV_i2c 1: ");
//    Serial3.println(mV_i2c);
//    Serial3.print("Received Int ep_i2c 2: ");
//    Serial3.println(ep_i2c);
    if (ep_i2c > 10 && attLoopFlag == 1)
    {
      attLoopFlag = 0;
//      Serial3.println("ep value recieved");
      Nextion.print("x1.val=" + String(ep_i2c));//--------- value display in numerical box n0
      Nex_disp.NextionEndCommand();
      Nextion.print("page 28");
      Nex_disp.NextionEndCommand();
      burtte_teading = ep_i2c / 100.0;
      calculate = 1;//-----------------set the calculate variable
//      Serial3.println(burtte_teading);
      curr_page = 28;
    }
   else if(TitrateVal==1)
   {
     Nextion.print("x0.val=" + String(ep_i2c));//--------- value display in numerical box n0
      Nex_disp.NextionEndCommand();
      TitrateVal=0;
    }
  }
}



//void Pclass :: disp_int_stop_start(int stat)
//{
////  Serial3.println(stat);
//  stat ? refresh.stop() : refresh.start();
//}
