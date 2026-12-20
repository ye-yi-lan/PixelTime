#include "Setting/Setting_menu.h"
#include "Setting/Config_manager.h"
#include <Arduino.h>

extern Hardware_key hardware_keys[4];

Setting_menu::Setting_menu()
{
    screen.set_legal_area(0, 64, 0, 8);

    type = Setting_node_type::menu;

    key_goback.off();
    key_goback.set_key(&hardware_keys[0]);
    key_goback.set_click_function([&]() { go_back = true; });

    key_gointo.off();
    key_gointo.set_key(&hardware_keys[3]);
    key_gointo.set_click_function([&]() {
        is_in_kids = true;
        run_kids_enter = true;
    });

    key_moveup.off();
    key_moveup.set_key(&hardware_keys[1]);
    key_moveup.set_click_function([&]() {
        pos = (pos + kids.size() - 1) % kids.size();
        int width = kids[pos]->get_name().size() * 5 + 5;
        screen.set_legal_area(0, width, 0, 8);
        if (width > SCREEN_WIDTH)
        {
            screen.set_scroll();
            screen.reset_and_scroll_on(millis());
        }
        else
        {
            screen.set_view_pos(0, 0);
            screen.scroll_off();
        }
    });

    key_movedown.off();
    key_movedown.set_key(&hardware_keys[2]);
    key_movedown.set_click_function([&]() {
        pos = (pos + kids.size() + 1) % kids.size();
        int width = kids[pos]->get_name().size() * 5 + 5;
        screen.set_legal_area(0, width, 0, 8);
        if (width > SCREEN_WIDTH)
        {
            screen.set_scroll();
            screen.reset_and_scroll_on(millis());
        }
        else
        {
            screen.set_view_pos(0, 0);
            screen.scroll_off();
        }
    });

    pos = 0;
}

Setting_menu::~Setting_menu()
{
    for (auto &i : kids)
    {
        delete i;
    }
}

void Setting_menu::update()
{
    if (is_in_kids)
    {
        if (run_kids_enter)
        {
            kids[pos]->enter();
            run_kids_enter = false;
        }
        kids[pos]->update();
        if (kids[pos]->get_go_back())
        {
            is_in_kids = false;
            kids[pos]->exist();
        }
        return;
    }
    key_goback.update();
    key_gointo.update();
    key_moveup.update();
    key_movedown.update();
    screen.update(millis());
}

void Setting_menu::draw()
{
    if (is_in_kids && (!run_kids_enter))
    {
        kids[pos]->draw();
        return;
    }

    screen.clear();
    screen.draw_string(0, 1, kids[pos]->get_name(), Config_manager::rt()->get_CRGB("system.color"),
                       Config_manager::rt()->get_int("system.brightness") / 100.0);
    screen.commit();
}

void Setting_menu::enter()
{
    key_goback.on();
    key_gointo.on();
    key_moveup.on();
    key_movedown.on();

    int width = kids[pos]->get_name().size() * 5 + 5;
    screen.set_legal_area(0, width, 0, 8);
    if (width > SCREEN_WIDTH)
    {
        screen.set_scroll();
        screen.reset_and_scroll_on(millis());
    }
    else
    {
        screen.set_view_pos(0, 0);
        screen.scroll_off();
    }
}

void Setting_menu::exist()
{
    key_goback.off();
    key_gointo.off();
    key_moveup.off();
    key_movedown.off();
}

void Setting_menu::link_kid(Setting_node *node)
{
    kids.push_back(node);
}