#ifndef _SETTING_DATA_H_
#define _SETTING_DATA_H_

#include "../Software/Virtual_key.h"
#include "../Software/Virtual_screen.h"
#include "Setting_node.h"

class Setting_data : public Setting_node
{
  public:
    Setting_data();
    ~Setting_data();
    void update() override;
    void draw() override;
    void enter() override;
    void exist() override;

  private:
    int val_buf;
    int now_pos;
    int now_status;//0=修改,1=询问是否保存,2=警告
    Virtual_key key_move_right;
    Virtual_key key_move_left;
    Virtual_key key_add;
    Virtual_key key_sub;

    Virtual_key key_confirm;
    Virtual_key key_cancel;

    Virtual_screen screen;
};

#endif