#ifndef _SCENE_H_
#define _SCENE_H_

enum class Scene_type
{
    clock,
    calendar,
    count_down,
    timer,
    weather,
    game,
    setting,
    debug,
    menu
};

class Scene
{
  public:
    virtual void init() = 0;
    virtual void enter() = 0;
    virtual void update() = 0;
    virtual void draw() = 0;
    virtual void exist() = 0;
    virtual ~Scene() = default;
};

/*
#ifndef _SCNENE_SETTING_H_
#define _SCNENE_SETTING_H_

#include "Scene.h"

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
};

#endif


#include "Scene\Scene_setting.h"
#include "Scene\Scene_manager.h"
#include <Arduino.h>

extern Hardware_key hardware_keys[4];

Scene_setting::Scene_setting()
{
}

void Scene_setting::init()
{
#ifdef DEBUG
    Serial.printf("****init scene: setting\n");
#endif
}

void Scene_setting::enter()
{
#ifdef DEBUG
    Serial.printf("****enter scene: setting\n");
#endif
}

void Scene_setting::update()
{
#ifdef DEBUG
    Serial.printf("=====scene:setting=====\n----update----\n");
#endif
}

void Scene_setting::draw()
{
#ifdef DEBUG
    Serial.printf("----draw----\n");
#endif
}

void Scene_setting::exist()
{
#ifdef DEBUG
    Serial.printf("****exist scene: setting\n");
#endif
}

*/

#endif