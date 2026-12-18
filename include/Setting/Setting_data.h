#ifndef _SETTING_DATA_H_
#define _SETTING_DATA_H_

#include "../Software/Virtual_key.h"
#include "../Software/Virtual_screen.h"
#include "Setting_node.h"

class Setting_data : public Setting_node
{
  public:
    Setting_data(int limit_max, int limit_min, bool use_0x = false);
    ~Setting_data();
    void update() override;
    void draw() override;
    void enter() override;
    void exist() override;

  private:
    int list_to_int();
    void int_to_list(int v);
    void end_change();
    void cancel_change();
    void save_change();
    void re_change();
    int val_buf;
    int now_pos;
    int val[8];
    int size;
    int val_max;
    int val_min;
    bool is_0x;
    int now_status; // 0=修改,1=询问是否保存,2=警告
    Virtual_key key_move_right;
    Virtual_key key_move_left;
    Virtual_key key_add;
    Virtual_key key_sub;

    Virtual_key key_confirm;
    Virtual_key key_cancel;

    Virtual_screen screen;
};

#endif