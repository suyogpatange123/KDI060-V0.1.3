#include "Arduino.h"
#include "Ext_Var.h"

//--------------------Variables for Acid pump two point calibration------------//
float RawLow = 0.0;
float RawHigh = 0.0;
int ReferenceLow = 10;
int ReferenceHigh = 90;
//----------------------------------------------------------------------------//
//-----------------Variables for Data Calculation------------------------------//
uint8_t show = 0;
String nitrogen[5] = {"Select", "Nitrogen Analysis" , "Water/Brewery" , "Soil" , "Pharmaceutical"};
String protein[8] = {"Select", "Food/Feed (6.25)" , "Dairy (6.38)" , "Cookies (5.8)" , "Factor 1 (5.3)" , "Factor 2 (5.18)" , "Factor 3 (5.46)" , "Factor 4 (5.71)"};
//float factors[7] = {6.25, 6.38, 5.8, 5.3, 5.18, 5.46, 5.71};
int factors[7] = {625, 638, 58, 53, 518, 546, 571};
float sample_weight = 0.0;
float burtte_teading = 0.0;
float normality = 0.0;
float Nitrogen = 0.0;
float Protein = 0.0;
float protein_factor = 0.0;
uint8_t send_data = 0;
//-----------------------------------------------------------------------------//
uint8_t one = 0;
int cal_val = 0;
uint8_t fact = 0;

//----------------------Data and time variables---------------------------------//
int dayy, monthh, yearr, hourr, minutee = 0;

Sclass::Sclass()
{}

void Sclass :: SETUP()
{

}

/////////////////////////// PUMP CALIBRATION ////////////////////////////
void Sclass :: Pump_calb()
{
  /*Pump calibration is used to calibrate the error in peristaltic pump and to get the accurate dispensing
     of reagents.
     pump_cal = 1 --> Acid pump calibration (Two point calibration)   //When the pump button is clicked then the pump_cal variable value is setted
     pump_cal = 2 --> Alkali pump calibration (One point calibration) //accordingly in Nex.disp.cpp tab in button check loop.
     pump_cal = 3 --> Water pump calibration (One point calibration)
     pump_cal = 5 --> Titrator pump calibration (2 point calibration)  //NEW ATT
     printt variable is used to execute some loop in this function once.
     calb variable defines the stages of calibration process.
     calb = 0 means -> Dispensing message display on screen and dispensing the reagent.
     calb = 1 means -> Giving dispensing completion message. In case of acid pump this will ask for user input for starting 2nd point calibration
                       dispensing of reagent.
     When calb = 1 wait for user input. When user clicks on save button on display the value entered by user is send from display and read by the controller
     and the calibration value is calculated after putting the measure value in formula, and is saved on EEPROM.
  */
  if (pump_cal == 1) //------------------------------Acid pump calibration
  {
    if (printt == 0) //-----------------One time execution loop
    {
      /*
         Display all the messages on the page 10 of the display
      */
      //      previous_minutte = 0;

      Nextion.print("t3.txt=\"Acid Pump\"");
      Nex_disp.NextionEndCommand();
      Nextion.print("t4.txt=\"Calibration Acid Pump\"");
      Nex_disp.NextionEndCommand();
      Nextion.print("t5.txt=\"Dispensing Acid...\"");
      Nex_disp.NextionEndCommand();
      calb = 0;
      //      Nextion.print("b1.pco=65535");
      //      Nex_disp.NextionEndCommand();
      printt = 1;//---------------------set variable to 1 for one time execution
    }
    if (calb == 0) //-----------1st step of calibration
    {
      //Serial3.println("calib acid calb");
      if (amt == 10) //-------point 1 calibration dispense 10 ml
      {
        Nextion.print("t7.txt=\"    Volume1 (ml)\""); //Volume1 (ml)
        Nex_disp.NextionEndCommand();
        Nextion.print("x0.val=100");              //value of box set to 10.0. The value will now increment and decrement from 10
        Nex_disp.NextionEndCommand();
        //Serial3.println("calib acid amt==10 ");
      }
      else if (amt == 90) //---2nd point calibration... displense 90 ml
      {
        Nextion.print("t7.txt=\"    Volume2 (ml)\"");  //Volume1 (ml)
        Nex_disp.NextionEndCommand();
        Nextion.print("x0.val=900");//-------------------value of box set to 90.0. The value will now increment and decrement from 90
        Nex_disp.NextionEndCommand();
        Nextion.print("vis b0,0"); //--------------------disable OK button
        Nex_disp.NextionEndCommand();
        Nextion.print("vis t5,1"); //--------------------enable Dispensing msg.
        Nex_disp.NextionEndCommand();
        Nextion.print("vis t6,0"); //--------------------disable enter measured value text
        Nex_disp.NextionEndCommand();
        Nextion.print("t5.txt=\"Dispensing Acid...\"");
        Nex_disp.NextionEndCommand();
      }
      nc_no_delay = 0;
      //      int val = acid_calb*amt;
      digitalWrite(latchPin, LOW);
      shiftOut(dataPin, clockPin, MSBFIRST, B00110011);//----------set pump direction set
      digitalWrite(latchPin, HIGH);
      digitalWrite(boric_enb, LOW);//-----------enbale the driving IC
      long val_cal = 1617; //----const value for cycle count for proper calibration (28/01/2022)//---01/02/2022
      while (nc_no_delay <= (val_cal * amt) && curr_page == 10) //-----dispense the volume by sending steps on to the Driving IC
      {
        /*
           Be in this loop until the nc_no_delay variable value is less than the (volume to be dispensed x the idel steps required to dispense 1 ml)
        */
        digitalWrite(boric_pump, HIGH);//------High pulse
        delayMicroseconds(20);
        digitalWrite(boric_pump, LOW);//------Low pulse
        delayMicroseconds(1000);
        nc_no_delay++;//---------increment the variable after every step to count the steps completed
        //        //Serial3.println(nc_no_delay);
        //       //Serial3.println("calib acid : while (nc_no_delay)");
      }
      digitalWrite(boric_pump, LOW);//-----pump OFF
      digitalWrite(boric_enb, HIGH);//-----disable driving IC (doing this will not let IC to use current when motor is OFF)
      nc_no_delay = 0;//----reset variable
      calb = 1;//----------set calb variable to 1 for next process

      
    }
    else if (calb == 1) //-------Step 2 for pump clibration
    {
      Nextion.print("vis t6,1");  //------unhide the t6 text box on page 10
      Nex_disp.NextionEndCommand();
      common_func_cal();//---------------for message print on display
      //      Nextion.print("vis b0,1");
      //      Nex_disp.NextionEndCommand();
     
      if (amt == 90) //-----if in 2nd point calibration loop
      {
        Nextion.print("t6.txt=\"Enter measured volume in ml upto 1\\rdecimal place\"");
        Nex_disp.NextionEndCommand();
        Nextion.print("vis b1,1");//---------unhide button 1 i.e. "SAVE" on page 10
        Nex_disp.NextionEndCommand();
        //       Nextion.print("b1.pco=65504");    //yellow color for SAVE button.
        //       Nex_disp.NextionEndCommand();

//        //Serial3.println("calib acid : inside amt==90");
      }
    }
    else if (calb == 2) //-----for message before starting 2nd point calibration
    {
      /*
         Message user to reload or put the conical flask in the unit for dispensing 2nd volume of reagent. This is displayed after user enter
         the mesaured volume of 1st dispense and click on SAVE button on page 10.
         Please check Nex_disp.cpp tab Button 1 page 10 for action taken after user clicks on SAVE button.
      */
      Nextion.print("t6.txt=\"Please load conical flask\\rPress OK when done.\"");//----message for user
      Nex_disp.NextionEndCommand();
      Nextion.print("vis b0,1");
      Nex_disp.NextionEndCommand();
      Nextion.print("vis t5,0");
      Nex_disp.NextionEndCommand();
    }
  }
  ////////////////////////////////////////////////////////////////////////////
  else if (pump_cal == 2)        //Alkali pump calibration
  {
    if (printt == 0) //-----------------One time execution loop
    {
      /*
         Display all the messages on the page 10 of the display
      */
      Nextion.print("t3.txt=\"Alkali Pump\"");
      Nex_disp.NextionEndCommand();
      Nextion.print("t4.txt=\"Calibration Alkali Pump\"");
      Nex_disp.NextionEndCommand();
      Nextion.print("t5.txt=\"Dispensing Alkali...\"");
      Nex_disp.NextionEndCommand();
      calb = 0;
      //      Nextion.print("b1.pco=65535");
      //      Nex_disp.NextionEndCommand();
      printt = 1;
    }
    if (calb == 0) //-----------1st step of calibration
    {
      nc_no_delay = 0;
      digitalWrite(latchPin, LOW);
      shiftOut(dataPin, clockPin, MSBFIRST, B00110011);//----------set pump direction set
      digitalWrite(latchPin, HIGH);
      digitalWrite(alkali_enb, LOW);//-----------enbale the driving IC
      while (nc_no_delay <= (200 * 50) && curr_page == 10) //----const cycle value for better calibration (28/01/2022)
      {
        /*
           Be in this loop until the nc_no_delay variable value is less than the (volume to be dispensed x the idel steps required to dispense 1 ml)
        */
        digitalWrite(alkali_pump, HIGH);//------High pulse
        delayMicroseconds(20);
        digitalWrite(alkali_pump, LOW);//------Low pulse
        delayMicroseconds(1000);
        nc_no_delay++;//---------increment the variable after every step to count the steps completed
      }
      digitalWrite(alkali_pump, LOW);
      digitalWrite(alkali_enb, HIGH);//-----disable driving IC (doing this will not let IC to use current when motor is OFF)
      nc_no_delay = 0;
      calb = 1;//----------set calb variable to 1 for next process
    }
    if (calb == 1) //-------Step 2 for pump clibration
    {
      common_func_cal();//---------------for message print on display
    }
  }
  //////////////////////////////////////////////////////////////
  else if (pump_cal == 3)        //Water pump calibration
  {
    if (printt == 0) //-----------------One time execution loop
    {
      Nextion.print("t3.txt=\"Water Pump\"");
      Nex_disp.NextionEndCommand();
      Nextion.print("t4.txt=\"Calibration Water Pump\"");
      Nex_disp.NextionEndCommand();
      Nextion.print("t5.txt=\"Dispensing Water...\"");
      Nex_disp.NextionEndCommand();
      calb = 0;
      //      Nextion.print("b1.pco=65535");
      //      Nex_disp.NextionEndCommand();
      printt = 1;
    }
    if (calb == 0) //-----------1st step of calibration
    {
      nc_no_delay = 0;
      //      digitalWrite(water_enb, LOW);
      while (nc_no_delay <= 200 && curr_page == 10)
      {
        /*
           Be in this loop until the nc_no_delay variable value is less than the (volume to be dispensed x the idel steps required to dispense 1 ml)
        */
        digitalWrite(water_sol, HIGH);//----Test tube inlet solenoid valve ON
        digitalWrite(water_pump, HIGH);//---DC peristaltic pump ON
        delay(50 * 75);//------------------const delay val for better calibration(wait for the liquid to dispense)
        nc_no_delay = 201;//---set variable to exit from the loop
      }
      digitalWrite(water_sol, LOW);//-----Solenoid OFF
      digitalWrite(water_pump, LOW);//----Pump OFF
      //      digitalWrite(water_enb, HIGH);
      nc_no_delay = 0;//------------------reset variable
      calb = 1;//----------set calb variable to 1 for next process
    }
    if (calb == 1) //-------Step 2 for pump clibration
    {
      common_func_cal();//---------------for message print on display
    }
  }
  //---------------------------------
  if (pump_cal == 5) //------------------------------Titrator pump calibration   //NEW_Calib
  {
    if (printt == 0) //-----------------One time execution loop
    {
      /*
         Display all the messages on the page 23 of the display
      */
//      Serial3.println("calib att");  //  //NEW
      Wire.beginTransmission(8); // transmit to device #8
      Wire.write('g');              // sends one byte
      Wire.endTransmission();    // stop transmitting
      calb = 0;
      printt = 1;//---------------------set variable to 1 for one time execution
    }

    if (calb == 0) //-----------1st step of calibration
    {
//       common_func_cal();//---------------for message print on display

       if(calbLow==1)
        {
            Wire.beginTransmission(8); // transmit to device #8
            //Wire.write("lowval");
            String lv = "lowval";
            Wire.write(lv.c_str());
            Wire.write(highByte(cal_val)); 
            Wire.write(lowByte(cal_val));
           // Wire.write(cal_val);            
            Wire.endTransmission();    // stop transmitting
            calbLow=0;
        }
         if(calbHigh==1)
        {
           int sendcal_val=0;
//           sendcal_val = cal_val-500;  //for making value of trasmission 3 digit :: will add 900 to recieving side
            
            Wire.beginTransmission(8); // transmit to device #8
            String hv = "highva";
            Wire.write(hv.c_str());
            Wire.write(highByte(cal_val)); 
            Wire.write(lowByte(cal_val));
//            Wire.write("highval");
//            Wire.write(sendcal_val);             
            Wire.endTransmission();    // stop transmitting
            calbHigh=0;
        }
    }
    }

//here paste


  if (save == 1) //------if save variable is 1 then enter
  {
    if (calb == 1) //----if on step 2 of calibration then enter
    {
      set_calb_val();//---Calculate and save the calibrated value in eeprom
    }
    save = 0;  //--------reset variable
  }
}

//--------------------------------For message display on Calibration screen--------------------//
void Sclass :: common_func_cal()
{
  /*
     Loop to provide message to user of completion of dispensing and ask user for input to measure and enter the measured volume.
  */
  Nextion.print("t5.txt=\"Dispensing Done.\"");//---------display message on the screen page 10
  Nex_disp.NextionEndCommand();
  Nextion.print("vis t6,1");//-------------------Unhide test on display which shows "Enter measured volume in ml upto 1 decimal point" on page 10
  Nex_disp.NextionEndCommand();
}

//-----------------------------------Read the Value entered by the user for calibration------------------------//
void Sclass :: check_calb_val()
{
  /*
     Read the value send by display to controller when user clicks on 'SAVE' button.
  */
  cal_val = 0;
  if (Nextion.available() > 2) //---if greater than 2 bytes then read
  {
    byte val1 = Nextion.read();  //----read byte 1 of value
    byte val2 = Nextion.read();  //----read byte 2 of value
    cal_val = val2;
    cal_val = cal_val << 8 | val1; //-----left shift the value and bitwise OR the another byte to convert to the actual value
//    Serial3.print("cal_val:");
//    Serial3.println(cal_val);
  }
}

void Sclass :: set_calb_val()
{
  ///////////////////////////////////////////////////////////////////////////////
  if (pump_cal == 3) //------------------------Water Pump
  {
    //---as the cal_val received is integer value so divide it by 10 to convert it to decimal e.g. 501/10 = 50.1 ml
    float vall = (3750.0 / (cal_val / 10.0)); //-----Create local variable and store the float value of calculation in this variable
    //Calculation -> 3750 is the constant value which comes after multiplying the idel delay value for dispensing 1 ml to 50, because we are dispensing 50ml
    //--75x50 = 3750. 75 value is calculate by performing practical dispensing of liquid after trying different delay values.
    //calibrated value = (3750/(500/10.0)) = 75. this senario is for ideal case when user inputs the measured value as 50ml.
    water_calb = vall;
    curr_page = 9;//--------------update page variable and go to page 9
    calb = 0;//------------------reset the variabkes after use
    pump_cal = 0;
    exe = 0;
    EEPROM.write(4, water_calb); //-----------update calibration value on EEPROM address 4.
    //    Nextion.print("page 9");
    //    Nex_disp.NextionEndCommand();
  }
  ///////////////////////////////////////////////////////////////////////////////
  if (pump_cal == 2) //-----------------------Alkali pump
  {
    /*as the cal_val received is integer value so divide it by 10 to convert it to decimal e.g. 501/10 = 50.1 ml
       10000 is the constant value which comes after multiplying the idel step value required for dispensing 1 ml to 50 i.e (ideal step value x 50),
       because we are dispensing 50ml. So idel step value is 200, hence 200x50 = 10000.
       calibrated value = (10000/(500/10.0)) = 200. this is the ideal senario case when user inputs the measured value as 50ml.
    */
    float vall = (10000.0 / (cal_val / 10.0)); //-----Create local variable and store the float value of calculation in this variable
    alkali_calb = vall;
    alkali_calb = alkali_calb /2;  //alkali_calb = alkali_calb *2;
    //    alkali_calb = cal_val;
    curr_page = 9;//--------------update page variable and go to page 9
    calb = 0;//------------------reset the variabkes after use
    pump_cal = 0;
    exe = 0;
//    Serial3.print("alkali value/2 ");
//    Serial3.println(alkali_calb);
    EEPROM.write(3, alkali_calb); //-----------update calibration value on EEPROM address 3.
    alkali_calb = alkali_calb *2;
//    Serial3.print("alkali value*2 ");    
//    Serial3.println(alkali_calb);
    //    Nextion.print("page 9");
    //    Nex_disp.NextionEndCommand();
  }
  //////////////////////////////////////////////////////////////////////////////
  if (pump_cal == 1) //-----------------------Acid Pump
  {
    /*Acid pump is microstep to 1/8 for getting more accuracy in dispensing liquid.
       as the cal_val received is integer value so divide it by 10 to convert it to decimal e.g. 501/10 = 50.1 ml
       14391 is the constant value which comes after multiplying the idel step value required for dispensing 1 ml to 8.9 i.e (ideal step value x 8.9),
       because we are dispensing 50ml. So idel step value is 1617, hence 1617x8.9 = 14391.
       calibrated value = (14391/(900/100.0) - (100/1000.0)) = 1617. this is the ideal senario case when user inputs the measured volume1 = 10ml and volume2 = 90ml.
    */

    if (amt == 10)
    {
      RawLow = cal_val;//------read and transfer 1st point value entered by user
      calb = 2;//-------------for message display for user input to start 2nd point calibration
      amt = 90;//-----set amt as 90 for 2nd point volume dispense

    }

    else if (amt == 90)
    {
      RawHigh = cal_val;//------read and transfer 2st point value entered by user
      amt = 10;
      if (RawHigh > 0 && RawLow > 0) //----if both the value is not zero then enter
      {
        acid_calb = round(14391 / ((RawHigh / 100.0) - (RawLow / 1000.0))); //---07/12/2021 -- change for microstepping value of pump for accuracy(8120 for 912)
        EEPROM.put(1, acid_calb);                                 //---29/12/2021-- changed for 1/8 microstepping value for accuracy(15326 for 1726)
       
      }                                                            //----01/02/2022 -- 1617
      curr_page = 9;//--------------update page variable and go to page 9
      calb = 0;//------------------reset the variabkes after use
      pump_cal = 0;
      exe = 0;
      
    }
  }
}

////////////////////////////////////////////SENSOR OVERRIDE//////////////////////////
void Sclass :: Override_sensor()
{
  if (exe == 0) //-----execute only once
  {
    /*
       the exe variable becomes zero when the button pressed or click is detected and it goes in the button press action loop in Nex_disp.cpp tab
       Sensor override setting is used for enable and disable the sensor. In case a sensor becomes faulty and it will take some time to replace the sensor on
       customer site then one can disable the sensor and use the machine accordingly.
       Afer sensor is overrided then user have to take care of the parameter which were sensed by the sensor.
       Clicking on the tab/button of the particular sensor name will enable and disable the senor depending on the previous state of the sensor.
       Eg. If Flow sensor is disabled then clicking on it will enable the sensor.
       User have to Click on 'SAVE' button on the screen to save the changes made to sensor status.
       Sensor status of 4 sensors i.e. Water, Alakli, Acid Level sensor and Flow sensor is stored in one variable to save the eeprom address location for saving 4
       status of sensor. Now by storing status in one variable will require 1 address location of eeprom.
       The status is store bit by bit for eg if all the sensor are enabled then 1111 => 15 is store in variable.
           Bit3(8)         Bit2(4)               Bit1(2)            Bit0(1)
       Flow sensor | Water level sensor | Alkali level sensor | Acid level Sensor
    */
    String Sensor_name[5] = {"    Water Level Sensor", "    Alkali Level Sensor", "    Acid Level Sensor", "    Flow Sensor"}; //-----variablr to display sensor name
    //    String butt_name[6] = {"b3.txt","b4.txt","b5.txt","b6.txt","b7.txt"};
    int sensor_val[5] = {4, 2, 1, 8}; //-----
    int valin = 0;
    for (int i = 0; i <= 3; i++) //--------------Display data on 4 buttons/tab on display
    {
      if ((Override_flag & sensor_val[i]) == sensor_val[i]) //-----Check for sensor status. If enable then enter
      {
        /*This loop is to display the previous stored status of all the sensor
           For ideal condition if Override_flag = 15 i.e. 1111 -> all sensor is enabled (1-enable, 0-disable)
           If i = 0, Then sensor_val[0] = 4 (binary representation 0100) then when Override_flag id bitwise AND with sensor_val -> 1111 & 0100 = 0100 i.e. 4
           Hence (Override_flag & sensor_val[i]) = 4 and sensor_val[0] = 4 is equal, we can conclude that the water level sensor is enabled.
           b3-Water Level Sensor, b4-Alkali Level Sensor, b5-Acid Level Sensor, b6-Flow Sensor, b7-Drain Pump (on display)
        */
        Nextion.print("b"); //----b for button
        Nextion.print(i + 3); //----this is button id(button id starts from b3 hence adding 3 to i)
        Nextion.print(".txt=\""); //----this mean we want to write text on button
        Nextion.print(Sensor_name[i] + " Enable\""); //-------Text message that has to be written on button
        Nex_disp.NextionEndCommand();
        Nextion.print("b");//----b for button
        Nextion.print(i + 3); //----this is button id
        Nextion.print(".pco=65535");   //----change text colour to white colour
        Nex_disp.NextionEndCommand();
      }
      else //--------------------------------If sensor is disabled then enter
      {
        Nextion.print("b");//----b for button
        Nextion.print(i + 3); //----this is button id
        Nextion.print(".txt=\"");//----this mean we want to write text on button
        Nextion.print(Sensor_name[i] + " Disable\"");//-------Text message that has to be written on button
        Nex_disp.NextionEndCommand();
        Nextion.print("b");//----b for button
        Nextion.print(i + 3); //----this is button id
        Nextion.print(".pco=63488");    //----change text colour to red colour
        Nex_disp.NextionEndCommand();
      }
    }
    if (drain_en == 1) //-----------------For test tube drain pump. If enable then enter
    {
      Nextion.print("b7.txt=\"    Drain Pump Enable\"");//--------print message on b7 button
      Nex_disp.NextionEndCommand();
    }
    else
    {
      Nextion.print("b7.pco=63488");    //red color
      Nex_disp.NextionEndCommand();
      Nextion.print("b7.txt=\"    Drain Pump Disable\"");//--------print message on b7 button
      Nex_disp.NextionEndCommand();
    }
    exe = 1;//---------------------set variable to 1 for one time execution
  }
}

//-------------------------Read Override sensor status value from display----------------------//
void Sclass :: check_override_val()
{
  /*
     When 'SAVE' button is clicked by the user then this loop will be executed to
     read and save the override status value received from display
  */

  int over_val = 0;//----------local variable to read data
  if (Nextion.available() > 2) //-----if more than 2 bytes of data is available then eneter
  {
    over_val = Nextion.read();//----read data
  }
  Override_flag = over_val;//-----------transfer data to permenant variable
  EEPROM.write(0, Override_flag); //-----save to eeprom
  EEPROM.write(5, drain_en); //---------save data of drain pump status to eeprom
  curr_page = 7;//----------------return to setting menu page i.e. page 7
  exe = 1;//---------------------set variable as 1
}

//-------------------Set date and time updated by user-----------------------//
void Sclass :: set_date_time()
{
  //  Nex_disp.rtc_check();
  if (save == 1)
  {
    /*
       The save variable is set to 1 when the 'SAVE' button is clicked on the display after user sets the date and time value.
       This is done in Button click function in Nex_disp.cpp tab
       Data is read in the function save_date_time() in Nex_disp.cpp tab when save button is clicked
    */
    //    save_date_time();
    Nex_disp.set_date_time_rtc( yearr, monthh, dayy, hourr, minutee); //----------pass values read from the display to function for updating date and time
    //    delay(10);
    Nextion.print("page 7");//------Switch to page 7
    Nex_disp.NextionEndCommand();
    curr_page = 7;//--------------update the page variable to 7
    save = 0;//------------------reset the variable
  }
}

//void Sclass :: save_date_time()
//{
//  int valss[4]={0};
//  if(Nextion.available() > 4)
//  {
//    for(int i=0;i<=3;i++)
//    {
//      valss[i] = Nextion.read();
//    }
//    byte val1 = Nextion.read();
//    byte val2 = Nextion.read();
//    yearr= val2;
//    yearr = yearr << 8 | val1;
//    dayy = valss[0];
//    monthh = valss[1];
////    yearr = valss[2];
//    hourr = valss[2];
//    minutee = valss[3];
//    save = 1;
//  }
//  else
//  {
//    save = 0;
//  }
//}

//---------------------------Display and selection of the samples to be selected for nitrogen and protein calculation--------------------------------//
void Sclass :: data_selection()
{
  /*
     DATA is used for calculation of Nitrogen and protein for different types of sample.
     After the selection screen is loaded user have to click on the drop down button to view the samples option i.e (Page 16, Button8).
     Here the variable show is setted to 2.
     User can select between Nitrogen and Protein calculation on 1st screen after entering DATA tab.
     selected_cal variable is setted depending on which sample is selected. When the user clicks on the sample tab option
     then the selected_cal is changed accordingly in the button click loop in Nex_disp.cpp tab.(Inside button_check -> Page 16 and button 0-6)
  */
  if (calu == 1) //------------------------------------------------------Nitrogen
  {
    Nextion.print("t2.txt=\"");//------------------------------------write text on t2
    Nextion.print(nitrogen[selected_cal] + " \"");//----------------display sample selected / clicked by user in selected sample box on display
    Nex_disp.NextionEndCommand();
    if (exe == 0 && show == 1)
    {
      for (int i = 0; i <= 3; i++) //-----nitrogen calculation has 4 sample option hence unhide 4 button box
      {
        Nextion.print("vis b" + String(i) + ",1");//-----vis-> hide/unhide command in nextion, b->button, pass button id, 1->unhide 0->hide
        Nex_disp.NextionEndCommand();
      }
      for (int i = 0; i <= 3; i++) //-------------display text on button
      {
        Nextion.print("b");
        Nextion.print(i);
        Nextion.print(".txt=\"");
        Nextion.print("    " + nitrogen[i + 1] + " \""); //-----here i+1 because 0th in array is 'SELECT' which is already displayed on t2.txt box.
        Nex_disp.NextionEndCommand();

      }
      exe = 1;//------------set variable as 1 for not executing the loop again and again
      show = 0;//-----------reset variable
    }
    if (show == 2) //----------------------Setting up the screen for calculation after selecting the sample and click on 'NEXT' button
    {
      /*
         User have to provide input for calculating the Percent nitrogen.
         Sample weight, Normality, Burret reading are the values provided by the user.
         Depending on the sample type selected by the user display screen parameters also changes.
         For sample type Water/Brewery the sample weight entered by user is in ml. Other all sample weight is enterded in gm(gram)
      */
//      if(Att_set == 1){
//         Nextion.print("page 27");//------------Go to page 17 for user input value screen and calculation
//      Nex_disp.NextionEndCommand();
//      Serial3.println("page 27");
//        }
//        else{
      Nextion.print("page 17");//------------Go to page 17 for user input value screen and calculation
      Nex_disp.NextionEndCommand();
//    }
      if (selected_cal == 2) //--------------------if Water/Brewery Sample selected
      {
        Nextion.print("x1.vvs1=1");//----------vvs1 -> point left i.e digits on left side of decimal point(set 1 decimal after point)
        Nex_disp.NextionEndCommand();
        Nextion.print("x1.vvs0=3");//----------vvs0 -> point right i.e digits on right side of decimal point(set 3 decimal after point)
        Nex_disp.NextionEndCommand();
      }
      else//----------------------------------for all other sample selected
      {
        Nextion.print("x1.vvs1=4");//----------vvs1 -> point left i.e digits on left side of decimal point(set 4 decimal after point)
        Nex_disp.NextionEndCommand();
        Nextion.print("x1.vvs0=0");//----------vvs0 -> point right i.e digits on right side of decimal point(set 1 decimal after point)
        Nex_disp.NextionEndCommand();
      }
      curr_page = 17;      //---------------update page variable
      show = 0;//------------------reset variable
    }
  }
  else if (calu == 2) //---------------------------------------------------Protein
  {
    Nextion.print("t2.txt=\"");//------------------------------------write text on t2
    Nextion.print(protein[selected_cal] + " \"");//----------------display sample selected / clicked by user in selected sample box on display
    Nex_disp.NextionEndCommand();
    if (exe == 0 && show == 1)
    {
      for (int i = 0; i <= 6; i++) //-----protein calculation has 7 sample option hence unhide 7 button box
      {
        Nextion.print("vis b" + String(i) + ",1");//-----vis-> hide/unhide command in nextion, b->button, pass button id, 1->unhide 0->hide
        Nex_disp.NextionEndCommand();
      }
      for (int i = 0; i <= 6; i++) //-------------display text on button
      {
        Nextion.print("b");
        Nextion.print(i);
        Nextion.print(".txt=\"");
        Nextion.print("    " + protein[i + 1] + " \""); //-----here i+1 because 0th in array is 'SELECT' which is already displayed on t2.txt box.
        Nex_disp.NextionEndCommand();
      }
      exe = 1;
      show = 0;
    }
    if (show == 2) //----------------------Setting up the screen for calculation after selecting the sample and click on 'NEXT' button
    {
      Nextion.print("page 18");
      Nex_disp.NextionEndCommand();
      //      int data_send = factors[selected_cal-1]*100;
      int data_send = factors[selected_cal - 1]; //-----------transfer the protein factor value of selected sample
      Nextion.print("x0.val=");//----------------------Send and display the value on display
      Nextion.print(data_send);
      Nex_disp.NextionEndCommand();
      //        Nextion.print("x3.vvs1=2");
      //        Nex_disp.NextionEndCommand();
      //        Nextion.print("x3.vvs0=2");
      //        Nex_disp.NextionEndCommand();
      curr_page = 18;//-----------------------------update the page variable
      show = 0;
    }
  }
}

////////////////////////////////////////---NITROGEN CALCULATION---////////////////////////
void Sclass :: nitrogen_calculation()
{
  /*This loop is executed when on page no. 17 of nitrogen calculation
     The display will go to page 17 after user selects the nitrogen calculation option -> Selects the sample type -> Clicks on 'NEXT' button
  */
  Nextion.print("t2.txt=\"");
  Nextion.print(nitrogen[selected_cal] + " \"");//-------display the selected sample type on screen
  Nex_disp.NextionEndCommand();
  if (selected_cal == 2) //------------------If Water/Brewery sample type is selected then eneter
  {
    Nextion.print("t7.txt=\"(ml)\"");//-------------Sample weight entered is in ml so change unit of display from gm to ml
    Nex_disp.NextionEndCommand();
  }
  if (calculate == 1)
  {
    /*After user enters all the parameters and click on 'Calculate' button then enter in this loop.
       calculate variable is set to 1 in button_sense loop in Nex_disp.cpp
       Execute this only once after 'Calculate' button is pressed
    */
    //    Nextion.print("vis p2,1");
    //    Nex_disp.NextionEndCommand();
    //    Nextion.print("vis t3,1");
    //    Nex_disp.NextionEndCommand();
    //    Nextion.print("vis t10,1");
    //    Nex_disp.NextionEndCommand();
    Nextion.print("t3.txt=\"Total Nitrogen\"");//----------display text on display
    Nex_disp.NextionEndCommand();
    switch (selected_cal) //-----------------------------------------Switch case for calculation depending on sample type selected
    {
      case 1:                     //Nitrogen Analysis (%N)
        //        Serial3.println(sample_weight,4);
        //        Serial3.println(burtte_teading,4);
        //        Serial3.println(normality,4);
        Nitrogen = (14.01 * burtte_teading * normality * 100) / (1000 * sample_weight) ; //formula for %N //Change value from 1007 to 1000 (14/05/2022)
        Nextion.print("t10.txt=\"");
        Nextion.print(String(Nitrogen) + " %\"");//-----unit in %
        Nex_disp.NextionEndCommand();
        break;

      case 2:                     //Water/Brewery Nitrogen  (PPM)
        Nitrogen = (14.01 * burtte_teading * normality * 1000) / (sample_weight) ; //formula for PPM
        Nextion.print("t10.txt=\"");
        Nextion.print(String(Nitrogen) + " PPM\"");//--------unit 'PPM'
        Nex_disp.NextionEndCommand();
        break;

        //      case 3:                    //Soil Nitrogen  (Kg/hecter)
        //         Nitrogen = (1000*2.24*burtte_teading*normality*14.01)/(sample_weight);
        //        Serial3.println("in 3");
        //        Nextion.print("t10.txt=\"");
        //        Nextion.print(String(Nitrogen) + " Kg/hec\"");
        //        Nex_disp.NextionEndCommand();
        //      break;
        //
        //      case 4:                    //Pharma Nitrogen  (%N & PPM)
        //         Nitrogen =(14.01*burtte_teading*normality*100)/(1007*sample_weight) ;
        //         Nitrogen_ppm = Nitrogen * 10000.0;
        //        Nextion.print("t10.txt=\"");
        //        Nextion.print(String(Nitrogen) + "% " + String(Nitrogen_ppm) + "PPM\"");
        //        Nex_disp.NextionEndCommand();
        //      break;
    }
    if (selected_cal == 3) //---------------------------------------------Soil Nitrogen  (Kg/hecter)
    {
      Nitrogen = (1000 * 2.24 * burtte_teading * normality * 14.01) / (sample_weight); //formula for Kg/hec
      //        Serial3.println(Nitrogen);
      Nextion.print("t10.txt=\"");
      Nextion.print(String(Nitrogen) + " Kg/hec\"");//-----------unit Kg/hec
      Nex_disp.NextionEndCommand();
    }
    else if (selected_cal == 4) //------------------------------------------Pharma Nitrogen  (%N & PPM)
    {
      Nitrogen = (14.01 * burtte_teading * normality * 100) / (1000 * sample_weight) ; // formula for % N //Change value from 1007 to 1000 (14/05/2022)
      float Nitrogen_ppm = Nitrogen * 10000.0; //-------------------------------Converting %N to PPM
      Nextion.print("t10.font=3");//--------------------------------------------Change text font size
      Nex_disp.NextionEndCommand();
      Nextion.print("t10.txt=\"");
      Nextion.print(String(Nitrogen) + " % or " + String(Nitrogen_ppm) + " PPM\"");//---calculate both %N and PPM
      Nex_disp.NextionEndCommand();
    }
    Nextion.print("b2.pco=0");//-----------------change b2 color to black.(enable the 'Send tp PC' option)
    Nex_disp.NextionEndCommand();
    calculate = 0;   //-----------------reset variable
  }
  if (send_data == 1)
  {
    /*This loop is to send data to PC.
       send_data variable is set to 1 when the button is enabled and user clicks on that button.
    */
    if (exe == 0 && one == 0) //----execute once
    {
      Serial3.pins(12, 13); //-----initialize serial communication
      Serial3.begin(115200);//----set baud rate
      Serial3.println("CLEARDATA");//-------clear bufffer data
      Serial3.println("LABEL,Date,Time,Sample Weight,Burret Reading,Normality,%Nitrogen");//------Send label/heading of the data to be send
      exe = 1;
      one = 1;
    }
    //    Serial3.print("DATA,DATE,TIME," + sample_weight + "," + burtte_teading + "," + normality + "," + Nitrogen);
    //------Send data to PC
    Serial3.print("DATA,DATE,TIME,");
    Serial3.print(sample_weight, 4); //-----Send data and no. of bytes
    Serial3.print(",");
    Serial3.print(burtte_teading, 4); //---Send burret reading
    Serial3.print(",");
    Serial3.print(normality, 4); //--------Send normality
    Serial3.print(",");
    Serial3.println(Nitrogen, 4); //-------Send %nitrogen
    send_data = 0;//---------------------reset variable
  }
}

//----------------------------Read values from display----------------------//
void Sclass :: nitrogen_read()
{
  /*Taken 4 local array of data type bytes to store the data received from the display. The data received is of 4 byes each
     Bytes read is transfered to the permanenet variable by putting one byte abd then shifting it left and bitwise OR the next byte
  */
  byte val1[3] = {0, 0, 0}; //-----local array of 3
  byte val2[3] = {0, 0, 0};
  byte val3[3] = {0, 0, 0};
  byte val4[3] = {0, 0, 0};
  uint16_t weight = 0;
  uint16_t burtte = 0;
  uint16_t norma = 0;
  if (exe == 0)
  {
    for (int i = 0; i <= 2; i++) //--------------read data
    {
      val1[i] = Nextion.read();//------read data
      val2[i] = Nextion.read();
      val3[i] = Nextion.read();
      val4[i] = Nextion.read();
    }
    weight = val2[0];
    weight = weight << 8 | val1[0];
    burtte = val2[2];
    burtte = burtte << 8 | val1[2];
    norma = val2[1];
    norma = norma << 8 | val1[1];
    //------data received from the display is in interger form so have to convert to decimal/float value
    if (selected_cal == 2) //------------If Water/Brewery sample type is selected then enter
    {
      sample_weight = weight / 10.0; //------divide by 10 because there will be single digit after the decimal point
    }
    else//------sample type selected other than water then enter
    {
      sample_weight = weight / 10000.0; //----divide by 10000
    }
    burtte_teading = burtte / 100.0;
    normality = norma / 10000.0;
    exe = 1;//----------------set variable to 1
  }
}

///////////////////////////////////////////-----PROTEIN CALCULATION----////////////////////////////////
void Sclass :: protein_calculation()
{
  /*This loop is executed when on page no. 18 of protein calculation
     The display will go to page 18 after user selects the protein calculation option -> Selects the sample type -> Clicks on 'NEXT' button
  */
  Nextion.print("t2.txt=\"");
  Nextion.print(protein[selected_cal] + " \"");//-------display the selected sample type on screen
  Nex_disp.NextionEndCommand();
  if (calculate == 1)
  {
    /*After user enters all the parameters and click on 'Calculate' button then enter in this loop.
       calculate variable is set to 1 in button_sense loop in Nex_disp.cpp
       Execute this only once after 'Calculate' button is pressed
    */

    Nitrogen = (14.01 * burtte_teading * normality * 100) / (1000 * sample_weight); //Change value from 1007 to 1000 (14/05/2022)
    Protein = Nitrogen * protein_factor;
    Nextion.print("t11.txt=\"");
    Nextion.print(String(Nitrogen) + " %\"");//----Display %Nitrogen output value on display
    Nex_disp.NextionEndCommand();
    Nextion.print("t12.txt=\"");
    Nextion.print(String(Protein) + " %\"");//----Display %Protein output value on display
    Nex_disp.NextionEndCommand();
    Nextion.print("b2.pco=0");//-----------------change b2 color to black.(enable the 'Send tp PC' option)
    Nex_disp.NextionEndCommand();
    calculate = 0;
  }
  if (send_data == 1)
  {
    /*This loop is to send data to PC.
       send_data variable is set to 1 when the button is enabled and user clicks on that button.
    */
    if (exe == 0 && one == 0) //------execute only once
    {
      Serial3.pins(12, 13); //-----initialize serial communication
      Serial3.begin(115200);//----set baud rate
      Serial3.println("CLEARDATA");
      Serial3.println("LABEL,Date,Time,Sample Weight,Burret Reading,Normality,%Nitrogen,%Protein");//-------Send lable / headings to excel or PC
      exe = 1;
      one = 1;
    }
    //    Serial3.print("DATA,DATE,TIME," + sample_weight + "," + burtte_teading + "," + normality + "," + Nitrogen);
    //------Send data to PC
    Serial3.print("DATA,DATE,TIME,");
    Serial3.print(sample_weight, 4);
    Serial3.print(",");
    Serial3.print(burtte_teading, 4);
    Serial3.print(",");
    Serial3.print(normality, 4);
    Serial3.print(",");
    Serial3.print(Nitrogen, 4);
    Serial3.print(",");
    Serial3.println(Protein, 4);
    send_data = 0;
  }
}

//----------------------------Read values from display----------------------//
void Sclass :: protein_read()
{
  /*Taken 4 local array of data type bytes to store the data received from the display. The data received is of 4 byes each
     Bytes read is transfered to the permanenet variable by putting one byte abd then shifting it left and bitwise OR the next byte
  */
  byte val1[4] = {0, 0, 0, 0};
  byte val2[4] = {0, 0, 0, 0};
  byte val3[4] = {0, 0, 0, 0};
  byte val4[4] = {0, 0, 0, 0};
  uint16_t weight = 0;
  uint16_t burtte = 0;
  uint16_t norma = 0;
  uint16_t factor = 0;
  if (exe == 0)
  {
    for (int i = 0; i <= 3; i++)
    {
      val1[i] = Nextion.read();
      val2[i] = Nextion.read();
      val3[i] = Nextion.read();
      val4[i] = Nextion.read();
    }
    factor = val2[0];
    factor = factor << 8 | val1[0];
    weight = val2[1];
    weight = weight << 8 | val1[1];
    burtte = val2[3];
    burtte = burtte << 8 | val1[3];
    norma = val2[2];
    norma = norma << 8 | val1[2];
    //------data received from the display is in interger form so have to convert to decimal/float value
    sample_weight = weight / 10000.0;
    burtte_teading = burtte / 100.0;
    normality = norma / 10000.0;
    protein_factor = factor / 100.0;
    exe = 1;
  }
}

void Sclass :: factory_reset()
{
  /*The user can go into factory reset by clicking on the setting option. One has to login to enter the settings.
     The login password is -> 230818. Enter the password and click on the login button to enter in the factory reset setting.
     There are 3 options in factory reset setting :-
     1) Factory Reset :- this is used to reset all the values of the system to default.
     2) Temperature Probe Error Set :- This is used to set the error if any for temperature probe.
     3) Cycle Count :- This is used to view the data of no. of cycle machine has performed till date and the total time machine has been operated.

  */
  if (fact == 1) //--------------------factory reset
  {
    /*Clicking on the Factory reset tab will give a warning box and ask for confirmation.
       'Do you want to reset' if clicked on YES will reset the values to default.
    */
    eeprom_reset();//----------------reset all the value to default
  }
  else  if (fact == 2) //--------------Probe error set
  {
    /*
       Click on the temperature probe error set button to set the error in the probe.
       This is used to compensated or remove the error of probe if any.
       fact = 2 is for error set window display and let user provide its input.
       fact = 3 is when user clicks 'SAVE' button then fact value is set to 3 to save the value inputed by user
    */
    if (exe == 0)
    {
      //if prob_err value is greater than 200 i.e its an garbage value and it is 256, hence subtratct the value with 256,
      //else display the value as it is on the screen
      prob_err > 200 ? Nextion.print("n1.val=" + String(prob_err - 256)) : Nextion.print("n1.val=" + String(prob_err));
      Nex_disp.NextionEndCommand();
      exe = 1;
    }
    Proc.Temp_read();//-----------read current temperature and display it for reference
    Nextion.print("t3.txt=\"" + String(temp) + " " + char(176) + "C\"");
    Nex_disp.NextionEndCommand();

  }
  else if (fact == 3)    //save probe error value on EEPROM
  {
    //    Serial3.println(prob_err);
    prob_err > 200 ? EEPROM.write(166, prob_err - 135) : EEPROM.write(166, prob_err); //temperture probe error (EEPROM memory - 166)
    fact = 0;//---------reset the variable to zero
  }
  else if (fact == 4) //----------------Total Cycle count display
  {
    /*
       Clicking on the cycle count button will display the total Cycle count performed on the machine.
       This also displays the total time of steam dosing process run on the machine.
       This is used to track the component failure rate by calculating the no. of cycle performed after the component was replaced or put on the machine.
    */
    if (exe == 0)
    {
      long cycle = eeprom_cycle_read(167, 168, 169, 170); //eeprom location - 167,168,169,170 for cycle read
      long timE = eeprom_cycle_read(171, 172, 173, 174); //eeprom location - 171,172,173,174 for time read
      int hor = timE / 60; //-----we get time in minutes
      int Min = timE % 60; //-----keep the remaining time after calculating time in minutes
      Nextion.print("t7.txt=\"" + String(cycle) + "\""); //----------display cycle count on display
      Nex_disp.NextionEndCommand();
      Nextion.print("t8.txt=\"" + String(hor) + "Hr " + String(Min) + "min" + "\"");//--------display hours and minutes
      Nex_disp.NextionEndCommand();
      exe = 1;
    }
  }
}

//------------------------------------Factory reset i.e. reset all the values-----------------------------//
void Sclass :: eeprom_reset()
{
  int addr = 0;
  EEPROM.write(0, 15); //------Sensor Override
  delay(5);
  EEPROM.put(1, 1726); //------acid calb value
  delay(5);
  EEPROM.write(3, 202); //-----alkali calb value
  delay(5);
  EEPROM.write(4, 75);//-----water calb value
  delay(5);
  EEPROM.write(5, 0);//------
  delay(5);
  for (addr = 11; addr <= 70; addr++) //------Set all user defined values to zero
  {
    delay(5);
    EEPROM.write(addr, 0);
  }
  for (addr = 167; addr <= 174; addr++)
  {
    EEPROM.write(addr, 0);
    delay(5);
  }
  //  for(addr = 11; addr <= 20; addr++)         //water
  //  {
  //    delay(5);
  //    EEPROM.write(addr, 0);
  //
  //  }
  //
  //    for(addr = 21; addr <= 30; addr++)        //alkali
  //  {
  //    delay(5);
  //    EEPROM.write(addr, 0);
  //
  //  }
  //
  //    for(addr = 31; addr <= 40; addr++)       //acid
  //  {
  //    delay(5);
  //    EEPROM.write(addr, 0);
  //
  //  }
  //
  //  for(addr = 41; addr <= 50; addr++)          //dosing time
  //  {
  //    delay(5);
  //    EEPROM.write(addr, 0);
  //
  //  }
  //
  //  for(addr = 51; addr <= 60; addr++)          //steam power
  //  {
  //    delay(5);
  //    EEPROM.write(addr, 0);
  //
  //  }
  //  for(addr = 61; addr <= 70; addr++)          //wait time
  //  {
  //    delay(5);
  //    EEPROM.write(addr, 0);
  //
  //  }

  delay(5);
  for (int i = 151; i <= 156; i++) //--------favorate value clear
  {
    EEPROM.write(i, 0); //-----preset main menu
    EEPROM.write(i + 6, 0); //-----preset sub menu
  }
  EEPROM.write(164, 0);    // favourate count
  Nextion.print("vis b4,0");//------------------hide button4 i.e 'YES'
  Nex_disp.NextionEndCommand();
  Nextion.print("vis b5,0");//------------------hide button5 i.e 'NO'
  Nex_disp.NextionEndCommand();
  Nextion.print("t1.txt=\"Factory Reset Done\"");//----display message after completion of reset
  Nex_disp.NextionEndCommand();
  //--buzzer beeep indication
  digitalWrite(buzzer, HIGH);
  delay(100);
  digitalWrite(buzzer, LOW);
  delay(1000);
  Nextion.print("vis t1,0");//--------hide text t1
  Nex_disp.NextionEndCommand();
  Nextion.print("vis p1,0");//--------hide picture pi i.e 'Warning box image'
  Nex_disp.NextionEndCommand();
  drain_en = EEPROM.read(5);//-----------read updated value of drain pump status
  Override_flag = EEPROM.read(0);//-----read updated value
  //   acid_calb = EEPROM.read(1);
  int val = 0;
  EEPROM.get(1, val);//--to only get value from 2 address location
  acid_calb = val;
  alkali_calb = EEPROM.read(3);//-------read updated value
  water_calb = EEPROM.read(4);//--------read updated value
  fact = 0;
}

//-----------------Read Cycle count from eeprom-----------------------------//
long Sclass :: eeprom_cycle_read(int a, int b, int c, int d)
{
  /*
     read values from 4 address location of eeprom and shift and bitwise OR
     the value received to get the actual value of count and return the value.
  */
  //  byte arr[4] = {0};
  return (EEPROM.read(a) << 24) +
         (EEPROM.read(b) << 16) +
         (EEPROM.read(c) << 8) +
         (EEPROM.read(d));
}


Sclass Setting = Sclass();
