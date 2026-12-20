#include "Hardware\Screen.h"
#include "Model\Model_manager.h"
#include "Scene\Scene_manager.h"
#include "Setting\Config_manager.h"
#include "Software\Canvas.h"
#include "Software\Virtual_key.h"
#include "config.h"
#include <Arduino.h>
#include <FastLED.h>
#include <RTClib.h>

CRGB leds[SCREEN_NUM];
RTC_DS3231 rtc;
DateTime now_rtc_time;
Model_manager model_manager;
Hardware_key hardware_keys[4];

unsigned long aggregate_time = 0;

//---
Canvas loading;
Canvas test;
//---

Screen screen;

void setup()
{
    Wire.begin(8, 9);

#ifdef DEBUG
    Serial.begin(115200);
#endif
    if (!rtc.begin())
    {
#ifdef DEBUG
        Serial.println("rtc.begin() fail");
#endif
    }
    if (rtc.lostPower())
    {
#ifdef DEBUG
        Serial.println("==== DS3231 DETECT POWER LOSS! ====");
#endif
    }

    {
        Config_manager::rt()->register_default("system.screen_off", 60);
        Config_manager::rt()->register_default("system.color", 0xffffff);
        Config_manager::rt()->register_default("system.brightness", 50);
        // Config_manager::rt()->register_default("system.power_limit", 20);
        Config_manager::rt()->register_default("clock.size", 1);
        Config_manager::rt()->register_default("clock.auto_color", 0x000000);
        Config_manager::rt()->register_default("clock.color", 0x000000);
        Config_manager::rt()->register_default("clock.brightness", 100);
        Config_manager::rt()->register_default("clock.format", 1);
        Config_manager::rt()->register_default("clock.hour24", 1);
        Config_manager::rt()->register_default("clock.line", 1);
        Config_manager::rt()->register_default("calendar.size", 1);
        Config_manager::rt()->register_default("calendar.color", 0x000000);
        Config_manager::rt()->register_default("calendar.brightness", 100);
        Config_manager::rt()->register_default("calendar.format", 1);
        Config_manager::rt()->register_default("calendar.line", 1);
        // Config_manager::rt()->register_default("weather.icon_style", 1);
        Config_manager::rt()->register_default("count_down.bg_color", 0x000000);
        Config_manager::rt()->register_default("count_down.fg_color", 0xff0000);
        Config_manager::rt()->register_default("count_down.size", 1);
        Config_manager::rt()->register_default("count_down.line", 1);
    }

    pinMode(LED_PIN, OUTPUT);
    for (int i = 0; i < 4; i++)
        hardware_keys[i].init(i);
    screen.input();
    Scene_manager::rt()->init();

    //---
    {
        loading.set_legal_area(0, 32, 0, 8);
        loading.set_screen_pos(0, 0);
        loading.set_view_size(32, 8);
        loading.clear();
        loading.draw_model(0, 0, Model_type::others, 0, Config_manager::rt()->get_CRGB("system.color"),
                           Config_manager::rt()->get_int("system.brightness") / 100.0);
        loading.commit();
        screen.show();

        test.set_legal_area(0, 56, 0, 7);
        test.set_screen_pos(0, 0);
        test.set_scroll(Canvas::SCROLL_DIRECTION::left, 100, false, 4);
        test.set_view_size(32, 7);
        test.clear();
        test.draw_letter(0, 0, 'H', 0x3f5df9);
        test.draw_letter(5, 0, 'E', 0x505bed);
        test.draw_letter(10, 0, 'L', 0x6359df);
        test.draw_letter(15, 0, 'L', 0x7c56cd);
        test.draw_letter(20, 0, 'O', 0x9452b9);
        test.draw_letter(29, 0, 'W', 0xaa50a8);
        test.draw_letter(35, 0, 'O', 0xc14d96);
        test.draw_letter(41, 0, 'R', 0xd44a88);
        test.draw_letter(46, 0, 'L', 0xe64879);
        test.draw_letter(51, 0, 'D', 0xed4d6e);
    }

    delay(1000);
    // test.reset_and_scroll_on(millis());
}

void loop()
{
    unsigned long begin_time = millis();
#ifdef DEBUG
    static unsigned long last_print = 0;
    if (begin_time - last_print > 5000)
    {
        last_print = begin_time;
        Serial.printf("[STACK] high_water=%u\n", uxTaskGetStackHighWaterMark(NULL));
    }
#endif

#ifdef DEBUG
    if (Serial.available())
    {
        String cmd = Serial.readStringUntil('\n');
        cmd.trim();
        if (cmd.startsWith("set"))
        {
            int y, m, d, h, mi, s;
            if (sscanf(cmd.c_str(), "set %d,%d,%d,%d,%d,%d", &y, &m, &d, &h, &mi, &s) == 6)
            {
                rtc.adjust(DateTime(y, m, d, h, mi, s));
                Serial.printf("Set time successly\n");
            }
        }
    }

    // Serial.printf("########time:%lu########\n",begin_time);
    // hardware_keys[0].debug();
#endif

    now_rtc_time = rtc.now();
    for (int i = 0; i < 4; i++)
        hardware_keys[i].update();
    Scene_manager::rt()->update();
    Scene_manager::rt()->draw();
    // test.update(millis());
    // test.commit();

    screen.show();

    aggregate_time = begin_time;
    // unsigned long finish_time=millis();
    // int wait_time=max(0,1000/FPS-(finish_time-begin_time));
    // delay(wait_time);
}
