#include "Scene\Scene_setting.h"
#include "Scene\Scene_manager.h"
#include <Arduino.h>

extern Hardware_key hardware_keys[4];

Scene_setting::Scene_setting()
{
    Setting_node *new_node = nullptr;
    Setting_menu *new_menu = nullptr;
    Setting_menu *last_node = nullptr;

    // root
    {
        root.set_name("");
        root.set_path("");
        last_node = &root;
        // sys
        {
            new_menu = new Setting_menu;
            new_menu->set_path(last_node, new_menu->set_name("system"));
            last_node->link_kid(new_menu);
            last_node = new_menu;

            new_node = new Setting_data(999, 0);
            new_node->set_path(last_node, new_node->set_name("screen_off"));
            last_node->link_kid(new_node);

            new_node = new Setting_data(0xffffff, 0x000000, true);
            new_node->set_path(last_node, new_node->set_name("color"));
            last_node->link_kid(new_node);

            new_node = new Setting_data(100, 1);
            new_node->set_path(last_node, new_node->set_name("brightness"));
            last_node->link_kid(new_node);

            // new_node = new Setting_data();
            // new_node->set_path(last_node, new_node->set_name("power_limit"));
            // last_node->link_kid(new_node);

            // new_node = new Setting_data();
            // new_node->set_path(last_node, new_node->set_name("wifi"));
            // last_node->link_kid(new_node);

            // new_node = new Setting_data();
            // new_node->set_path(last_node, new_node->set_name("reset"));
            // last_node->link_kid(new_node);

            // new_node = new Setting_data();
            // new_node->set_path(last_node, new_node->set_name("reset_all"));
            // last_node->link_kid(new_node);
        }
        last_node = &root;
        // clock
        {
            new_menu = new Setting_menu;
            new_menu->set_path(last_node, new_menu->set_name("clock"));
            last_node->link_kid(new_menu);
            last_node = new_menu;

            new_node = new Setting_data(2, 1);
            new_node->set_path(last_node, new_node->set_name("size"));
            last_node->link_kid(new_node);

            new_node = new Setting_data(1, 0);
            new_node->set_path(last_node, new_node->set_name("auto_color"));
            last_node->link_kid(new_node);

            new_node = new Setting_data(0xffffff, 0x000000, true);
            new_node->set_path(last_node, new_node->set_name("color"));
            last_node->link_kid(new_node);

            new_node = new Setting_data(200, 1);
            new_node->set_path(last_node, new_node->set_name("brightness"));
            last_node->link_kid(new_node);

            new_node = new Setting_data(2, 1);
            new_node->set_path(last_node, new_node->set_name("format"));
            last_node->link_kid(new_node);

            new_node = new Setting_data(1, 0);
            new_node->set_path(last_node, new_node->set_name("hour24"));
            last_node->link_kid(new_node);

            new_node = new Setting_data(1, 0);
            new_node->set_path(last_node, new_node->set_name("line"));
            last_node->link_kid(new_node);

            // new_node = new Setting_data();
            // new_node->set_path(last_node, new_node->set_name("net_time"));
            // last_node->link_kid(new_node);

            // new_node = new Setting_data();
            // new_node->set_path(last_node, new_node->set_name("set_time"));
            // last_node->link_kid(new_node);

            // new_node = new Setting_data();
            // new_node->set_path(last_node, new_node->set_name("reset"));
            // last_node->link_kid(new_node);
        }
        last_node = &root;
        // calendar
        {
            new_menu = new Setting_menu;
            new_menu->set_path(last_node, new_menu->set_name("calendar"));
            last_node->link_kid(new_menu);
            last_node = new_menu;

            new_node = new Setting_data(2, 1);
            new_node->set_path(last_node, new_node->set_name("size"));
            last_node->link_kid(new_node);

            new_node = new Setting_data(0xffffff, 0x000000, true);
            new_node->set_path(last_node, new_node->set_name("color"));
            last_node->link_kid(new_node);

            new_node = new Setting_data(200, 1);
            new_node->set_path(last_node, new_node->set_name("brightness"));
            last_node->link_kid(new_node);

            new_node = new Setting_data(2, 1);
            new_node->set_path(last_node, new_node->set_name("format"));
            last_node->link_kid(new_node);

            new_node = new Setting_data(1, 0);
            new_node->set_path(last_node, new_node->set_name("line"));
            last_node->link_kid(new_node);

            // new_node = new Setting_data();
            // new_node->set_path(last_node, new_node->set_name("net_date"));
            // last_node->link_kid(new_node);

            // new_node = new Setting_data();
            // new_node->set_path(last_node, new_node->set_name("set_date"));
            // last_node->link_kid(new_node);

            // new_node = new Setting_data();
            // new_node->set_path(last_node, new_node->set_name("reset"));
            // last_node->link_kid(new_node);
        }
        last_node = &root;
        // weather
        // {
        //     new_menu = new Setting_menu;
        //     new_menu->set_path(last_node, new_menu->set_name("weather"));
        //     last_node->link_kid(new_menu);
        //     last_node = new_menu;
        //
        //     new_node = new Setting_data(2, 1);
        //     new_node->set_path(last_node, new_node->set_name("icon_style"));
        //     last_node->link_kid(new_node);
        // }
        last_node = &root;
        // count_down
        {
            new_menu = new Setting_menu;
            new_menu->set_path(last_node, new_menu->set_name("count_down"));
            last_node->link_kid(new_menu);
            last_node = new_menu;

            new_node = new Setting_data(0xffffff, 0x000000, true);
            new_node->set_path(last_node, new_node->set_name("bg_color"));
            last_node->link_kid(new_node);

            new_node = new Setting_data(0xffffff, 0x000000, true);
            new_node->set_path(last_node, new_node->set_name("fg_color"));
            last_node->link_kid(new_node);

            new_node = new Setting_data(2, 1);
            new_node->set_path(last_node, new_node->set_name("size"));
            last_node->link_kid(new_node);

            new_node = new Setting_data(1, 0);
            new_node->set_path(last_node, new_node->set_name("line"));
            last_node->link_kid(new_node);

            // new_node = new Setting_data();
            // new_node->set_path(last_node, new_node->set_name("reset"));
            // last_node->link_kid(new_node);
        }
    }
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
    root.enter();
}

void Scene_setting::update()
{
#ifdef DEBUG
    // Serial.printf("=====scene:setting=====\n----update----\n");
#endif
    root.update();
    if (root.get_go_back())
    {
        Scene_manager::rt()->changer(Scene_type::menu);
    }
}

void Scene_setting::draw()
{
#ifdef DEBUG
    // Serial.printf("----draw----\n");
#endif
    root.draw();
}

void Scene_setting::exist()
{
#ifdef DEBUG
    Serial.printf("****exist scene: setting\n");
#endif
    root.exist();
}