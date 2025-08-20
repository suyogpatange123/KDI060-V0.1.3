#ifndef Preset_h
#define Preset_h

class Bclass
{
  public :
  Bclass();
  void SETUP();
  void preset_selc();
  void init_preset();
  void disp_vals(uint8_t preset_disp, uint8_t preset_disp1);
  void favoraites_set();
  void set_checkbox(int id , int val);
  void favorates_eeprom_read();
  void favorates_disp();
  void fav_save();
//  void Checkbx_chk();
//  void comm_func_fav();
};

extern Bclass preset;

#endif
