#ifndef Process_h
#define Process_h

class Pclass
{
  public :
  Pclass();
  void SETUP();
  void buzzer_beep();
  void page_selec();
  void wait_loop();
  void tube_sense();
  void wait_response();
  void door_sense();
  void flow_check();
  void boiler_fill();
  void check_boiler_temp();
  void Temp_read();
  void buzzer_start();
  void dose_reagent();
  void dosing_water();
  void dosing_alkali();
  void dosing_boric();
  void pump_dose(int pump, long dose_val, int cal_val, int pump_enable);
  String number2Digit(int number);
  void steam_dosing();
  void tube_remove();
  void end_wait();
  void duty_cycle();
  void pump_priming();
  void sensor_override_check();
  void level_check(int water_flag, int alkali_flag, int boric_flag);
  void check_temp_error();
//  void disp_int_stop_start(int stat);
//  void chk_ack(String receive);
//  void beaker_rinsing();
  void ATT_Start(char x);
  void ATT_Stop();
  void ATT_clean();
};

extern Pclass Proc;

#endif
