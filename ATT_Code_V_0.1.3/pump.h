#ifndef pump_h
#define pump_h

class dc_pump {


  public:
  dc_pump();
  void pump_setup();
  void stepper_setup();
//  void startDispense();
//  void stopDispense();
//  void stepperPulse();
  void titrateModeSpeed(int modeSpeed);
  void drain_pump();
  void fil_pump();
  void stirrer_pump();
};

extern dc_pump pumps;

 







#endif
