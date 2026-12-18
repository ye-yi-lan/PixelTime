#ifndef _SCNENE_SETTING_H_
#define _SCNENE_SETTING_H_

#include "Scene.h"
#include "Setting\Setting_data.h"
#include "Setting\Setting_menu.h"

class Scene_setting : public Scene
{
  public:
    Scene_setting();
    void init();
    void enter();
    void update();
    void draw();
    void exist();

  private:
    Setting_menu root;
};

#endif