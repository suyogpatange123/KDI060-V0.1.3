#include "Arduino.h"
#include "Ext_Var.h"

RTC_DS1307 rtc;

int curr_page = 0;
int previous_day = 0;
int printt = 0;
int Previous_page = 0;
int change_page = 0;
uint8_t calu = 0;
int calculate = 0;
uint8_t srat = 0;
uint8_t check_box = 0;
uint8_t checkbox_count = 0;
uint8_t fav = 0;
uint8_t hnd_shk = 0;
bool newflag = 0; //new
bool cln = 0, calbLow = 0, calbHigh = 0, Lowflag = 0, Highflag = 0, Att_set = 0, att_on, pro = 0;;

Nclass::Nclass()
{}

void Nclass :: SETUP()
{

}

void Nclass :: NextionEndCommand()//--------End data after every data send to nextion
{
  //     Nextion.print(0xff);
  //     Nextion.print(0xff);
  //     Nextion.print(0xff);
  Nextion.print("\xFF\xFF\xFF");
  delay(20);

}

/*

*/



void Nclass :: Nextion_serial_listen()
{
  if (Nextion.available() > 2) {              // Read if more then 2 bytes come (we always send more than 2 <#> <len> <cmd> <id>
    char start_char = Nextion.read();       // Create a local variable (start_char) read and store the first byte on it
    if (start_char == '#') {                // And when we find the character #
      uint8_t len = Nextion.read();         // Create local variable (len) / read and store the value of the second byte
      // <len> is the lenght (number of bytes following)
      unsigned long tmr_1 = millis();
      boolean cmd_found = true;

      while (Nextion.available() < len) { // Waiting for all the bytes that we declare with <len> to arrive
        if ((millis() - tmr_1) > 100) {  // Waiting... But not forever......
          cmd_found = false;              // tmr_1 a timer to avoid the stack in the while loop if there is not any bytes on Serial
          break;
        }
        //            delay(1);                            // Delay for nothing delete it if you want
      }

      if (cmd_found == true) {          // So..., A command is found (bytes in Serial buffer egual more than len)
        uint8_t cmd = Nextion.read();  // Create local variable (cmd). Read and store the next byte. This is the command group

        switch (cmd) {      //--------------check for which command has been received

          case 'P': /*or <case 0x50:>  IF 'P' matches, we have the command group "Page".
                            The next byte is the page <Id> according to our protocol.
                            It reads the next byte as a type of <uint8_t variable> and direct send it to:
                            first_refresh_page() function as parameter.
*/
            curr_page = Nextion.read();//------------read the data
            //                  Nex_disp.first_refresh_page(curr_page);
            break;

          case 'L':
            //                  checkbox_count ++;
            if (checkbox_count >= 6)
            {
              checkbox_count = 6;
            }
            check_box = Nextion.read();
            checkbox_press();

            /* < case 0x4C: > (0x4c = ‘L’) IF there is a matching with 'L' then we have the command group "Check Box" according to the protocol

            */

            //                    sending_text((uint8_t)Nextion.read(),(uint8_t)Nextion.read());

            break;

          case 'B':
            //B for button pressed --> instruction at nextion side will be 23 02 42 xx
            //23 -> #.... 02-> no. of bytes.... 42-> B.... xx-> page no. (eg 00,01)......(eg - printh 23 02 42 01 --- # len cmd cnt)

            Check_button_press((uint8_t)Nextion.read());

        }
      }
    }
    else { //--------------------------------------if not received valid command then clear the buffer and discard the data
      while (Nextion.available() > 0)
      {
        char waste = Nextion.read();//-----take a local variable and transfer all the data on the line/buffer to it to clear the buffer
      }
    }
  }

  ////////////////////////////////////// For autotitrator handshake////////////////////////////
  /*
          if(Serial3.available() >= 5 && titra == 0)
          {
            String in_str;
    //          Serial3.println(Serial3.available());
            for(int i=0; i < 5 ; i++)
            {
              in_str += char(Serial3.read());
            }
    //          Serial3.println(in_str);
            if(in_str.indexOf(":HND:") != -1)
            {

              Serial3.println(":HACK:");
              hnd_shk = 1;
            }
            else
            {
              while(Serial3.available() > 0)
              {
                char waste = Serial3.read();
              }
            }
          }*/
}

void Nclass :: first_refresh_page(uint8_t page)
{
  /* a local variable uint8_t <page> it will be created and the value that it gets is the one
     that we have send from <case 'P'>. Every page send it's Id (we have write in everys page "preinitialize page"
     the command <printh 23 02 50 xx> (where xx is the page id in HEX, 00 for 0, 01 for 1, etc)
     we are going to identifying the Id of the page and we are going to send all the values
     that need refresh from the Arduino
  */
  switch (page) {


    case 0x00:

      // Home page. Nothing to refresh for now

      break;


    case 0x01:
      //        Nextion.print("t0.txt=\"Home\"");
      //             Nextion.print("t0.txt=\"Welcome to message page\"");
      //             Nex_disp.NextionEndCommand();
      //             Nex_disp.rtc_check();
      //             NextionEndCommand();         // Remember that 4th line or place called with the number 3 (0,1,2,3,...19)
      break;

    case 0x02:
      break;

    case 0x03:
      //        Nextion.print("t3.txt=\"Overriden Sensors\\r1.   Water Level Sensor\\r2.   Alkali Level Sensor\\r3.   Acid Level Sensor\"");
      //        Nex_disp.NextionEndCommand();
      break;
  }
}

/*
   if button is clicked then execute this loop. Passing the id of the button pressed to the function.
*/
void Nclass :: Check_button_press(uint8_t button)
{
  /*
     Depending on the page user currently is, the button functon is executed
  */
  if (curr_page != 11) //----if page other than 11 then execute this loop when a button is clicked
  {
    exe = 0;
  }
  //  date_time_run = 0;
  switch (button) {
    //------------------------------------------------------------------------------------------------------------------
    case 0x00://----------------------------button 0
      switch (curr_page)
      {
        case 0:

          break;

        case 1://---------------------Page 1
          /*
             Page 1, Button0 -> 'NEW PROCESS'
             Go to new process i.e. user input screen i.e. page 2
          */
          if (Att_set == 1)curr_page = 25; // when ATT is ON the process will start from page 25
          if (Att_set == 0)curr_page = 2;
          break;

        case 2://---------------------Page 2
          /*
             Page 2, Button0 -> 'START'
             Take all the user input values setted by user and start the process
             Go to page 3.
          */
          Nex_disp.check_input_val();//--------Read all the values and store it in the variables.
          if (preset_stg >= 2) //------if process is started from presetted values then clear the varaibles.
          {
            preset_stg = 0;
            preset_disp = 0;
          }
          curr_page = 3;//----------Update the page variable
          //        srat = 1;
          break;

        case 3://---------------------Page 3
          /*
             Page 3, Button0 -> 'OK'
             IF the sensors are overrided then on page 3 will give warning message and indication
             of overrided sensor to user and take user input to start the process even if the sensor is overrided.
             Go to page 4. -- this is done through nextion display
             The page status is updated by sending the current page command message from the display.
          */
          Override = 0;//------reset the variable
          //        curr_page = 4;
          break;

        case 4://---------------------Page 4
          /*
             Page 4, Button0 -> 'ADD ALKALI'
             Clicking on this button will dose 5ml alkali while in between the steam dosing process.
             Set the add alkali variable.
          */
          add_alkali = 1;//-----Set variable to 1
          break;

        case 5://---------------------Page 5
          /*
             Page 5, Button0 -> 'CEAN CYCLE'
             Clicking on this button will take to the cleaning process.
          */
          if (clean == 0) //----if variable is 0 then enter
          {
            clean = 1;//----set variable to 1
          }
          break;

        case 7://---------------------Page 7
          /*
             Page 7, Button0 -> 'PUMP PRIMING'(ON Setting page)
             Clicking on this button will take to pump priming setting.
             Go to page 8
          */

          curr_page = 8;//-----update page variable
          prime = 0;
          break;

        case 8://---------------------Page 8
          /*
             Page 8, Button0 -> 'ACID PUMP'(Pump Priming page)
             Clicking on this button will start the priming of acid pump.
          */
          prime = 2;//------variable set to 2 to start the acid pump priming
          //       exe = 0;//
          break;
        case 9://---------------------Page 9
          /*
             Page 9, Button0 -> 'ACID PUMP'(Pump Calibration page)
             Clicking on this button will start the calibration process of the acid pump.
          */
          printt = 0;
          curr_page = 10;//-----Go to page 10//---update the page variable
          pump_cal = 1;//-------set pump_Cal to 1
          //        exe = 0;//
          break;
        case 10://---------------------Page 10
          /*
             Page 10, Button0 -> 'OK'(Pump Calibration)
             After entering the measured value of the liquid during the calibration userhas to click on
             this button to let the controller know that the value has been entered proceed with further operations.
          */
          calb = 0;//--------reset the variable
          exe = 1;      //have to check
          break;
        case 14://---------------------Page 14
          /*
             Page 14, Button0 -> 'Preset sample name display'(this name is variable as user scrolls through the list)
             Clicking on this button will get inside the preset if its in menu or will take to user input screen if in sub menu of preset.
          */
          if (fav <= 2) //-----if in PRESET tab then enter
          {
            if (preset_disp >= 1) //----if on preset sub menu then enter
            {
              preset_stg = 2;//------for preset sub menu
              preset_disp1 = 0 + up_dwn; //-----transfer the position of the scroll to variable
            }
            else //----------------if on preset main menu then enter
            {
              preset_disp = 1 + up_dwn; //-----transfer the position of the scroll to variable
            }
          }
          else if (fav == 3)//-----if in FAVOURATE tab then enter
          {
            preset_stg = 2;
            preset_disp = main_fav[0];//------transfer the main menu preset position
            preset_disp1 = sub_fav[0];//------transfer the sub menu preset position
          }
          //        preset_disp >= 1 ? preset_stg = 2;preset_disp1=0+up_dwn: preset_disp = 1+up_dwn;
          up_dwn = 0; //----reset variable
          printt = 0; //----reset variable
          break;
        case 15://---------------------Page 15
          /*
             Page 15, Button0 -> 'CALCULATE NITROGEN' (DATA tab / menu)
             Selection button to calculate nitrogen. If clicked then the nitrogen claculation page will be opened.
             Go to page 16
          */
          calu = 1;
          one = 0;
          curr_page = 16; //-----update page variable
          break;
        case 16://---------------------Page 16
          /*
             Page 16, Button0 -> Sample selection for nitrogen calculation or protein calculation.
             Clicking on this button will select the 1st sample in the drop down list for nitrogen or protein calculation.
             Depending on the sample the formula for nitrogen and protein calculation changes.
          */
          selected_cal = 1;//-----set variable to 1
          break;
        case 17://---------------------Page 17
          /*
             Page 17, Button0 -> 'CALCULATE'
             After entering all the parameters for calculating the nitrogen clicking on this button will
             calculate the final result and %nitrogen and display the value on the display.
          */
          Setting.nitrogen_read();//-------read the parameters given by user
          calculate = 1;//-----------------set the calculate variable
          break;
        case 18://---------------------Page 18
          /*
             Page 17, Button0 -> 'CALCULATE'
             After entering all the parameters for calculating the nitrogen clicking on this button will
             calculate the final result and %nitrogen and %protein and display the value on the display.
          */
          Setting.protein_read();//-------read the parameters given by user
          calculate = 1;//-----------------set the calculate variable
          break;

        //NEW

        case 22://---------------------Page 22 :: Button0 ->ATT/OFF
          /*
            Page 22, Button0 -> ATT ON

          */
          Att_set = 1;
          curr_page = 22;
          break;
        case 23://---------------------Page 23 :: Button0 ->ATT START CMD
          //          Serial3.println("ATT_Start() called");
          //          Setting.check_calb_val();
          attFlag = 1;
          if (Nextion.available() > 0) //---if greater than 0 bytes then read
          {
            Est_ep = Nextion.read();
            //              Serial3.print("Est_ep:");
            //              Serial3.println(Est_ep);
            estFlag = 1;
          }
          break;

        case 24://---------------------Page 24  //NEW_Calib
          /*
             Page 24, Button0 -> 'OK'(Pump Calibration)
             After entering the measured value of the liquid during the calibration userhas to click on
             this button to let the controller know that the value has been entered proceed with further operations.
          */

          calbLow = 1;
          Setting.check_calb_val();//------Read the value input given by the user for calibration
          calb = 0;//--------reset the variable
          exe = 1;      //have to check

          break;

        case 25://---------------------Page 25
          /*
             Page 25, Button0 -> ' NITROGEN' (menu)
             Selection button to calculate nitrogen. If clicked then the nitrogen page will be opened.
             Go to page 26
          */
          calu = 1;
          one = 0;
          curr_page = 26;
          break;

        case 26://---------------------Page 26 :: Button0 ->NEW PROCESS > NITRO
          /*
             Page 26, Button0 -> Sample selection for nitrogen calculation or protein calculation.
             Clicking on this button will select the 1st sample in the drop down list for nitrogen or protein calculation.
             Depending on the sample the formula for nitrogen and protein calculation changes.
          */
          selected_cal = 1;//-----set variable to 1
          break;
        case 27://---------------------Page 26 :: Button0 ->NEW PROCESS > NITRO
          /*
             Page 27, Button0 -> Sample selection for nitrogen calculation or protein calculation.
             Clicking on this button will select the 1st sample in the drop down list for nitrogen or protein calculation.
             Depending on the sample the formula for nitrogen and protein calculation changes.
          */
          Serial3.println("Nitrogen");
          Nex_disp.check_nitrogen_val();
          curr_page = 2;
          break;
        case 28://---------------------Page 28
          /*
             Page 28, Button0 -> CONTINUE with last Sample selection for nitrogen calculation or protein calculation.
          */
          if (pro == 1)
          {
            curr_page = 29;
          }
          else {
            curr_page = 27;
            pro = 0;
          }
          break;

        case 29://---------------------Page 29 :: Button0 ->NEW PROCESS > Protein
          /*
             Page 29, Button0 -> Sample selection for nitrogen calculation or protein calculation.
             Clicking on this button will select the 1st sample in the drop down list for nitrogen or protein calculation.
             Depending on the sample the formula for nitrogen and protein calculation changes.
          */
//          Serial3.println("Protein");
          Nex_disp.check_protein_val();
          curr_page = 2;
          break;
        case 30://---------------------Page 30 :: Button0 ->vol cross check "START"
          TitrateFlag = 1;
          break;
        case 31://---------------------Page 31 :: Button0 ->TT clean "drain ON"
            drain_status = !drain_status; //toggle for manual draining
            curr_page = 31;
          break;

      }
      break;
    //------------------------------------------------------------------------------------------------------------------
    case 0x01:                      //button 1
      switch (curr_page)
      {
        case 0:
          break;

        case 1://---------------------Page 1
          /*
             Page 1, Button1 -> 'PRESETS'
             Click on this button will enter into preset list main menu
             It will go to page 14
          */
          curr_page = 14;//-------update the page variable
          preset_stg = 1;//------set variable to 1
          fav = 0;
          preset_disp = 0;
          break;
        case 2://---------------------Page 2
          /*
             Page 2, Button1 -> 'SAVE PRESET'(USER INPUT when entered from preset)
             This will save the edited value of the parameters set by the user in user defined presets.
          */
          if (preset_stg == 2)    //page 2 (save to preset) button
          {
            save_preset();//--------read the values entered by the user
            preset_stg = 3;//-----set variable to 3 to save the values to eeprom
          }
          break;
        case 3://---------------------Page 3
          /*
             Page 3, Button1 -> 'BACK'
             TO go back to the 2nd page click on this button
             It will go to page 2
          */
          curr_page = 2;//-------update the page variable
          once = 0;
          break;

        case 4://---------------------Page 4
          /*
             Page 4, Button1 -> 'OK'
             When in cleaning process. We ask user to load the test tube with distilled water before start of cleaning cycle.
             User have to give feedback/input by clicking on the OK button to start the cleaning process.
          */
          if (clean == 1) //-------if in cleaning process
          {
            tube_load = 1;//-----set variable to 1 to indicate that test tube is loaded
          }
          else//------------------for remove conical flask message if used old condensor without NRV valve
          {
            sample_remove = 1;
          }
          break;

        case 7://---------------------Page 7
          /*
             Page 7, Button1 -> 'PUMP CALIBRATION'(IN Settings menu)
             Click on this button will enter into pump calibration setting.
             It will go to page 9
          */
          curr_page = 9;//-------update the page variable
          break;

        case 8://---------------------Page 8
          /*
             Page 8, Button1 -> 'ALKALI PUMP'(IN Pump Priming)
             Click on this button will start the priming of alkali pump
          */
          prime = 3;
          //           exe = 0;//
          break;

        case 9://---------------------Page 9
          /*
             Page 9, Button1 -> 'ALKALI PUMP'(IN Pump Calibration)
             Click on this button will start the calibration process of alkali pump
          */
          printt = 0;
          curr_page = 10;//-------update the page variable
          pump_cal = 2;//--------set variable to 2 for alkali pump calibration
          //           exe = 0;
          break;

        case 10://---------------------Page 10
          /*
             Page 10, Button1 -> 'SAVE'(IN Pump Calibration)
             Click on this button will save the measured volume entered by the user and
             calibrate the pump accordingly.
          */
          save = 1;
          if (calb == 1) //--------------------if incide calibration mode
          {
            Setting.check_calb_val();//------Read the value input given by the user for calibration
            //             Serial3.println("User input :");  Serial3.print(cal_val);
          }
          break;

        case 11://---------------------Page 11
          /*
             Page 11, Button1 -> 'SAVE'(IN Sensor Override)
             Click on this button will save the status of the sensors enable or disbale
          */
          //            exe = 0;
          //            save = 1;
          Setting.check_override_val();//--------------read the status of the sensors and save that to eeprom
          break;

        case 12://---------------------Page 12
          /*
             Page 12, Button1 -> 'SAVE'(Date and Time Set)
             Click on this button will save and set the date and time selected by the user.
          */
          //           save = 1;
          Nex_disp.save_date_time();//-------------read the date and time entered by the user
          break;
        case 14://---------------------Page 14
          /*
             Page 14, Button1 -> 'Preset sample name display'(this name is variable as user scrolls through the list)
             Clicking on this button will get inside the preset if its in menu or will take to user input screen if in sub menu of preset.
          */
          if (fav <= 2) //-----if in PRESET tab then enter
          {
            if (preset_disp >= 1) //----if on preset sub menu then enter
            {
              preset_stg = 2;
              preset_disp1 = 1 + up_dwn; //-----transfer the position of the scroll to variable
            }
            else if (preset_disp == 0) //----------------if on preset main menu then enter
            {
              preset_disp = 2 + up_dwn; //-----transfer the position of the scroll to variable
            }
          }
          else if (fav == 3)//-----if in FAVOURATE tab then enter
          {
            preset_stg = 2;
            preset_disp = main_fav[1];//------transfer the main menu preset position
            preset_disp1 = sub_fav[1];//------transfer the main menu preset position
          }
          //        preset_disp >= 1 ? preset_stg = 2 : preset_disp = 1+up_dwn;
          up_dwn = 0;
          printt = 0;
          break;
        case 15://---------------------Page 15//-----------------------//Calculate Protein(Data)
          /*
             Page 15, Button1 -> 'CALCULATE PROTEIN'(In Data menu)
             Selection button to calculate protein. If clicked then the protein claculation page will be opened.
             Go to page 16
          */
          calu = 2;//--------------Set this to 2 for peotein calculation
          one = 0;
          curr_page = 16;//--------Update the page variable
          break;
        case 16://---------------------Page 16
          /*
             Page 16, Button1 -> Sample selection for nitrogen calculation or protein calculation.
             Clicking on this button will select the 1st sample in the drop down list for nitrogen or protein calculation.
             Depending on the sample the formula for nitrogen and protein calculation changes.
          */
          selected_cal = 2;//------set variable to 2 as second sample option is selected
          break;
        case 20://---------------------Page 20//------------------------//Temperature probe error (Factory reset)
          /*
             Page 20, Button1 -> 'Temperature probe error set'.
             Temperature probe error set option is selected in Factory settings and the error setting tab /window
             is display on the screen.
          */
          if (fact == 0) //-----if nothing is selected
          {
            fact = 2;//------set fact 2 for temperature error option
          }
          break;
        //NEW
        case 22://---------------------Page 22
          /*
             Page 21, Button1 -> ATT OFF.

          */
          Att_set = 0; //ATT OFF
          curr_page = 22;
          break;

        case 23://---------------------Page 23
          /*
             Page 23, Button1 -> vessle clean ATT.
          */
          //          cln = 1;
          break;

        case 24://---------------------Page 23 //NEW_Calib
          /*
             Page 24, Button1 -> 'SAVE'(IN Pump Calibration)
             Click on this button will save the measured volume entered by the user and
             calibrate the pump accordingly.
          */

          //          save = 1;
          calb = 0;//--------reset the variable
          Setting.check_calb_val();//------Read the value input given by the user for calibration
          calbHigh = 1;



          break;

        case 25://---------------------Page 25
          /*
             Page 25, Button1 -> select Protein.

          */
          calu = 2;//--------------Set this to 2 for peotein calculation
          one = 0;
          pro = 1;
          curr_page = 26;
          break;

        case 26://---------------------Page 26
          /*
             Page 26, Button1 -> Sample selection for nitrogen calculation or protein calculation.
             Clicking on this button will select the 1st sample in the drop down list for nitrogen or protein calculation.
             Depending on the sample the formula for nitrogen and protein calculation changes.
          */
          selected_cal = 2;//------set variable to 2 as second sample option is selected
          break;

        case 28://---------------------Page 27
          /*
             Page 28, Button1 -> EXIT
          */
          curr_page = 1;
          pro = 0;
          break;
        case 30://---------------------Page 30
          /*
             Page 30, Button1 -> Vol. cross check STOP.
          */
          //           Serial3.println("Stop pressed");
          TitrateVal = 1;
          curr_page = 30;
          break;


        case 31://---------------------Page 31
          /*
             Page 31, Button1 -> vessle clean ATT.
          */
          cln = 1;
          break;
      }
      break;
    //-----------------------------------------------------------------------------------------------------------------------
    case 0x02:                      //button 2
      switch (curr_page)
      {
        case 0:
          break;

        case 1://---------------------Page 2
          /*
             Page 1, Button2 -> 'Favourites'.
             The selected presets by the user as favourites are displayed and listed in this tab.
             Max 6 favourites can be selected by user.
             Go to page 14.
          */
          fav = 3;//-------------Set variable to 3 for favouries menu
          preset_stg = 1;
          curr_page = 14;//------update the page variable
          break;

        case 2://---------------------Page 2
          /*
             Page 2, Button2 -> 'BACK'(User Input page).
             Clicking on this button will take back to the HOME screen
          */
          change_page = 1;  //change page to page 1 (HOME Page) from user input page
          break;

        case 4://---------------------Page 4
          /*
             Page 4, Button2 -> 'EXIT'(In process screen).
             Clicking on this button will Exit from the current process and return to the Home screen i.e. page 1.
          */
          if (clean == 0) //---------If exited from the Steam dosing process
          {
            curr_page = 1;//------update the page variable
            Exit = 1;//--------Set the variable to 1 for exit from the loop
            once = 0;
            clean = 0;
          }
          else if (clean == 1) //-------If exited from the cleaning process
          {
            clean = 0;
            curr_page = 1;//------update the page variable
            Exit = 1;//--------Set the variable to 1 for exit from the loop
            once = 0;
          }
          break;

        case 5://---------------------Page 5  :://NEW
          /*
             Page 5, Button2 -> 'NEW PROCESS'(Process Completion).
             Clicking on this button will take to the user input screen to start the new process.
          */
          //          curr_page = 1;//------update the page variable
          preset_stg = 0; //--reset variable (10/02/2022)
          stage = 0;
          once = 0;
          clean = 0;

          //NEW
          curr_page = 22;
          break;

        case 6://---------------------Page 6
          /*
             Page 6, Button2 -> 'EXIT'(Process Termination)
             Click exit to exit the screen and get back to user input screen to start new process.
          */
          curr_page = 1;//------update the page variable
          //          date_time_run = 1;
          Exit = 1;
          preset_stg = 0; //--reset variable (10/02/2022)
          once = 0;
          break;

        case 7://---------------------Page 7
          /*
             Page 7, Button2 -> 'BACK'(Setting menu)
             Click this button to get back to the Home screen from setting screen.
          */
          curr_page = 1;
          //          Serial3.println("inn");
          break;

        case 8://---------------------Page 8
          /*
             Page 8, Button2 -> 'EXIT'(Pump Priming)
             Click this button to exit from the pump priming screen.
             Turn OFF all the peristaltic pump before exit from the screen. Go to page 7 i.e. settings menu
          */
          digitalWrite(boric_enb, HIGH);
          digitalWrite(alkali_enb, HIGH);
          digitalWrite(water_enb, HIGH);
          digitalWrite(boric_pump, LOW);
          digitalWrite(alkali_pump, LOW);
          digitalWrite(water_pump, LOW);
          prime = 0;
          //          exe = 0;//
          curr_page = 7;//------update the page variable
          break;

        case 9://---------------------Page 9
          /*
            Page 9, Button2 -> 'EXIT'(Pump Calibration)
            Click this button to exit from the pump calibration Selection setting. Go to Setting menu
          */
          curr_page = 7;//------update the page variable
          //            exe = 0;
          break;

        case 10://---------------------Page 10
          /*
             Page 10, Button2 -> 'EXIT'(Pump Calibration)
             Click this button to exit from the pump calibration setting. Go to Setting menu.
             Go to the Pump Calibration selection screen
          */
          curr_page = 9;//------update the page variable
          amt = 10;//-----------set variable to default value
          calb = 0;
          //          exe = 0;//
          break;

        case 11://---------------------Page 11
          /*
             Page 11, Button2 -> 'EXIT'(Sensor Override)
             Click this button to exit from the Sensor override setting screen. Go to Setting menu
          */
          curr_page = 7;//------update the page variable
          //         exe = 0;//
          break;

        case 12://---------------------Page 12
          /*
             Page 12, Button2 -> 'EXIT'(Set Date and Time)
             Click this button to exit from the Set Date and Time setting. Go to Setting menu
          */
          curr_page = 7;//------update the page variable
          //          exe = 0;//
          break;
        case 13://---------------------Page 13
          //          curr_page = 1;
          break;
        case 14://---------------------Page 14
          /*
             Page 14, Button2 -> 'Preset sample name display'(this name is variable as user scrolls through the list)
             Clicking on this button will get inside the preset if its in menu or will take to user input screen if in sub menu of preset.
          */
          if (fav <= 2) //-----if in PRESET tab then enter
          {
            if (preset_disp >= 1) //----if on preset sub menu then enter
            {
              preset_stg = 2;
              preset_disp1 = 2 + up_dwn; //-----transfer the position of the scroll to variable
            }
            else //----------------if on preset main menu then enter
            {
              preset_disp = 3 + up_dwn; //-----transfer the position of the scroll to variable
            }
          }
          else if (fav == 3)//-----if in FAVOURATE tab then enter
          {
            preset_stg = 2;
            preset_disp = main_fav[2];//------transfer the main menu preset position
            preset_disp1 = sub_fav[2];//------transfer the sub menu preset position
          }
          //        preset_disp >= 1 ? preset_stg = 2 : preset_disp = 1+up_dwn;
          up_dwn = 0;
          printt = 0;
          break;
        case 16://---------------------Page 16
          /*
             Page 16, Button2 -> Sample selection for nitrogen calculation or protein calculation.
             Clicking on this button will select the 1st sample in the drop down list for nitrogen or protein calculation.
             Depending on the sample the formula for nitrogen and protein calculation changes.
          */
          selected_cal = 3;
          break;
        case 17://---------------------Page 17
          /*
             Page 17, Button2 -> 'SEND TO PC'(Calculate Nitrogen)
             Click this button to send the data calculated to the PC.
          */
          send_data = 1;//---Set variable to 1 for data transfer
          break;
        case 18://---------------------Page 18
          /*
             Page 18, Button2 -> 'SEND TO PC'(Calculate Protein)
             Click this button to send the data calculated to the PC.
          */
          send_data = 1;//---Set variable to 1 for data transfer
          break;
        case 20://---------------------Page 20
          /*
             Page 20, Button2 -> 'BACK'(Factory reset)
             Click this button to go back to the setting screen.
          */
          curr_page = 7;//------update the page variable
          //        Serial3.println("DONT KNOW CASE 7");
          break;

        //NEW
        case 22://---------------------Page 22 :: ATT EXIT
          //      Proc.ATT_Stop();
          //           Page 22, Button2 -> 'BACK'(Factory reset)
          //      Serial3.println("ATT_Stop reached");
          attExit = 1;
          attFlag = 0;
          attLoopFlag = 0;

          curr_page = 7;//------update the page variable [Home Menu]
          break;
        case 23://---------------------Page 24 //Calibration exit
          /*
             Page 23, Button2 -> 'EXIT' from ATT page
          */
          attExit = 1;
          attFlag = 0;
          attLoopFlag = 0;
          curr_page = 1;//------update the page variable
          break;

        //NEW_Calib
        case 24://---------------------Page 24 //Calibration exit
          /*
             Page 24, Button2 -> 'EXIT'(Pump Calibration)
             Click this button to exit from the pump calibration setting. Go to Setting menu.
             Go to the Pump Calibration selection screen
          */
          curr_page = 9;//------update the page variable
          calb = 0;
          break;

        case 25://---------------------Page 25
          /*
             Page 25, Button2 -> 'Exit'
             Clicking on this button will get into Home screen.
          */
          calu = 0;
          curr_page = 1;
          break;

        case 26://---------------------Page 16
          /*
             Page 26, Button2 -> Sample selection for nitrogen calculation or protein calculation.
             Clicking on this button will select the 1st sample in the drop down list for nitrogen or protein calculation.
             Depending on the sample the formula for nitrogen and protein calculation changes.
          */
          selected_cal = 3;
          break;

        case 27://---------------------Page 27
          /*
             Page 27, Button2 ->
             BACK button
          */
          curr_page = 26;
          break;

        case 29://---------------------Page 27
          /*
             Page 29, Button2 ->
             BACK button
          */
          curr_page = 26;
          break;
        case 30://---------------------Page 30
          /*
             Page 30,  Button2 ->
             vol. cross check page EXIT button
          */
          titrateExit = 1;
          curr_page = 30;
          break;
        case 31://---------------------Page 30
          /*
             Page 31,  Button2 ->
             EXIT button
          */
          drain_status=0;   //reset drain variable
          digitalWrite(drain_pump, LOW);
          curr_page = 1;
          break;
      }
      break;




    //----------------------------------------------------------------------------------------------------------------------
    case 0x03:                      //button 3
      switch (curr_page)
      {
        case 1://---------------------Page 1
          /*
             Page 1, Button3 -> 'DATA'(Home screen)
             Click this button to go data calculation selection screen.
          */
          curr_page = 15;//------update the page variable
          break;

        case 2://---------------------Page 2
          break;

        case 7://---------------------Page 7
          /*
             Page 7, Button3 -> 'SENSOR OVERRIDE'(Settings menu)
             Click this button to go sensor override setting to enable and disable sensors.
          */
          curr_page = 11;//------update the page variable
          break;
        case 8://---------------------Page 8
          /*
             Page 8, Button3 -> 'WATER PUMP'(Pump Priming)
             Clicking on this button will start the priming of the water pump.
          */
          prime = 4;//-----Set variable to 4 for water pump priming
          break;
        case 9://---------------------Page 9
          /*
             Page 9, Button3 -> 'WATER PUMP'(Pump Calibration)
             Clicking on this button will start the one point calibration of the water pump.
          */
          printt = 0;
          curr_page = 10;//------update the page variable
          pump_cal = 3;
          break;


        case 14://---------------------Page 14
          /*
             Page 14, Button3 -> 'Preset sample name display'(this name is variable as user scrolls through the list)
             Clicking on this button will get inside the preset if its in menu or will take to user input screen if in sub menu of preset.
          */
          if (fav <= 2) //-----if in PRESET tab then enter
          {
            if (preset_disp >= 1) //----if on preset sub menu then enter
            {
              preset_stg = 2;
              preset_disp1 = 3 + up_dwn; //-----transfer the position of the scroll to variable(3rd button + up_down scroll)
            }
            else//----------------if on preset main menu then enter
            {
              preset_disp = 4 + up_dwn; //-----transfer the position of the scroll to variable((3rd button+1) + up_down scroll)
            }
          }
          else if (fav == 3)//-----if in FAVOURATE tab then enter
          {
            preset_stg = 2;
            preset_disp = main_fav[3];//------transfer the main menu preset position
            preset_disp1 = sub_fav[3];//------transfer the main menu preset position
          }
          //       preset_disp = 4+up_dwn;
          up_dwn = 0;
          printt = 0;
          break;
        case 16://---------------------Page 16
          /*
             Page 16, Button3 -> Sample selection for nitrogen calculation or protein calculation.
             Clicking on this button will select the 1st sample in the drop down list for nitrogen or protein calculation.
             Depending on the sample the formula for nitrogen and protein calculation changes.
          */
          selected_cal = 4;
          break;
        case 20://---------------------Page 20
          /*
             Page 20, Button3 -> 'CYCLE COUNT'(Factory Reset)
             Clicking on this button will display the count of cycle performed on the machine and the time machine has been running.
          */
          if (fact == 0)
          {
            fact = 4;
          }
          break;

        case 22://---------------------Page 22
          /*
             Page 22, Button3 -> Test autotitrator
             Clicking on this button will route to autotitrator page
          */
          curr_page = 23;
          break;
        case 26://---------------------Page 16
          /*
             Page 26, Button3 -> Sample selection for nitrogen calculation or protein calculation.
             Clicking on this button will select the 1st sample in the drop down list for nitrogen or protein calculation.
             Depending on the sample the formula for nitrogen and protein calculation changes.
          */
          selected_cal = 4;
          break;
      }
      break;
    //-------------------------------------------------------------------------------------------------------------------
    case 0x04:                      //button 4
      switch (curr_page)
      {
        case 1://---------------------Page 1
          /*
             Page 1, Button4 -> 'SETTINGS'(Home screen)
             Clicking on this button will get into settings menu list.
          */
          curr_page = 7;//------update the page variable
          break;

        case 2://---------------------Page 2

          break;

        case 7://---------------------Page 7
          /*
             Page 7, Button4 -> 'Set date and time'(Setting screen)
             Clicking on this button will get in set date and time setting.
          */
          curr_page = 12;//------update the page variable
          break;

        case 8://---------------------Page 8
          /*
             Page 8, Button4 -> 'STOP'(Pump Priming)
             Clicking on this button will stop the ongoing pump priming and turn off the pump.
          */
          prime = 0;
          break;

        case 9://---------------------Page 9   //NEW_Calib
          /*
             Page 9, Button4 -> 'Titrator PUMP'(Pump Calibration)
             Clicking on this button will start the one point calibration of the water pump.
          */
          printt = 0;
          curr_page = 24;//-----Go to page 24//---update the page variable
          pump_cal = 5;//-------set pump_Cal to 1
          amt = 1;
          break;
        case 14://---------------------Page 14
          /*
            Page 14, Button4 -> 'Preset sample name display'(this name is variable as user scrolls through the list)
            Clicking on this button will get inside the preset if its in menu or will take to user input screen if in sub menu of preset.
          */
          if (fav <= 2) //-----if in PRESET tab then enter
          {
            if (preset_disp >= 1) //----if on preset sub menu then enter
            {
              preset_stg = 2;
              preset_disp1 = 4 + up_dwn; //-----transfer the position of the scroll to variable
            }
            else//----------------if on preset main menu then enter
            {
              preset_disp = 5 + up_dwn; //-----transfer the position of the scroll to variable
            }
          }
          else if (fav == 3)//-----if in FAVOURATE tab then enter
          {
            preset_stg = 2;
            preset_disp = main_fav[4];//------transfer the main menu preset position
            preset_disp1 = sub_fav[4];//------transfer the main menu preset position
          }
          //       preset_disp >= 1 ? preset_stg = 2 : preset_disp = 1+up_dwn;
          up_dwn = 0;
          printt = 0;
          break;
        case 16://---------------------Page 16
          /*
             Page 16, Button4 -> Sample selection for nitrogen calculation or protein calculation.
             Clicking on this button will select the 1st sample in the drop down list for nitrogen or protein calculation.
             Depending on the sample the formula for nitrogen and protein calculation changes.
          */
          selected_cal = 5;
          break;
        case 20://---------------------Page 20
          fact = 1;
          break;

        case 26://---------------------Page 26
          /*
             Page 26, Button4 -> Sample selection for nitrogen calculation or protein calculation.
             Clicking on this button will select the 1st sample in the drop down list for nitrogen or protein calculation.
             Depending on the sample the formula for nitrogen and protein calculation changes.
          */
          selected_cal = 5;
          break;
      }
      break;
    //-----------------------------------------------------------------------------------------------------------------------
    case 0x05:                      //button 5
      switch (curr_page)
      {
        case 1://---------------------Page 1
          /*
             Page 1, Button5 -> 'HELP'(Home screen)
             Clicking on this button will get into Help screen.
          */
          curr_page = 13;
          break;

        case 2://---------------------Page 2

          break;

        //      case 7://---------------------Page 7 //NEW
        //      /*
        //       * Page 7, Button5 -> 'SETTINGS'(Home screen)
        //       * Clicking on this button will get into settings menu list.
        //       */
        //
        //       Serial3.println("ATT Setting");
        //       curr_page = 22;
        ////         curr_page = 20; //existed!
        //      break;

        case 7://---------------------Page 7

          curr_page = 20;
          break;



        //NEW
        case 8://---------------------Page 8
          /*
             Page 8, Button5 -> 'TITRATOR PUMP'(Pump Priming page)
             Clicking on this button will start the priming of acid pump.
          */
          prime = 5;//------variable set to 5 to start the acid pump priming
          //       exe = 0;//
          break;










        case 14://---------------------Page 14
          /*
             Page 14, Button5 -> 'Preset sample name display'(this name is variable as user scrolls through the list)
             Clicking on this button will get inside the preset if its in menu or will take to user input screen if in sub menu of preset.
          */
          if (fav <= 2) //-----if in PRESET tab then enter
          {
            if (preset_disp >= 1) //----if on preset sub menu then enter
            {
              preset_stg = 2;
              preset_disp1 = 5 + up_dwn; //-----transfer the position of the scroll to variable
            }
            else
            {
              preset_disp = 6 + up_dwn; //-----transfer the position of the scroll to variable
            }
          }
          else if (fav == 3)//-----if in FAVOURATE tab then enter
          {
            preset_stg = 2;
            preset_disp = main_fav[5];//------transfer the main menu preset position
            preset_disp1 = sub_fav[5];//------transfer the main menu preset position
          }
          up_dwn = 0;
          printt = 0;
          break;

        case 16://---------------------Page 16
          /*
             Page 16, Button5 -> Sample selection for nitrogen calculation or protein calculation.
             Clicking on this button will select the 1st sample in the drop down list for nitrogen or protein calculation.
             Depending on the sample the formula for nitrogen and protein calculation changes.
          */
          selected_cal = 6;
          break;
        case 26://---------------------Page 26
          /*
             Page 26, Button5 -> Sample selection for nitrogen calculation or protein calculation.
             Clicking on this button will select the 1st sample in the drop down list for nitrogen or protein calculation.
             Depending on the sample the formula for nitrogen and protein calculation changes.
          */
          selected_cal = 6;
          break;
      }
      break;
    //------------------------------------------------------------------------------------------------------------------
    case 0x06:                          //button 6
      switch (curr_page)
      {
        case 1://---------------------Page 1
          /*
             Page 1, Button6 -> 'Clean menu'
             Clicking on this button will get into Clean screen.
          */
          curr_page = 31;
          break;
        case 7://---------------------Page 7 //NEW :: ATT
          /*
             Page 7, Button6 -> 'SETTINGS'(Home screen)
             Clicking on this button will get into settings menu list.
          */
          //       Serial3.println("ATT Setting");
          attFlag = 0;
          attExit = 0;
          //          curr_page = 22;// ATT main page
          curr_page = 22;// ATT ON/OFF page
          break;



        case 14://---------------------Page 14
          if (fav != 3) //for preset
          {
            if (preset_stg == 1 && preset_disp == 0)          //if main_menu -> go to page 1 (home page)
            {
              preset_stg = 4;
            }
            else if (preset_stg == 1 && preset_disp != 0)     //if inside menu -> go to main menu
            {
              preset_disp = 0;
            }
          }
          else if (fav == 3)  //for favourites
          {
            preset_stg = 4;
          }
          printt = 0;
          up_dwn = 0;
          break;

        case 15://---------------------Page 15
          /*
             Page 15, Button6 -> 'BACK'(DATA screen)
             Clicking on this button will get into Home screen.
          */
          calu = 0;
          curr_page = 1;
          break;

        case 16://---------------------Page 16
          /*
             Page 16, Button6 -> Sample selection for nitrogen calculation or protein calculation.
             Clicking on this button will select the 1st sample in the drop down list for nitrogen or protein calculation.
             Depending on the sample the formula for nitrogen and protein calculation changes.
          */
          selected_cal = 7;
          break;

        case 17://---------------------Page 17
          /*
             Page 15, Button6 -> 'EXIT'(Calculate Nitrogen)
             Clicking on this button will exit from the page and go to page 16.
          */
          selected_cal = 0;
          curr_page = 16;
          break;

        case 18://---------------------Page 18
          selected_cal = 0;
          curr_page = 16;
          break;
        case 26://---------------------Page 26
          /*
             Page 26, Button6 -> Sample selection for nitrogen calculation or protein calculation.
             Clicking on this button will select the 1st sample in the drop down list for nitrogen or protein calculation.
             Depending on the sample the formula for nitrogen and protein calculation changes.
          */
          selected_cal = 7;
          break;
      }
      break;
    //-----------------------------------------------------------------------------------------------------------------
    case 0x07:                            //button 7
      switch (curr_page)
      {
        case 1://---------------------Page 1
          /*
             Page 1, Button6 -> 'vol cross check'
             Clicking on this button will get into vol cross check menu
          */
          curr_page = 30;
          break;
      }

      if (curr_page == 11) //---------------------Page 11
      {
        /*
          Page 11, Button7 -> 'DRAIN PUMP'(Sensor Override)
          Clicking on this button will enable or disable the test tube drain pump.
        */
        if (drain_en == 0) //-----if pump is disabled then enter
        {
          drain_en = 1;//----1 means pump enable
        }
        else if (drain_en == 1) //-----if pump is enabled then enter
        {
          drain_en = 0;//----0 means pump disable
        }
      }
      else if (curr_page == 14) //---------------------Page 14
      {
        /*
           Page 14, Button7 -> 'UP Scrol'(Presets)
           Clicking on this button will scroll the preset menu.
        */
        if (up_dwn != 0)
        {
          //        exe = 0;//
          up_dwn = up_dwn - 1;
        }
      }
      else if (fact == 2 && curr_page == 20) //---------------------Page 20
      {
        if (Nextion.available() > 0)
        {
          prob_err = Nextion.read();
        }
        fact = 3;
      }
      break;
    //-------------------------------------------------------------------------------------------------------------------
    case 0x08:                          //button 8
      if (curr_page == 14) //---------------------Page 14
      {
        /*
           Page 14, Button8 -> 'DOWN Scrol'(Presets)
           Clicking on this button will scroll the preset menu.
        */
        //        exe = 0;//
        up_dwn = up_dwn + 1;
      }
      else if (curr_page == 16) //---------------------Page 16
      {
        /*
           Page 16, Button8 -> 'Drop down button'(Data)
           Clicking on this button will show all the options of sample list for calculation.
        */
        show = 1;
      }
      else if (curr_page == 20) //---------------------Page 20
      {
        fact = 0;
      }

      else if (curr_page == 26) //---------------------Page 26// NEW added KDI060
      {
        /*
           Page 26, Button8 -> 'Drop down button'(Data)
           Clicking on this button will show all the options of sample list for calculation.
        */
        //        Serial3.println("page 26 button 8");
        show = 1;
      }
      break;
    //--------------------------------------------------------------------------------------------------------------------
    case 0x09:
      if (curr_page == 16) //---------------------Page 16
      {
        /*
             Page 16, Button9 -> 'NEXT'(Data)
             Clicking on this button will get to the calculation screen of protein or nitrogen.
        */
        show = 2;
      }
      if (curr_page == 26) //---------------------Page 16
      {
        /*
             Page 26, Button9 -> 'NEXT'
             Clicking on this button will get to the enter(user) process values.
        */
        //        Serial3.println("page 26 button 9");
        if (pro == 1) {
          curr_page = 29;
        }
        else
          curr_page = 27;
      }
      break;
    //--------------------------------------------------------------------------------------------------------------------
    case 0x10:
      if (curr_page == 16) //---------------------Page 16
      {
        /*
           Page 16, Button10 -> 'BACK'(Data)
           Clicking on this button will take back to screen no. 15.
        */
        //         Serial3.println("page 16 button 10");
        show = 0;//--------------reset variables
        selected_cal = 0;//--------------reset variables
        curr_page = 15;
      }

      if (curr_page == 26) //---------------------Page 26
      {
        /*
           Page 26, Button10 -> 'BACK'
           Clicking on this button will take back to screen no. 15.
        */
        //        Serial3.println("page 26 button 10");
        show = 0;//--------------reset variables
        selected_cal = 0;//--------------reset variables
        pro = 0;
        curr_page = 25;
      }
      break;
      //--------------------------------------------------------------------------------------------------------------------
  }

}

//------------------------------Function performed after check box is clicked------------------------//
void Nclass :: checkbox_press()
{
  fav = 2;//------if check box is clicked then set fav variable to 2 to set the favourites and save it.
}

void Nclass :: checkbox_loop()
{

}

//---------------------------------Read the input variables from display----------------------//
void Nclass :: check_input_val()
{
  uint8_t vals[6] = {0}; //---------Take local variable array to store data received from display
  if (Nextion.available() > 2)
  {
    for (int i = 0 ; i <= 5 ; i++) //-----for loop from 0-5
    {
      vals[i] = Nextion.read();//-------Read data received from display
    }
  }
  //---Transfer data received to the global variables used in code for process
  dose_alkali = vals[0];
  dose_acid = vals[1];
  dilu_water = vals[2];
  steam_power = vals[3];
  wait_time = vals[4];
  dosing_time = vals[5];
}

void Nclass :: check_nitrogen_val()
{

  byte val1[3] = {0, 0, 0}; //-----local array of 3
  byte val2[3] = {0, 0, 0};
  byte val3[3] = {0, 0, 0};
  byte val4[3] = {0, 0, 0};
  //  float sample_weight = 0.0;
  //float normality = 0.0;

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
    norma = val2[2];
    norma = norma << 8 | val1[2];
    burtte = val2[1];
    burtte = burtte << 8 | val1[1];
    //------data received from the display is in interger form so have to convert to decimal/float value
    if (selected_cal == 2) //------------If Water/Brewery sample type is selected then enter
    {
      sample_weight = weight / 10.0; //------divide by 10 because there will be single digit after the decimal point
    }
    else//------sample type selected other than water then enter
    {
      sample_weight = weight / 10000.0; //----divide by 10000
    }
    //    burtte_teading = burtte / 100.0;
    normality = norma / 10000.0;
    att_on = 1; //for automatically go on titration page
    //    Serial3.println("Nitrogen");
    //    Serial3.println(weight);
    //    Serial3.println(burtte);
    //    Serial3.println(norma);
  }
}
///////////////////////////////////protein values///////////////////////////

void Nclass :: check_protein_val()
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
    //    burtte_teading = burtte / 100.0;
    normality = norma / 10000.0;
    protein_factor = factor / 100.0;
    exe = 1;
    att_on = 1; //for automatically go on titration page
    //     Serial3.println("protein");
    //      Serial3.println(factor);
    //    Serial3.println(weight);
    //    Serial3.println(burtte);
    //    Serial3.println(norma);
  }
}


//------------------------------Read the input variables from display-------------------//
void Nclass :: save_preset()
{
  uint8_t vals[6] = {0};  //---------Take local variable array to store data received from display
  if (Nextion.available() > 2)
  {
    for (int i = 0 ; i <= 5 ; i++) //-----for loop from 0-5
    {
      vals[i] = Nextion.read();//-------Read data received from display
    }
  }
  //---Transfer data received to the global variables used in code for process
  dose_alkali = vals[0];
  dose_acid = vals[1];
  dilu_water = vals[2];
  steam_power = vals[3];
  wait_time = vals[4];
  dosing_time = vals[5];
}

//----------------------------Read date and time from RTC and display on screen-------------------//
void Nclass :: rtc_check()
{
  DateTime now = rtc.now();//-----take real time time and date
  int dayy = now.day() ; //---------read day value
  int monthh = now.month();//-----read month value
  int yeart = now.year();//-------read year value
  int hourr = now.hour();//-------read hour value
  int minutte = now.minute();//---read minute value
  //  int seccond = now.second();
  Nextion.print("t20.txt=\"" + String(hourr) + ":" + String(Proc.number2Digit(minutte)) + "\""); //-----display time on display. number2Digit is to convert
  Nex_disp.NextionEndCommand();                                                                //-----single digit number to double digit
  if (dayy != previous_day || curr_page != Previous_page) //-----if day changes or screen changes then enter
  {
    Nextion.print("t21.txt=\"" + String(dayy) + "/" + String(monthh) + "/" + String(yeart) +  "\"");//----display date on display.Convert interger to string to send data to display
    Nex_disp.NextionEndCommand();   //----communication end command
    previous_day = dayy;//----------------update current date into variable
  }

}

//---------------------------------Save the date and time setted by user-------------------//
void Nclass :: save_date_time()
{
  /*
     This function will be executed after user clicks on the SAVE button in
     'SET DATE AND TIME' in setting for date and time update
  */
  int valss[4] = {0}; //---------Take local variable array to store data received from display
  if (Nextion.available() > 4)
  {
    for (int i = 0; i <= 3; i++)
    {
      valss[i] = Nextion.read();
    }
    byte val1 = Nextion.read();  //---val1 and val2 for reading year data from display as it has 2 bytes of size
    byte val2 = Nextion.read();  //---read one byte at a time
    while (Nextion.available() > 0) //----if data received even after reading above values then eneter
    {
      char waste = Nextion.read();//----reject or flush the data because its not useful
    }
    yearr = val2; //-----------------transfer the data to the permanent variable one byte at a time
    yearr = yearr << 8 | val1;//---left shift by 8 positions and bitwise OR the other data to fully transfer the data received in one variable
    dayy = valss[0];
    monthh = valss[1];
    //    yearr = valss[2];
    hourr = valss[2];
    minutee = valss[3];
    save = 1;//----------Set variable to 1 to enable saving or setting the updated date and time
  }
  else
  {
    save = 0;
  }
}

//-----------------------Date and time user update loop------------------------------------//
void Nclass :: set_date_time_rtc(int yearr, int monthh, int dayy, int hourr, int minutee)
{
  rtc.adjust(DateTime(yearr, monthh, dayy, hourr, minutee)); //------pass the date and time variables to set or update parameter given by user
}

Nclass Nex_disp = Nclass();
