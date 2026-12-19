#ifndef _SETTING_MENU_H_
#define _SETTING_MENU_H_

#include "../Software/Virtual_key.h"
#include "../Software/Virtual_screen.h"
#include "Setting_node.h"
#include <vector>

class Setting_menu : public Setting_node
{
  public:
    Setting_menu();
    ~Setting_menu();
    void update() override;
    void draw() override;
    void enter() override;
    void exist() override;
    void link_kid(Setting_node *node);

  private:
    std::vector<Setting_node *> kids;
    bool is_in_kids = false;
    bool run_kids_enter = false;
    int pos;
    Virtual_key key_goback;
    Virtual_key key_gointo;
    Virtual_key key_moveup;
    Virtual_key key_movedown;
    Virtual_screen screen{56};
};

#endif