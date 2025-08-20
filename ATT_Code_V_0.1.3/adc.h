#ifndef adc_h
#define adc_h


#if ARDUINO >= 100
 #include "Arduino.h"
#else
 #include "WProgram.h"
#endif


class mcp3202 {
  public:
    mcp3202();
    void adc_setup();
    unsigned int volt(byte ch);
    unsigned int readChannel(byte thisCh);

};

extern mcp3202 adc;









#endif
