#ifndef _SCENE_MENU_H_
#define _SCENE_MENU_H_

#include "Scene\Scene.h"
#include "Software\Virtual_key.h"
#include "Software\Virtual_screen.h"

class Scene_menu : public Scene
{
  public:
    Scene_menu();
    void init();
    void enter();
    void update();
    void draw();
    void exist();

  private:
    int pos = 0;
    Virtual_screen v_screen;
    Virtual_key key_left;
    Virtual_key key_right;
    Virtual_key key_enter;
    const int X[3] = {3, 13, 23};
};

#endif