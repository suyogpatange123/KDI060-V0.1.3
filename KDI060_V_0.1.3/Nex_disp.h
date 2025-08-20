#ifndef Nex_disp_h
#define Nex_disp_h

class Nclass
{
  public :
  Nclass();
  void SETUP();
  void Nextion_serial_listen();
  void NextionEndCommand();
  void first_refresh_page(uint8_t page);
  void Check_button_press(uint8_t button);
  void check_input_val();
  void rtc_check();
//  void check_calb_val();
//  void check_override_val();
  void save_date_time();
  void set_date_time_rtc(int yearr,int monthh,int dayy,int hourr,int minutee);
  void checkbox_press();
  void checkbox_loop();
  void save_preset();
  void check_nitrogen_val();
  void check_protein_val();
//  void NextionEndCommand();
};

extern Nclass Nex_disp;

#endif
