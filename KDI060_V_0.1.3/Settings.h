#ifndef Settings_h
#define Settings_h

class Sclass
{
  public :
  Sclass();
  void SETUP();
  void Pump_calb();
  void common_func_cal();
  void Override_sensor();
  void set_date_time();
  void check_calb_val();
  void check_override_val();
//  void save_date_time();
  void data_selection();
  void nitrogen_calculation();
  void protein_calculation();
  void nitrogen_read();
  void protein_read();
  void set_calb_val();
  void factory_reset();
  void eeprom_reset();
  long eeprom_cycle_read(int a,int b,int c,int d);
//  void set_date_time_rtc(int yearr,int monthh,int dayy,int hourr,int minutee);
//  void NextionEndCommand();
};

extern Sclass Setting;

#endif
