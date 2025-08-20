#ifndef Ext_Var_h
#define Ext_Var_h
//---------------------------------------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------------------------------------
#include <EEPROM.h>
#include <Adafruit_MAX31865.h>
#include <Wire.h>
#include <Ticker.h>
#include "RTClib.h"
//----------------------------------------------------------------------------------------------------------------------
#include "Nex_disp.h"
#include "Process.h"
#include "Settings.h"
#include "Preset.h"
#define Nextion Serial1


// ---------------------------------------------------------------------------------------------------------------------
extern const int ssr,boric_enb,alkali_enb,water_enb,alkali_pump,water_pump,boric_pump,Boiler_level,clockPin,latchPin,dataPin,water_sol,water_level,buzzer;
extern uint8_t dosing,clean,dilu_water,dose_alkali,dose_acid,wait_time,steam_power,dosing_time,calb,save,drain_en,up_dwn,preset_disp,preset_disp1,hnd_shk,connec_chk,titra;
extern uint8_t calu,show,selected_cal,send_data,one,chek,srat,temp,temp_prb_err,checkbox_count,check_box,fav,main_fav[6],sub_fav[6],sample_remove,drain_wait,fact;
extern int heat,heat_check,add_alkali,Override,once,tube_load,Exit,stage,curr_page,printt,previous_day,prime,exe,Previous_page,wait;
extern int water_calb,alkali_calb,pump_cal,amt,Override_flag,preset_stg,change_page,calculate,dayy,monthh,yearr,hourr,minutee,timeout,prob_err;
extern volatile unsigned int dose_time, y1, x1;
extern long acid_calb, nc_no_delay;
extern bool attFlag,attLoopFlag,cln,attExit,calbLow,calbHigh,Lowflag,Highflag,newflag,estFlag,att_on,Att_set,pro,TitrateFlag,TitrateVal,titrateExit;//new
extern int ep_i2c,mV_i2c,calculate;
extern float burtte_teading,sample_weight,normality,protein_factor;
extern boolean drain_status;
extern const int drain_pump;
//
extern int cal_val;
extern byte Est_ep;
class Vclass
{
  public :
  Vclass();
};

extern Vclass var;

#endif
