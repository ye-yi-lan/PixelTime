#include "Setting\Setting_data.h"
#include "Setting\Config_manager.h"
#include <Arduino.h>

extern Hardware_key hardware_keys[4];

Setting_data::Setting_data(int limit_max, int limit_min, bool use_0x)
{
    screen.set_legal_area(0,32,0,8);

    val_max = limit_max;
    val_min = limit_min;
    is_0x = use_0x;
    size = 0;
    int tmp = val_max;
    while (tmp)
    {
        tmp /= is_0x ? 16 : 10;
        size++;
    }

    key_move_left.off();
    key_move_left.set_key(&hardware_keys[0]);
    key_move_left.set_click_function([&]() {
        if (now_pos == 0)
        {
            cancel_change();
            return;
        }
        now_pos = std::max(now_pos - 1, 0);
    });
    key_move_left.set_hold_function([&]() { cancel_change(); });

    key_move_right.off();
    key_move_right.set_key(&hardware_keys[3]);
    key_move_right.set_click_function([&]() {
        if (now_pos == size - 1)
        {
            end_change();
            return;
        }
        now_pos = std::min(now_pos + 1, size - 1);
    });
    key_move_right.set_hold_function([&]() { end_change(); });

    key_sub.off();
    key_sub.set_key(&hardware_keys[1]);
    key_sub.set_click_function([&]() { val[now_pos] = (val[now_pos] + (is_0x ? 16 : 10) - 1) % (is_0x ? 16 : 10); });
    key_sub.set_hold_function([&]() { val[now_pos] = (val[now_pos] + (is_0x ? 16 : 10) - 1) % (is_0x ? 16 : 10); });

    key_add.off();
    key_add.set_key(&hardware_keys[2]);
    key_add.set_click_function([&]() { val[now_pos] = (val[now_pos] + 1) % (is_0x ? 16 : 10); });
    key_add.set_hold_function([&]() { val[now_pos] = (val[now_pos] + 1) % (is_0x ? 16 : 10); });

    key_cancel.off();
    key_cancel.set_key(&hardware_keys[0]);
    key_cancel.set_click_function([&]() { re_change(); });

    key_confirm.off();
    key_confirm.set_key(&hardware_keys[3]);
    key_confirm.set_click_function([&]() { save_change(); });
}

Setting_data::~Setting_data()
{
}

void Setting_data::update()
{
    // Serial.printf("update setting %s\n", name.c_str());
    key_move_left.update();
    key_move_right.update();
    key_sub.update();
    key_add.update();
    key_confirm.update();
    key_cancel.update();
}

void Setting_data::draw()
{
    // Serial.printf("draw setting %s\n", name.c_str());
    screen.clear();
    if (now_status == 0)
    {
        int x = 1;
        for (int i = 0; i < size; i++)
        {
            if (is_0x)
            {
                if (val[i] < 10)
                {
                    screen.draw_number(x, 0, val[i], Config_manager::rt()->get_CRGB("system.color"),
                                       Config_manager::rt()->get_int("system.brightness") / 100.0, false);
                    x += 4;
                }
                else
                {
                    screen.draw_letter(x, 0, val[i] - 10 + 'A', Config_manager::rt()->get_CRGB("system.color"),
                                       Config_manager::rt()->get_int("system.brightness") / 100.0);
                    if (val[i] == 10)
                        x += 5;
                    else
                        x += 4;
                }
                if (now_pos == i)
                {
                    if (val[i] == 10)
                        screen.draw_linex(x - 5, x - 1, 7, Config_manager::rt()->get_CRGB("system.color"),
                                         Config_manager::rt()->get_int("system.brightness") / 70.0);
                    else
                        screen.draw_linex(x - 4, x - 1, 7, Config_manager::rt()->get_CRGB("system.color"),
                                         Config_manager::rt()->get_int("system.brightness") / 70.0);
                }
            }
            else
            {
                screen.draw_number(x, 1, val[i], Config_manager::rt()->get_CRGB("system.color"),
                                   Config_manager::rt()->get_int("system.brightness") / 100.0);
                x += 3;
                if (now_pos == i)
                {
                    screen.draw_linex(x - 3, x - 1, 7, Config_manager::rt()->get_CRGB("system.color"),
                                     Config_manager::rt()->get_int("system.brightness") / 70.0);
                }
            }
            x++;
        }
    }
    else if (now_status == 1)
    {
        screen.draw_letter(4, 1, 's', Config_manager::rt()->get_CRGB("system.color"),
                           Config_manager::rt()->get_int("system.brightness") / 100.0);
        screen.draw_letter(9, 1, 'a', Config_manager::rt()->get_CRGB("system.color"),
                           Config_manager::rt()->get_int("system.brightness") / 100.0);
        screen.draw_letter(15, 1, 'v', Config_manager::rt()->get_CRGB("system.color"),
                           Config_manager::rt()->get_int("system.brightness") / 100.0);
        screen.draw_letter(21, 1, 'e', Config_manager::rt()->get_CRGB("system.color"),
                           Config_manager::rt()->get_int("system.brightness") / 100.0);
        screen.draw_interpunction(26, 1, '?', Config_manager::rt()->get_CRGB("system.color"),
                                  Config_manager::rt()->get_int("system.brightness") / 100.0);
    }
    else if (now_status == 2)
    {
        screen.draw_letter(3, 1, 'w', Config_manager::rt()->get_CRGB("system.color"),
                           Config_manager::rt()->get_int("system.brightness") / 100.0);
        screen.draw_letter(9, 1, 'a', Config_manager::rt()->get_CRGB("system.color"),
                           Config_manager::rt()->get_int("system.brightness") / 100.0);
        screen.draw_letter(15, 1, 'r', Config_manager::rt()->get_CRGB("system.color"),
                           Config_manager::rt()->get_int("system.brightness") / 100.0);
        screen.draw_letter(20, 1, 'n', Config_manager::rt()->get_CRGB("system.color"),
                           Config_manager::rt()->get_int("system.brightness") / 100.0);
        screen.draw_interpunction(26, 1, '!', Config_manager::rt()->get_CRGB("system.color"),
                                  Config_manager::rt()->get_int("system.brightness") / 100.0);
    }
    screen.commit();
}

void Setting_data::enter()
{
    // Serial.printf("enter setting %s\n", name.c_str());
    int now_val = Config_manager::rt()->get_int(path);
    int_to_list(now_val);
    now_pos = 0;
    now_status = 0;

    key_move_left.on();
    key_move_right.on();
    key_sub.on();
    key_add.on();
    key_confirm.off();
    key_cancel.off();
}

void Setting_data::exist()
{
    // Serial.printf("exit setting %s\n", name.c_str());
    key_move_left.off();
    key_move_right.off();
    key_sub.off();
    key_add.off();
    key_confirm.off();
    key_cancel.off();
}

int Setting_data::list_to_int()
{
    int v = 0;
    for (int i = 0; i < size; i++)
    {
        v *= is_0x ? 16 : 10;
        v += val[i];
    }
    return v;
}

void Setting_data::int_to_list(int v)
{
    for (int i = size - 1; i >= 0; i--)
    {
        val[i] = v % (is_0x ? 16 : 10);
        v /= is_0x ? 16 : 10;
    }
}

void Setting_data::end_change()
{
    val_buf = list_to_int();
    if (val_buf >= val_min && val_buf <= val_max)
    {
        now_status = 1;
        key_move_left.off();
        key_move_right.off();
        key_sub.off();
        key_add.off();
        key_confirm.on();
        key_cancel.on();
    }
    else
    {
        now_status = 2;
        key_move_left.off();
        key_move_right.off();
        key_sub.off();
        key_add.off();
        key_confirm.off();
        key_cancel.on();
    }
}

void Setting_data::cancel_change()
{
    go_back = 1;
}

void Setting_data::save_change()
{
    Config_manager::rt()->set(path, val_buf);
    go_back = 1;
}

void Setting_data::re_change()
{
    now_status = 0;

    key_confirm.off();
    key_cancel.off();
    key_move_left.on();
    key_move_right.on();
    key_sub.on();
    key_add.on();
}