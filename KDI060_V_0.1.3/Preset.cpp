#include "Arduino.h"
#include "Ext_Var.h"

uint8_t up_dwn = 0;
uint8_t preset_disp = 0;
uint8_t preset_disp1 = 0;
int preset_stg = 0;
uint8_t selected_cal = 0;
//uint8_t fav = 0;

//--------------user defined presets----------//
int alkali_user[10] = {};
int acid_user[10] = {};
int water_user[10] = {};
int steam_power_user[10] = {};
int wait_time_user[10] = {};
int distill_time_user[10] = {};
//////////////////////////////////////////////

String pre_menu[8]   =   {"USER DEFINED", " ",  " ", "  ", "  ", "  ", "  ", "  "};
//String pre_menu[1] = {"USER DEFINED" }; //, "FOOD","DAIRY","FEED","FERTILIZER","SOIL","EFFLUENTS","PHARMA"};
String user_menu[10] = {"User 1","User 2","User 3","User 4","User 5","User 6","User 7","User 8","User 9","User 10"};
//String food_menu[2] = {"PASTA","SALAMI"}; //,"MEAT","FISH","EGG","COOKIES","PAPAD","Saviory Snacks","RAW/Prepared Food"};
//String dairy_menu[2] = {"Liquid Milk","Cheese Powder"}; //,"Skimmed Milk Powder","Casein Protien","Whey Protein","Non Protien Nitrogen","Milk Powder Concencrate"};
//String feed_menu[2] = {"Chicken Feed","Fish Feed"} ;//,"Cattle Feed","Pet Animal Feed","High Silica Feed","High Oil Feed"};
//String ferti_menu[2] = {"Available Nitrogen","Total Nitrogen"}; //,"Nitrate Nitrogen" }; //," "," "," "};
//String soil_menu[2] = {"Available Nitrogen","Total Nitrogen" } ;//, "" , "" , "" , ""};
////    String efflu_menu[3] = {"    AVAILABLE NITROGEN","    TOTAL NITROGEN","    NITRATE NITROGEN"};
//String pharma_menu[2] = {"VACCINES","ANTIBODIES"}; //,"Raw Material","Finish Products","EXCIPIENTS","FILTERS","BINDERS"};





//String pre_menu_fav[8] = {"","user_fav" , "food_fav" , "dairy_fav" , "feed_fav" , "ferti_fav" , "soil_fav" , "efflu_fav" , "pharma_fav"};
/*
uint8_t user_fav[10] = {0};
uint8_t food_fav[9] = {0};
uint8_t dairy_fav[7] = {0};
uint8_t feed_fav[6] = {0};
uint8_t ferti_fav[3] = {0};
uint8_t soil_fav[2] = {0};
uint8_t efflu_fav[3] = {0};
uint8_t pharma_fav[7] = {0};
*/

uint8_t user_fav[10]  = {0};
//uint8_t food_fav[2]   = {0};
//uint8_t dairy_fav[2]  = {0};
//uint8_t feed_fav[2]   = {0};
//uint8_t ferti_fav[2]  = {0};
//uint8_t soil_fav[2]   = {0};
//uint8_t efflu_fav[2]  = {0};
//uint8_t pharma_fav[2] = {0};

uint8_t main_fav[6] = {0,0,0,0,0,0};
uint8_t sub_fav[6]  = {0,0,0,0,0,0};
uint8_t sav_count = 0;

Bclass::Bclass()
{}

void Bclass :: SETUP()
{
  
}


//Note :- User cannot change and save the pre-defined presets(the changes made in the values will remain only for the particular/one cycle).
//        The User defined presets can be changed and saved even after power off.

void Bclass :: preset_selc()
{  
  switch(preset_stg)
  {
    /*Preset menu structure contains 3 major steps or section
     * 1) Preset main menu -> after clicking on the preset option on Home screen user will come to this main menu page i.e -> page 14
     *    This main menu contains the sample type or the sample category options to be scrolled through and select.
     * 2) Preset sub menu -> after clicking on the certain type or category of sample on preset main menu user will come to preset sub menu.
     *    This contains the different no. of samples in the selected category. In this user can scroll through and select any one of them to perform 
     *    the distillation process. User can also select the sample as fovoriutes by clicking on the checkbox present at the left side of the sample tab.   
     * 3) Preset edit screen -> This screen is same as that of user input where user will see the presetted value of the sample on the display. He can  
     *    proceed with the distillation process using the same value. The value can be edited, but the 'user defined' preset values can be saved and the other 
     *    preset values edited will remain for that particular process only. If user wants to set its own SOP for distillation process then it can edit 
     *    and save it in 'user defined presets'.
     *    preset_stg variable is used to keep track of the steps user has gone inside the preset menu.
     *    preset_stg = 0 get out from the preset and go to the page 1 i.e. Home screen
     *    preset_stg = 1 means the user is in the main menu or sub menu of presets
     *    preset_stg = 2 means the user is in the edit and run screen of presets.
     *    fav variable is used for different favourites modes and function perform.
     *    fav = 0 means read favourites from eeprom to display on the screen in form of check box while in preset or display samples 
     *          selected as favourites in favourites tab in Home screen.
     *    fav = 1 means display normal preset samples on the screen where user can scroll through and select if needed.
     *    fav = 2 means this indicates that a check box is clicked this is set to 2 in checkbox_check loop on Nex_disp.cpp tab
     *    fav = 3 means that the user is in the favourites tab and display the favourites sample option selected by user on the screen.
     */
    
    case 0:
      curr_page = 1;
      Nextion.print("page 1");//---------------Go to page 1 i.e. Home screen
      Nex_disp.NextionEndCommand();
    break;
      
    case 1:
       if(fav == 0)  //fav = 0 -> fav eeprom read , fav = 1 -> preset function execute , fav = 2 -> Checkbox pressed indication , fav = 3 -> Fav disp function
       {
        //------------read favourites save from eeprom and set fav to 1
        favorates_eeprom_read();
        fav = 1;//------------------set variable to 1
       }
       if(fav == 1)
       {
        //----------------------display the samples list on the screen
         init_preset();
       }
       if(preset_disp >= 1 && fav == 2)//-----favourates checkbox save
       {
        /*
         * When the check box is clicked then it will execute this loop
         */
         favoraites_set();//-----function to set the checkbox when pressed
         fav = 1;//--------------after execution set fav variable to 1 again
       }
       if(fav == 3)//------------if fav = 3 that means favourites tab is selected by user
       {
        /*
         * fav = 3 is updated in the button_check loop in the Nex_disp.cpp tab 
         * when the button 'Favourites' b2 is clicked by user when on page 1 i.e.home screen
         */
         favorates_disp();//------display the samples set by user as favourites
         /*
          * After displaying the favourites to screen wait for the user input.
          * User can do 2 actions on this screen.
          * 1) Select or click on any sample displayed on the screen. When user clicks on the sample tab then the preset sample selected value
          * is displayed i.e. it will go to user input screen. This is done in button_chek loop in Nex_disp.cpp tab when display is on page 14 and fav variable is 3.
          * 2) Click on 'BACK' button togo back to Home screen i.e. page 1
          */
       }
    break;
    
    case 2:
    //------------display values of the seleced sample of presets
    //------------in this values are displayed on user input page i.e. page 2
    //------------After displaying values wait for user input.
    //------------User can performe 3 actions in on this page.
    //------------1) Run the process with the values or parameters displayed on screen by clicking on 'START' button(b0).
    //------------2) In case of user defined preset it can edit the values of preset and save it using 'SAVE PRESET' button(b1).
    //------------3) User can go back to preset sample list display by clicking on 'BACK' button (b2).
       init_preset();
//      disp_vals();
    break;
    
    case 3://---------Save the values of user defined preset.
    /*
     * preset_stg value is updated to 3 when user clicks on 'SAVE PRESET' button on user input screen when any preset sample is selected.
     * Only user defined smples values can be edited and saved.
     */
      init_preset();
    break;
    
    case 4:                   //Exit to page 1 (Home Page)
      preset_disp = 0;
      preset_stg = 0;

      /*
//      sav_count = 0;
//      if(fav != 3)
//      {
//        for(int i=0;i<=9;i++)
//        {
//          if(user_fav[i] == 1 && sav_count <=5)
//          {
//            main_fav[sav_count] = 1;
//            sub_fav[sav_count] = i;
//            sav_count++;
//          }
//          if(food_fav[i] == 1 && i<=8 && sav_count <= 5)
//          {
//            main_fav[sav_count] = 2;
//            sub_fav[sav_count] = i;
//            sav_count++;
//          }
//          if(dairy_fav[i] == 1 && i<=6 && sav_count <= 5)
//          {
//            main_fav[sav_count] = 3;
//            sub_fav[sav_count] = i;
//            sav_count++;
//          }
//          if(feed_fav[i] == 1 && i<=5 && sav_count <= 5)
//          {
//            main_fav[sav_count] = 4;
//            sub_fav[sav_count] = i;
//            sav_count++;
//          }
//          if(ferti_fav[i] == 1 && i<=2 && sav_count <= 5)
//          {
//            main_fav[sav_count] = 5;
//            sub_fav[sav_count] = i;
//            sav_count++;
//          }
//          if(soil_fav[i] == 1 && i<=1 && sav_count <= 5)
//          {
//            main_fav[sav_count] = 6;
//            sub_fav[sav_count] = i;
//            sav_count++;
//          }
//          if(efflu_fav[i] == 1 && i<=2 && sav_count <= 5)
//          {
//            main_fav[sav_count] = 7;
//            sub_fav[sav_count] = i;
//            sav_count++;
//          }
//          if(pharma_fav[i] == 1 && i<=6 && sav_count <= 5)
//          {
//            main_fav[sav_count] = 8;
//            sub_fav[sav_count] = i;
//            sav_count++;
//          }
//        }
//        if(sav_count < 6)
//        {
//          int remain = 6 - sav_count;
//          for(int i=remain; i <= 5 ; i++)
//          {
//            main_fav[sav_count] = 0;
//            sub_fav[sav_count] = 0;
//          }
//        }
//        for(int i=151;i<=156;i++)
//        {
//          EEPROM.write(i,main_fav[i-151]);
//          EEPROM.write(i+6,sub_fav[i-151]);
//        }
//        EEPROM.write(164,checkbox_count);
//      }
//      sav_count = 0;

*/

      fav = 0;
      Nextion.print("page 1");//-----------go to page 1
      Nex_disp.NextionEndCommand();
      curr_page = 1;//--------------------update page variable
    break;
  }
}

//--------------------------Save favourites selected by user-----------------//
void Bclass :: fav_save()
{
  /*
   * Whenever the favourites check box is clicked by user then this loop is executed to update the latest status of the favourites.
   * save_count variable is used to kkep count of no. of fvaourites saved or selected
   * The loop will be executed only when in preset tab.
   */
//  preset_disp = 0;
//      preset_stg = 0;
      sav_count = 0;//----set the variable to 0
      if(fav != 3)//-------------------------------------enter only when in preset
      {
        for(int i=0;i<=9;i++)//-------------------for loop for value 0 to 9
        {
          /*
           * As there are maximum of 10 samples in any category hence kept for loop from 0 - 9 
           * We have to check status of each and every sample in every category and save to eeprom if its set as favourites
           */
          if(user_fav[i] == 1 && sav_count <=5)//-----if count less than 5 then enter
          /*
           * Eg -> User Defined 3 was set as favourites by user then,
           * user_fav[2] will be equal to 1, hence the we will get inside this loop and set the main_fav[0] = 1
           * and sub_fav[0] = 2; This will indicate when we read to display this in favourites tab then we will read this as,
           * 2nd sample (i.e. User defined 3) of 1st main category i.e. 'User defined' is setted as favourites.
           */
          {
            main_fav[sav_count] = 1;
            sub_fav[sav_count] = i;
            sav_count++;//----------------increament the variable
          }

/*          
//          if(food_fav[i] == 1 && i<=1 && sav_count <= 5)//--------------check for samples in food category
//          {
//          /*food category has maximum of 9 sub samples hence this loop will execute only when i <= 8 i.e 0 to 8
//           * Eg -> COOKIES (5th sample of food category) was set as favourites by user then,
//           * food_fav[5] will be equal to 1, hence the we will get inside this loop and set the main_fav[0] = 2
//           * and sub_fav[0] = 5; This will indicate when we read to display this in favourites tab then we will read this as,
//           * 5th sample (i.e. Coockies) of 2nd main category i.e. 'Food' is setted as favourites.
//           */
/*
//            main_fav[sav_count] = 2;
//            sub_fav[sav_count] = i;
//            sav_count++;
//          }
//          if(dairy_fav[i] == 1 && i<=1 && sav_count <= 5)//--------------check for samples in dairy category
//          {
//            //dairy category has maximum of 7 sub samples hence this loop will execute only when i <= 6 i.e 0 to 6
//            main_fav[sav_count] = 3;
//            sub_fav[sav_count] = i;
//            sav_count++;
//          }
//          if(feed_fav[i] == 1 && i<=1 && sav_count <= 5)//--------------check for samples in feed category
//          {
//            //feed category has maximum of 6 sub samples hence this loop will execute only when i <= 5 i.e 0 to 5
//            main_fav[sav_count] = 4;
//            sub_fav[sav_count] = i;
//            sav_count++;
//          }
//          if(ferti_fav[i] == 1 && i<=2 && sav_count <= 5)//--------------check for samples in fertilizer category
//          {
//            //fertilizer category has maximum of 3 sub samples hence this loop will execute only when i <= 2 i.e 0 to 2
//            main_fav[sav_count] = 5;
//            sub_fav[sav_count] = i;
//            sav_count++;
//          }
//          if(soil_fav[i] == 1 && i<=1 && sav_count <= 5)//--------------check for samples in soil category
//          {
//            //soil category has maximum of 2 sub samples hence this loop will execute only when i <= 1 i.e 0 to 1
//            main_fav[sav_count] = 6;
//            sub_fav[sav_count] = i;
//            sav_count++;
//          }
//          if(efflu_fav[i] == 1 && i<=1 && sav_count <= 5)//--------------check for samples in effluents category
//          {
//            //effluents category has maximum of 3 sub samples hence this loop will execute only when i <= 2 i.e 0 to 2
//            main_fav[sav_count] = 7;
//            sub_fav[sav_count] = i;
//            sav_count++;
//          }
//          if(pharma_fav[i] == 1 && i<=1 && sav_count <= 5)//--------------check for samples in pharma category
//          {
//            //pharma category has maximum of 7 sub samples hence this loop will execute only when i <= 6 i.e 0 to 6
//            main_fav[sav_count] = 8;
//            sub_fav[sav_count] = i;
//            sav_count++;
//          }*/

          
        }
        if(sav_count < 6)//--------------------if sav_count is less than 6 then set remaining slots in array as 0
        {
          int remain = 6 - sav_count;
          for(int i=remain; i <= 5 ; i++)
          {
            main_fav[sav_count] = 0;
            sub_fav[sav_count] = 0;
          }
        }
        for(int i=151;i<=156;i++)//---------------Save the favourites in EEPROM
        {
          EEPROM.write(i,main_fav[i-151]);//-----save main menu values from address location 151 to 156
          EEPROM.write(i+6,sub_fav[i-151]);//-----save sub menu values from address location 156 to 161
        }
        EEPROM.write(164,checkbox_count);//-------save total count of favourites
      }
      sav_count = 0;
}

void Bclass :: init_preset()
{
//    String pre_menu[8] = {"USER DEFINED" , "FOOD","DAIRY","FEED","FERTILIZER","SOIL","EFFLUENTS","PHARMA"};
//    String user_menu[10] = {"User 1","User 2","User 3","User 4","User 5","User 6","User 7","User 8","User 9","User 10"};
//    String food_menu[9] = {"PASTA","SALAMI","MEAT","FISH","EGG","COOKIES","PAPAD","Saviory Snacks","RAW/Prepared Food"};
//    String dairy_menu[7] = {"Liquid Milk","Cheese Powder","Skimmed Milk Powder","Casein Protien","Whey Protein","Non Protien Nitrogen","Milk Powder Concencrate"};
//    String feed_menu[6] = {"Chicken Feed","Fish Feed","Cattle Feed","Pet Animal Feed","High Silica Feed","High Oil Feed"};
//    String ferti_menu[3] = {"Available Nitrogen","Total Nitrogen","Nitrate Nitrogen"};
//    String soil_menu[2] = {"Available Nitrogen","Total Nitrogen"};
////    String efflu_menu[3] = {"    AVAILABLE NITROGEN","    TOTAL NITROGEN","    NITRATE NITROGEN"};
//    String pharma_menu[7] = {"VACCINES","ANTIBODIES","Raw Material","Finish Products","EXCIPIENTS","FILTERS","BINDERS"};

    
    ///////////////////////Main menu display & Sub_menu display/////////////////
    if(preset_stg == 1)
    {  
      /*
       * preset_disp variable is used to store the data of the main menu user is into.
       * Eg - if preset_disp = 2 then that means the user has selected 'FOOD' category and is into the sub menu of the same. 
       * if preset_disp = 0 then the user is on the preset main menu.
       * up_dwn variable is used to keep track of menu scroll. The variable is changed when scrol uo and down button us clicked by user in
       * Check_button_press loop in Nex_disp.cpp tab.
       */
      if(exe == 0)//--------------execute once
      {
        uint8_t i =0;
        uint8_t high_cnt[2] = {2,4 };//,0,0,0,0,0,0,1};//---for up down max count(in this array all the max value of scroll is stored)
        if(up_dwn >= high_cnt[preset_disp])//-----if up_dwn variable is greater than or equal to max value then enter
        {
          up_dwn = high_cnt[preset_disp];//-----if greater than max value then transfer the max value to variable
        }
        //When there is the option to scrol down the menu then the down button is shown in orange color .
        //When there is the no option to scrol down the menu then the down button is shown in yellow color which indicates user cannot scroll down more.
        if(up_dwn != 0 && up_dwn < high_cnt[preset_disp])//---when up_dwn variable not min and not to its max value then enter
        {
          Nextion.print("b8.pic=23");  //down arrow orange
          Nex_disp.NextionEndCommand();
          Nextion.print("b8.pic2=23");
          Nex_disp.NextionEndCommand();
          Nextion.print("b7.pic=21");  //up arrow orange
          Nex_disp.NextionEndCommand();
          Nextion.print("b7.pic2=21");
          Nex_disp.NextionEndCommand();
        }    
        else if(up_dwn < high_cnt[preset_disp])//---------if up_dwn variable value is less than max value then enter
        {
          Nextion.print("b8.pic=23");  //down arrow yellow
          Nex_disp.NextionEndCommand();
          Nextion.print("b8.pic2=23");
          Nex_disp.NextionEndCommand();
          Nextion.print("b7.pic=20");  //up arrow orginal/white
          Nex_disp.NextionEndCommand();
          Nextion.print("b7.pic2=20");
          Nex_disp.NextionEndCommand();
        }
        else if(up_dwn == high_cnt[preset_disp] && up_dwn != 0)//---------if up_dwn variable value is equal to max value and the value is not zero then enter
        {
          Nextion.print("b7.pic=21");  //up arrow orange
          Nex_disp.NextionEndCommand();
          Nextion.print("b7.pic2=21");
          Nex_disp.NextionEndCommand();    
          Nextion.print("b8.pic=22");  //down arrow orginal/white
          Nex_disp.NextionEndCommand();
          Nextion.print("b8.pic2=22");
          Nex_disp.NextionEndCommand();    
        }
        else if(up_dwn == 0 && up_dwn == high_cnt[preset_disp])//-------if up_dwn variable is equal to max value and up_dwn is equal to zero then enter
        {
          Nextion.print("b7.pic=20");  //up arrow orginal/white
          Nex_disp.NextionEndCommand();
          Nextion.print("b7.pic2=20");
          Nex_disp.NextionEndCommand();
          Nextion.print("b8.pic=22");  //down arrow orginal/white
          Nex_disp.NextionEndCommand();
          Nextion.print("b8.pic2=22");
          Nex_disp.NextionEndCommand();
        }
        if(printt == 0)//--------------execute this loop once
        {
          if(preset_disp >= 1) //for sub menu(if preset category is selected)
          {

            for(int j=0;j<=5;j++)//------for loop for value 0 to 5
            {
              Nextion.print("vis b");
              Nextion.print(j);
              Nextion.print(",1");            
            Nex_disp.NextionEndCommand(); 
           }

            
             Nextion.print("t0.txt=\"");
             Nextion.print("Home > Presets > " + pre_menu[preset_disp - 1] + "\"");//----------display the path/location user is in
             //Eg if preset_disp is 2 i.e user has selected 'FOOD' category preset, hence pre_menu[2-1] = 'FOOD' so display 'Home > Preset > FOOD'
             Nex_disp.NextionEndCommand();
          }      
          else if(preset_disp == 0) //main menu(if on preset main menu)
          {
            Nextion.print("t0.txt=\"Home > Presets \"");//------display 'Home > Presets' for path/location to user
            Nex_disp.NextionEndCommand();
            for(int j=0;j<=5;j++)//------for loop for value 0 to 5
            {
              /*
               * Hide the check box when on preset main menu.
               */
              Nextion.print("vis c");
              Nextion.print(j);
              Nextion.print(",0");
              Nex_disp.NextionEndCommand();
            }
            
             for(int j=0;j<=5;j++)//------for loop for value 0 to 5
            {
              if(j==0)
              {
                Nextion.print("vis b");
                Nextion.print(j);
                Nextion.print(",1");
  //              Nex_disp.NextionEndCommand();
              }
              else
              {
                Nextion.print("vis b");
                Nextion.print(j);
                Nextion.print(",0");
              }
              Nex_disp.NextionEndCommand(); 
           }
            
//             for(int j=0;j<=5;j++)//------for loop for value 0 to 5
//            {
//              /*
//               * Hide the check box when on preset main menu.
//               */
//              Nextion.print("tsw b");
//              Nextion.print(j);
//              Nextion.print(",0");
//              Nex_disp.NextionEndCommand();
//            }
          }
          //////to display the check box according to the no. preset available in the particaular menu 
          if(preset_disp != 0) //(preset_disp !=5 && preset_disp !=7 && preset_disp !=6 && preset_disp != 0)
          {
            /*
             * If below preset category is selected then unhide all the checkbox for favourites selection
             * "USER DEFINED" , "FOOD","DAIRY","FEED","Pharma"
             */
            for(int j=0;j<=5;j++)
            {
              Nextion.print("vis c");
              Nextion.print(j);
              Nextion.print(",1");
              Nex_disp.NextionEndCommand();
            }
          }
          

          /*
//          else if (preset_disp == 0)
//          {
//            for(int j=0;j<=5;j++)
//            {
//              Nextion.print("vis c");
//              Nextion.print(j);
//              Nextion.print(",0");
//              Nex_disp.NextionEndCommand();
//            }
//          }
//          else if(preset_disp == 5 || preset_disp == 7)//--Fertilizer and effulients
//          {
//            Nextion.print("vis c0,1");
//            Nex_disp.NextionEndCommand();
//            Nextion.print("vis c1,1");
//            Nex_disp.NextionEndCommand();
//            Nextion.print("vis c2,1");
//            Nex_disp.NextionEndCommand();
//            Nextion.print("vis c3,0");
//            Nex_disp.NextionEndCommand();
//            Nextion.print("vis c4,0");
//            Nex_disp.NextionEndCommand();
//            Nextion.print("vis c5,0");
//            Nex_disp.NextionEndCommand();
//          }
//          else if(preset_disp == 6)//----- if Soil sample is seleceted then enter
//          {
//            Nextion.print("vis c0,1");
//            Nex_disp.NextionEndCommand();
//            Nextion.print("vis c1,1");
//            Nex_disp.NextionEndCommand();   
//            Nextion.print("vis c2,0");
//            Nex_disp.NextionEndCommand();
//            Nextion.print("vis c3,0");
//            Nex_disp.NextionEndCommand();
//            Nextion.print("vis c4,0");
//            Nex_disp.NextionEndCommand();
//            Nextion.print("vis c5,0");
//            Nex_disp.NextionEndCommand();       
//          }
*/
          printt = 1;
        }
        /////////////////////////////////////////////////////////////////////////////////////////////////

        if(preset_disp ==0)
        {
           for(i=0;i<=5;i++)
           {
//            if(i==0)
//            {
            Nextion.print("b");//---b for button
            Nextion.print(i);//-----button id
            Nextion.print(".txt=\"");//-----command for txt display
            Nextion.print("    " + pre_menu[i+up_dwn] + " \"");//------display text message
//            }
//            else
//            {
//              Nextion.print("tsw b");
//              Nextion.print(i);
//              Nextion.print(",0");
//            }
            Nex_disp.NextionEndCommand(); 
           }
           
        }
        else if(preset_disp ==1)
        {
        
          for(i=0;i<=5;i++)
          {
            /*
             * Display text on the buttons tabs in preset as per the main menu or sub menu seleced
             * preset_disp = 0  i.e. main menu
             * preset_disp >= 1 i.e. sub menu           */
           
              
            Nextion.print("b");//---b for button
            Nextion.print(i);//-----button id
            Nextion.print(".txt=\"");//-----command for txt display
//            switch(preset_disp)
//            {
//              case 0://-------------------------------------------------------------Preset Main Menu 
//                 Nextion.print("    " + pre_menu[i+up_dwn] + " \"");//------display text message
//                 Nex_disp.NextionEndCommand();
//              break;
//              case 1://--------------------------------------------------------------User Defined 


                Nextion.print("    " + user_menu[i+up_dwn] + " \"");      
                Nex_disp.NextionEndCommand();   
                //----if user_fav[]= 1 then set check box as 1 else set it as zero
                user_fav[i+up_dwn] == 1 ? set_checkbox(i,1): set_checkbox(i,0); //------check box status of that particular sample display
                
                
//              break;
              /*
  //            case 2://--------------------------------------------------------------Food 
  //              
  //              Nextion.print("    " + food_menu[i+up_dwn] + " \"");
  //              Nex_disp.NextionEndCommand();
  //              food_fav[i+up_dwn] == 1 ? set_checkbox(i,1): set_checkbox(i,0);//------check box status of that particular sample display
  //            break;
  //            case 3://----------------------------------------------------------------Dairy
  //               
  //               Nextion.print("    " + dairy_menu[i+up_dwn] + " \"");
  //               Nex_disp.NextionEndCommand();
  //               dairy_fav[i+up_dwn] == 1 ? set_checkbox(i,1): set_checkbox(i,0);//------check box status of that particular sample display
  //            break;
  //            case 4://--------------------------------------------------------------Feed   
  //                   
  //               Nextion.print("    " + feed_menu[i+up_dwn] + " \"");
  //               Nex_disp.NextionEndCommand();
  //               feed_fav[i+up_dwn] == 1 ? set_checkbox(i,1): set_checkbox(i,0);//------check box status of that particular sample display
  //            break;
  //            case 5://--------------------------------------------------------------Fertilizer      
  //                 
  //               Nextion.print("    " + ferti_menu[i+up_dwn] + " \"");
  //               Nex_disp.NextionEndCommand();
  //               ferti_fav[i+up_dwn] == 1 ? set_checkbox(i,1): set_checkbox(i,0);//------check box status of that particular sample display
  //            break;
  //            case 6://--------------------------------------------------------------Soil
  //                  
  //               Nextion.print("    " + soil_menu[i+up_dwn] + " \"");
  //               Nex_disp.NextionEndCommand();
  //               soil_fav[i+up_dwn] == 1 ? set_checkbox(i,1): set_checkbox(i,0);//------check box status of that particular sample display
  //            break;
  //            case 7://--------------------------------------------------------------Effluents        
  //               
  //               Nextion.print("    " + ferti_menu[i+up_dwn] + " \"");
  //               Nex_disp.NextionEndCommand();
  //               efflu_fav[i+up_dwn] == 1 ? set_checkbox(i,1): set_checkbox(i,0);//------check box status of that particular sample display
  //            break;           
  //            case 8://--------------------------------------------------------------Pharma  
  //                    
  //               Nextion.print("    " + pharma_menu[i+up_dwn] + " \"");
  //               Nex_disp.NextionEndCommand();
  //               pharma_fav[i+up_dwn] == 1 ? set_checkbox(i,1): set_checkbox(i,0); //------check box status of that particular sample display
  //            break;                
  */             
//            }
  //          Nex_disp.NextionEndCommand();
          }
        }
          exe = 1;
        }
    }
    ////////////////////////////////preset value display on user input screen//////////////////////////////////
    else if(preset_stg == 2)
    {
      /*
       * When preset_stg = 2 then this means user has selected a particular sample from sub menu 
       * and now it can edit or run the sample depebding on requirement
       */
      if(exe == 0)//---------execute loop once
      {
        Nextion.print("page 2");//-----------go to page 2
        Nex_disp.NextionEndCommand();
        if(fav != 3)//-------------------if not in favourites then enter
        {
          switch(preset_disp)//--------switch according to the sample category selected by user
          {
            /*
             * This loop is to print the path/location user is in on the screen depending on the sample seleced by user
             */
            case 0:
               
            break;
            case 1://-------------------------------------------------------------------------User Defined
              Nextion.print("t0.txt=\"");
              Nextion.print("Presets > User Defined > " + user_menu[preset_disp1] + "\"");            
            break;
//            case 2://-------------------------------------------------------------------------FOOD
//              Nextion.print("t0.txt=\"");
//              Nextion.print("Presets > FOOD > " + food_menu[preset_disp1] + "\"");
//            break;
//            case 3://-------------------------------------------------------------------------DAIRY
//              Nextion.print("t0.txt=\"");
//              Nextion.print("Presets > DAIRY > " + dairy_menu[preset_disp1] + "\"");             
//            break;
//            case 4://-------------------------------------------------------------------------FEED
//               Nextion.print("t0.txt=\"");
//               Nextion.print("Presets > FEED > " + feed_menu[preset_disp1] + "\"");
//            break;
//            case 5://-------------------------------------------------------------------------FERTILIZER
//               Nextion.print("t0.txt=\"");
//               Nextion.print("Presets > FERTILIZER > " + ferti_menu[preset_disp1] + "\"");
//            break;
//            case 6://-------------------------------------------------------------------------SOIL
//               Nextion.print("t0.txt=\"");
//               Nextion.print("Presets > SOIL > " + soil_menu[preset_disp1] + "\"");
//            break;
//            case 7://-------------------------------------------------------------------------EFFLUENTS
//               Nextion.print("t0.txt=\"");
//               Nextion.print("Presets > EFFLUENTS > " + ferti_menu[preset_disp1] + "\"");
//            break;           
//            case 8://-------------------------------------------------------------------------PHARMA
//               Nextion.print("t0.txt=\"");
//               Nextion.print("Presets > PHARMA > " + pharma_menu[preset_disp1] + "\"");
//            break;                             
          }        
          Nex_disp.NextionEndCommand();
        }
        else if(fav == 3)//-------------------------------if in favourites then enter
        {
          Nextion.print("t0.txt=\"Home > Favourites");
          Nex_disp.NextionEndCommand();
        }
        //pass preset_disp i.e. Preset main menu category selected and preset_disp1 i.e. Preset sub sample selected by user.
        disp_vals(preset_disp,preset_disp1);          //display preset values on the screen
        exe = 1;//--------------------set variable to 1
        curr_page = 2;//--------------update page variable
      }
    }
    ///////////////////////////////Saving user defined presets///////////////////////////////
    else if(preset_stg == 3)                        //save user defined preset values
    {
//      uint8_t vals[6] = {0};
//      if(Nextion.available() > 2)
//      {
//        for(int i = 0 ; i <= 5 ; i++)
//        {
//          vals[i] = Nextion.read();
//        }
//      }
//      dose_alkali = vals[0];
//      dose_acid = vals[1];
//      dilu_water = vals[2];
//      steam_power = vals[3];
//      wait_time = vals[4];
//      dosing_time = vals[5];
/*
 * address loaction :- 11-20 - alkali data storage
 * 21-30 -> acid data
 * 31-40 -> distilled water data
 * 41-50 -> steam power data
 * 51-60 -> wait time data
 * 61-70 -> Steam dosing time data
 */
     
      EEPROM.write(preset_disp1+11 , dose_alkali);//---save the values to eeprom
      EEPROM.write(preset_disp1+21 , dose_acid);
      EEPROM.write(preset_disp1+31 , dilu_water);
      EEPROM.write(preset_disp1+41 , steam_power);
      EEPROM.write(preset_disp1+51 , wait_time);
      EEPROM.write(preset_disp1+61 , dosing_time);

      Nextion.print("b1.txt=\"Saved\"");//--------print 'Saved' on display on b1
      Nex_disp.NextionEndCommand();
      preset_stg = 2;//--------------------------set preset_stg again to 2
      exe = 0;
    }
}

//void Bclass :: preset_tab_vis(uint8_t num)
//{
//  for
//}

void Bclass :: disp_vals(uint8_t preset_disp, uint8_t preset_disp1)
{
  //////////////////////////////Display Pre defined Preset values//////////////////////////////////
//  if(preset_disp >= 2)
//  {
//    /*
//     * If sample category other than User defined is seleced then execute this loop
//     */
//    if(exe == 0)//---------execute once
//    {
      
      /*
       * All the presetted values of the presets are declared in this loop 
       */
       
     /*
                      //---------Food-------------||--------Dairy-------||-----Feed--------||Fretilizr|| Soil||--Efflu-||------Pharma------||  
    int alkali_pre[40]={60,60,60,60,50,50,50,50,60, 60,40,40,40,60,50,60, 60,60,60,60,60,60, 50,50,00,  50,50, 50,50,50, 40,40,40,40,40,40,40};
    int acid_pre[40]=  {25,25,25,25,25,25,25,25,25, 25,25,25,25,25,25,25, 25,25,25,25,25,25, 25,25,25,  25,25, 25,25,25, 25,25,25,25,25,25,25};
    int water_pre[40]= {20,20,20,20,20,20,20,20,20, 20,20,20,20,20,20,20, 20,20,20,20,20,20, 20,20,20,  20,20, 20,20,20, 20,20,20,20,20,20,20,20};
    int steam_power_pre[40]={100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100};
    int wait_time_pre[40]={0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
    int distill_time_pre[40]={7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7};
    int i = 0;    
    */
    

         //---------Food-------------||--------Dairy-------||-----Feed--------||Fretilizr|| Soil||--Efflu-||------Pharma------||  
         
//    int alkali_pre[14]={60,60,           60,40,                 60,60,        50,50,       50,50,       50,50,       40,40,};
//    int acid_pre[14]=  {25,25,25,25,25,25,25,25,25, 25,25,25,25,25};
//    int water_pre[14]= {20,20,20,20,20,20,20,20,20, 20,20,20,20,20};
//    int steam_power_pre[14]={100,100,100,100,100,100,100,100,100,100,100,100,100,100};
//    int wait_time_pre[14]   ={0,0,0,0,0,0,0,0,0,0,0,0,0,0};
//    int distill_time_pre[14]={7,7,7,7,7,7,7,7,7,7,7,7,7,7};
//    int i = 0;    
    
//    switch(preset_disp)
//    {
//      case 0:
//        
//      break;
//      case 2://-------------------FOOD
//        i = preset_disp1;    //-------transfer value to local variable 
//      break;
//      case 3://-------------------Dairy
//        i = preset_disp1+9;  //-------transfer value to local variable 
//      break;   
//      case 4://-------------------Feed
//        i = preset_disp1+16; //-------transfer value to local variable 
//      break;
//      case 5://-------------------Fretilizr
//        i = preset_disp1+22;
//      break;
//      case 6://-------------------Soil
//        i = preset_disp1+25;
//      break;
//      case 7://-------------------Efflu
//        i = preset_disp1+27;
//      break;
//      case 8://-------------------Pharma
//        i = preset_disp1+30;
//      break;                     
//    }
    
//    Nextion.print("n0.val=");
//    Nextion.print(String(alkali_pre[i]));//-----------display alkali value on screen
//    Nex_disp.NextionEndCommand();
//    Nextion.print("n1.val=");
//    Nextion.print(String(acid_pre[i]));//-------------display acid value on screen
//    Nex_disp.NextionEndCommand();
//    Nextion.print("n2.val=");
//    Nextion.print(String(water_pre[i]));//------------display water value on screen
//    Nex_disp.NextionEndCommand();
//    Nextion.print("n3.val=");
//    Nextion.print(String(steam_power_pre[i]));//------------display Steam power value on screen
//    Nex_disp.NextionEndCommand();
//    Nextion.print("n4.val=");
//    Nextion.print(String(wait_time_pre[i]));//------------display wait time value on screen
//    Nex_disp.NextionEndCommand();
//    Nextion.print("n5.val=");
//    Nextion.print(String(distill_time_pre[i]));//------------display distillation time value on screen
//    Nex_disp.NextionEndCommand();   
//    exe = 1;//----------------------set variable to 1
//    }
//  }
  ////////////////////////////Display uer defined preset values//////////////////////////
//  else 
  if(preset_disp == 1)//--------if user defined preset category sample is selected
  {
    if(exe == 0)//--------------execute only once
    {
      int val = 0;
      int addr = 0;
      //Read all the values stored on eeprom previously by user in user defined samples
      for(int addr=11;addr<=20;addr++)               //alkali eeprom read
      {
        alkali_user[val] = EEPROM.read(addr);
        val++;
      }
      val = 0;
      for(int addr=21;addr<=30;addr++)               //acid eeprom read
      {
        acid_user[val] = EEPROM.read(addr);
        val++;
      }   
      val = 0;
      for(int addr=31;addr<=40;addr++)               //water eeprom read
      {
        water_user[val] = EEPROM.read(addr);
        val++;
      }
      val = 0;
      for(int addr=41;addr<=50;addr++)               //steam power eeprom read
      {
        steam_power_user[val] = EEPROM.read(addr);
        val++;
      }
      val = 0;
      for(int addr=51;addr<=60;addr++)               //wait time eeprom read
      {
        wait_time_user[val] = EEPROM.read(addr);
        val++;
      }
      val = 0;
      for(int addr=61;addr<=70;addr++)               //process time eeprom read
      {
        distill_time_user[val] = EEPROM.read(addr);
        val++;
      }
      val = 0;                 
      //----------------------------Display the values depending on the sample seleced by user
      Nextion.print("n0.val=");
      Nextion.print(String(alkali_user[preset_disp1]));//-----------display alkali value on screen
      Nex_disp.NextionEndCommand();
      Nextion.print("n1.val=");
      Nextion.print(String(acid_user[preset_disp1]));//-----------display acid_user value on screen
      Nex_disp.NextionEndCommand();
      Nextion.print("n2.val=");
      Nextion.print(String(water_user[preset_disp1]));//-----------display water value on screen
      Nex_disp.NextionEndCommand();
      Nextion.print("n3.val=");
      Nextion.print(String(steam_power_user[preset_disp1]));//-----------display steam_power value on screen
      Nex_disp.NextionEndCommand();
      Nextion.print("n4.val=");
      Nextion.print(String(wait_time_user[preset_disp1]));//-----------display wait_time value on screen
      Nex_disp.NextionEndCommand();
      Nextion.print("n5.val=");
      Nextion.print(String(distill_time_user[preset_disp1]));//-----------display distill_time value on screen
      Nex_disp.NextionEndCommand();  
      exe = 1;  
    }
  }
}

///////////////////////////////////////////Setting Favorates////////////////////////////////////
void Bclass :: favoraites_set()
{
  switch(preset_disp)
  {
    case 1:                  //use defined
      if(user_fav[check_box+up_dwn] == 1)
      {
        user_fav[check_box+up_dwn] = 0;
        checkbox_count --;
      }
      else if(user_fav[check_box+up_dwn] == 0 && checkbox_count < 6)
      {
        user_fav[check_box+up_dwn] = 1;
        checkbox_count ++;
      }
      else if(user_fav[check_box+up_dwn] == 0 && checkbox_count >= 6)
      {
        Nextion.print("c");
        Nextion.print(check_box);
        Nextion.print(".val=0");
        Nex_disp.NextionEndCommand();
      }
    break;

//    case 2:                  //food
//      if(food_fav[check_box+up_dwn] == 1)
//      {
//        food_fav[check_box+up_dwn] = 0;
//        checkbox_count --;
//      }
//      else if(food_fav[check_box+up_dwn] == 0 && checkbox_count < 6)
//      {
//        food_fav[check_box+up_dwn] = 1;
//        checkbox_count ++;
//      }
//      else if(food_fav[check_box+up_dwn] == 0 && checkbox_count >= 6)
//      {
//        Nextion.print("c");
//        Nextion.print(check_box);
//        Nextion.print(".val=0");
//        Nex_disp.NextionEndCommand();
//      }    
//    break;
//
//    case 3:                 //dairy
//      if(dairy_fav[check_box+up_dwn] == 1)
//      {
//        dairy_fav[check_box+up_dwn] = 0;
//        checkbox_count --;
//      }
//      else if(dairy_fav[check_box+up_dwn] == 0 && checkbox_count < 6)
//      {
//        dairy_fav[check_box+up_dwn] = 1;
//        checkbox_count ++;
//      }
//      else if(dairy_fav[check_box+up_dwn] == 0 && checkbox_count >= 6)
//      {
//        Nextion.print("c");
//        Nextion.print(check_box);
//        Nextion.print(".val=0");
//        Nex_disp.NextionEndCommand();
//      }    
//    break;
//
//    case 4:                //feed
//      if(feed_fav[check_box+up_dwn] == 1)
//      {
//        feed_fav[check_box+up_dwn] = 0;
//        checkbox_count --;
//      }
//      else if(feed_fav[check_box+up_dwn] == 0 && checkbox_count < 6)
//      {
//        feed_fav[check_box+up_dwn] = 1;
//        checkbox_count ++;
//      }
//      else if(feed_fav[check_box+up_dwn] == 0 && checkbox_count >= 6)
//      {
//        Nextion.print("c");
//        Nextion.print(check_box);
//        Nextion.print(".val=0");
//        Nex_disp.NextionEndCommand();
//      }    
//    break;
//
//    case 5:                  //fertilizer
//      if(ferti_fav[check_box+up_dwn] == 1)
//      {
//        ferti_fav[check_box+up_dwn] = 0;
//        checkbox_count --;
//      }
//      else if(ferti_fav[check_box+up_dwn] == 0 && checkbox_count < 6)
//      {
//        ferti_fav[check_box+up_dwn] = 1;
//        checkbox_count ++;
//      }
//      else if(ferti_fav[check_box+up_dwn] == 0 && checkbox_count >= 6)
//      {
//        Nextion.print("c");
//        Nextion.print(check_box);
//        Nextion.print(".val=0");
//        Nex_disp.NextionEndCommand();
//      }    
//    break;
//
//    case 6:                 //soil
//      if(soil_fav[check_box+up_dwn] == 1)
//      {
//        soil_fav[check_box+up_dwn] = 0;
//        checkbox_count --;
//      }
//      else if(soil_fav[check_box+up_dwn] == 0 && checkbox_count < 6)
//      {
//        soil_fav[check_box+up_dwn] = 1;
//        checkbox_count ++;
//      }
//      else if(soil_fav[check_box+up_dwn] == 0 && checkbox_count >= 6)
//      {
//        Nextion.print("c");
//        Nextion.print(check_box);
//        Nextion.print(".val=0");
//        Nex_disp.NextionEndCommand();
//      }    
//    break;
//
//    case 7:                //EFFLUENTS
//      if(efflu_fav[check_box+up_dwn] == 1)
//      {
//        efflu_fav[check_box+up_dwn] = 0;
//        checkbox_count --;
//      }
//      else if(efflu_fav[check_box+up_dwn] == 0 && checkbox_count < 6)
//      {
//        efflu_fav[check_box+up_dwn] = 1;
//        checkbox_count ++;
//      }
//      else if(efflu_fav[check_box+up_dwn] == 0 && checkbox_count >= 6)
//      {
//        Nextion.print("c");
//        Nextion.print(check_box);
//        Nextion.print(".val=0");
//        Nex_disp.NextionEndCommand();
//      }    
//    break;
//
//    case 8:                //pharma
//      if(pharma_fav[check_box+up_dwn] == 1)
//      {
//        pharma_fav[check_box+up_dwn] = 0;
//        checkbox_count --;
//      }
//      else if(pharma_fav[check_box+up_dwn] == 0 && checkbox_count < 6)
//      {
//        pharma_fav[check_box+up_dwn] = 1;
//        checkbox_count ++;
//      }
//      else if(pharma_fav[check_box+up_dwn] == 0 && checkbox_count >= 6)
//      {
//        Nextion.print("c");
//        Nextion.print(check_box);
//        Nextion.print(".val=0");
//        Nex_disp.NextionEndCommand();
//      }    
//    break;
  }
  
  if(checkbox_count >= 200) // added to remove the bug
  {
    checkbox_count = 0;
  }
//  for(int i=0;i<=9;i++)
//  {
//    if(user_fav[i] == 1)
//    {
//      main_fav[sav_count] = 1;
//      sub_fav[sav_count] = i;
//      sav_count++;
//    }
//  }
//  fav = 1;
//  Serial3.pins(12,13);
//  Serial3.begin(115200);
//  Serial3.print("Count ");
//  Serial3.println(checkbox_count);
//  Serial3.print("checkbox ");
//  Serial3.println(check_box);
  fav_save();//--------------------------------save the favourites to eeprom
}

//void Bclass :: Checkbx_chk(int preset_box)
//{
//    if(preset_box == 1)
//    {
//      user_fav[check_box+up_dwn] = 0;
//      checkbox_count --;
//    }
//    else if(user_fav[check_box+up_dwn] == 0 && checkbox_count < 6)
//    {
//      user_fav[check_box+up_dwn] = 1;
//      checkbox_count ++;
//    }
//    else if(user_fav[check_box+up_dwn] == 0 && checkbox_count >= 6)
//    {
//      Nextion.print("c");
//      Nextion.print(check_box);
//      Nextion.print(".val=0");
//      Nex_disp.NextionEndCommand();
//    }
//}

void Bclass :: set_checkbox(int id , int val)
{
  Nextion.print("c");
  Nextion.print(id);
  Nextion.print(".val=");
  Nextion.print(val);
  Nex_disp.NextionEndCommand();
}

//-------------------Read the values from EEPROM for favourites------------------//
void Bclass :: favorates_eeprom_read()
{
  for(int i=151;i<=156;i++)//------------loop to travel from 151 to 156
  {
    main_fav[i-151] = EEPROM.read(i);//----------read preset main menu numbers
    sub_fav[i-151] = EEPROM.read(i+6);//---------read preset sub menu numbers
//    EEPROM.write(i,main_fav[i-151]);
//    EEPROM.write(i+6,sub_fav[i-151]);
  }
  checkbox_count = EEPROM.read(164);//----------take count of no. of favourites saved
//comm_func_fav();
  for(int i = 0;i<=5;i++)//-----travel 6 times in this loop
  {
    /*
     * If particular sample has set as favourites then mark that as 1. so that it can be used to show on the screen when preset samples is displayed
     * and when favourites has to be displayed.
     * switch through main category of samples and then mark the sub sample as 1 accordingly
     * Eg -> main_fav[0] = 1, sub_fav[0] = 4, then go to case 1 and then set user_fav[sub_fav[0]] i.e. user_fav[4] = 1. 
     */
    switch(main_fav[i])
    {
      case 0:
      break;

      case 1://------------------------user defined
        user_fav[sub_fav[i]] = 1;
      break;

//      case 2://-----------------------food
//        food_fav[sub_fav[i]] = 1;
//      break;
//
//      case 3://-------------------------dairy
//        dairy_fav[sub_fav[i]] = 1;
//      break;
//
//      case 4://------------------------feed
//        feed_fav[sub_fav[i]] = 1;
//      break;
//
//      case 5://----------------------fertilizer
//        ferti_fav[sub_fav[i]] = 1;
//      break;
//
//      case 6://-----------------------soil
//        soil_fav[sub_fav[i]] = 1;
//      break;
//
//      case 7://------------------------effluents
//        efflu_fav[sub_fav[i]] = 1;
//      break;
//
//      case 8://-----------------------pharma
//        pharma_fav[sub_fav[i]] = 1;
//      break;
    }
  }
}

//--------------------------------------Display favourites when into favourites tab-------------------------//
void Bclass :: favorates_disp()
{
  if(exe == 0)
  {
    favorates_eeprom_read();//----------------------------read favourites from eeprom
    Nextion.print("t0.txt=\"Home > Favourites\"");//-----user loaction/tab display on top of screen
    Nex_disp.NextionEndCommand();
//    comm_func_fav();
    Nextion.print("b7.pic=20");  //up arrow orginal/white
    Nex_disp.NextionEndCommand();
    Nextion.print("b7.pic2=20");
    Nex_disp.NextionEndCommand();
    Nextion.print("b8.pic=22");  //down arrow orginal/white
    Nex_disp.NextionEndCommand();
    Nextion.print("b8.pic2=22");
    Nex_disp.NextionEndCommand();
    for(int i = 0;i<=5 ; i++)//---------display text on button tabs present on screen(0 to 5)
    {
      //the maximum of 6 samples can be display and seleceted as favourites
      Nextion.print("b");//------b means button
      Nextion.print(i);//--------i is the id of button
      Nextion.print(".txt=\"");//----.txt is command for text print
      switch(main_fav[i])//----------switch depending on the main sample category selected by user
      {
        case 1://------------------------------------------------------User defined
          Nextion.print("    " + user_menu[sub_fav[i]] + " \""); //----------display the sub sample
        break;
//        case 2://------------------------------------------------------food
//          Nextion.print("    " + food_menu[sub_fav[i]] + " \""); //----------display the sub sample
//        break;
//        case 3://------------------------------------------------------dairy
//          Nextion.print("    " + dairy_menu[sub_fav[i]] + " \""); //----------display the sub sample
//        break;
//        case 4://------------------------------------------------------feed
//          Nextion.print("    " + feed_menu[sub_fav[i]] + " \""); //----------display the sub sample
//        break;
//        case 5://------------------------------------------------------fertilizer
//          Nextion.print("    " + ferti_menu[sub_fav[i]] + " \""); //----------display the sub sample
//        break;
//        case 6://------------------------------------------------------soil
//          Nextion.print("    " + soil_menu[sub_fav[i]] + " \""); //----------display the sub sample
//        break;
//        case 7://------------------------------------------------------effluents
//          Nextion.print("    " + ferti_menu[sub_fav[i]] + " \""); //----------display the sub sample
//        break;
//        case 8://------------------------------------------------------pharma
//          Nextion.print("    " + pharma_menu[sub_fav[i]] + " \""); //----------display the sub sample
//        break;
      }
      Nex_disp.NextionEndCommand();
    }
  exe = 1;
  }
}

/*  
//  if(preset_stg == 2)
//  {
//    
//  }
}

//void Bclass :: comm_func_fav()
//{
//  for(int i = 0;i<=5;i++)
//  {
//    if(fav == 3)
//    {
//      Nextion.print("b");
//      Nextion.print(i);
//      Nextion.print(".txt=\"");
//    }
//    switch(main_fav[i])
//    {
//      case 0:
//      break;
//
//      case 1:
//      if(fav == 0)
//      {
//        user_fav[sub_fav[i]] = 1;
//      }
//      else if (fav == 3)
//      {
//        Nextion.print("    " + user_menu[sub_fav[i]] + " \"");
//      }
//      break;
//
//      case 2:
//      if(fav == 0)
//      {
//        food_fav[sub_fav[i]] = 1;
//      }
//      else if (fav == 3)
//      {
//        Nextion.print("    " + food_menu[sub_fav[i]] + " \"");
//      }
//      break;
//
//      case 3:
//      if(fav == 0)
//      {
//        dairy_fav[sub_fav[i]] = 1;
//      }
//      else if (fav == 3)
//      {
//        Nextion.print("    " + dairy_menu[sub_fav[i]] + " \"");
//      }
//      break;
//
//      case 4:
//      if(fav == 0)
//      {
//        feed_fav[sub_fav[i]] = 1;
//      }
//      else if (fav == 3)
//      {
//        Nextion.print("    " + feed_menu[sub_fav[i]] + " \"");
//      }
//      break;
//
//      case 5:
//      if(fav == 0)
//      {
//        ferti_fav[sub_fav[i]] = 1;
//      }
//      else if (fav == 3)
//      {
//        Nextion.print("    " + ferti_menu[sub_fav[i]] + " \"");
//      }
//      break;
//
//      case 6:
//      if(fav == 0)
//      {
//        soil_fav[sub_fav[i]] = 1;
//      }
//      else if (fav == 3)
//      {
//        Nextion.print("    " + soil_menu[sub_fav[i]] + " \"");
//      }
//      break;
//
//      case 7:
//      if(fav == 0)
//      {
//        efflu_fav[sub_fav[i]] = 1;
//      }
//      else if (fav == 3)
//      {
//        Nextion.print("    " + ferti_menu[sub_fav[i]] + " \"");
//      }
//      break;
//
//      case 8:
//      if(fav == 0)
//      {
//        pharma_fav[sub_fav[i]] = 1;
//      }
//      else if (fav == 3)
//      {
//         Nextion.print("    " + pharma_menu[sub_fav[i]] + " \"");
//      }
//      break;
//    }
//    if(fav == 3)
//    {
//      Nex_disp.NextionEndCommand();
//    }
//  }
//}
*/


Bclass preset = Bclass();
