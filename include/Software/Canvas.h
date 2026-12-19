#ifndef _CANVAS_H_
#define _CANVAS_H_

#include "Model\Model_manager.h"
#include "Scene\Scene_manager.h"
#include <Arduino.h>
#include <FastLED.h>

struct Rectangle
{
    int x1, x2, y1, y2;
};
struct Point
{
    int x, y;
};

class Canvas
{
  public:
    void set_legal_area(int x1, int x2, int y1, int y2); // 设置合法的绘制区域（闭区间）
    void set_view_rect(int x1, int x2, int y1, int y2);  // 单次可展示的范围大小（闭区间）
    void set_screen_pos(int x, int y);                   // 提交到屏幕的位置（左上角）
    void set_scroll_speed(int speed);                    // 设置滚动速度（ms/帧）
    void set_scroll_on(unsigned long now_time);          // 开始滚动
    void set_scroll_off();                               // 停止滚动

    void draw_number(int x, int y, int number, CRGB color = 0xffffff, float brightness = 1.0, bool is_small = 1,
                     bool is_thin = 0);                                                                        // 绘制数字
    void draw_letter(int x, int y, char letter, CRGB color = 0xffffff, float brightness = 1.0);                // 绘制字母
    void draw_interpunction(int x, int y, char interpunction, CRGB color = 0xffffff, float brightness = 1.0);  // 绘制符号
    void draw_string(int x, int y, const std::string &str, CRGB color = 0xffffff, float brightness = 1.0);     // 绘制字符串
    void draw_icon(int x, int y, Model_type lx, Scene_type id, CRGB color = 0xffffff, float brightness = 1.0); // 绘制场景图标
    void draw_model(int x, int y, Model *model, CRGB color = 0xffffff, float brightness = 1.0);                // 绘制字模
    void draw_model(int x, int y, Model_type lx, int id, CRGB color = 0xffffff, float brightness = 1.0);       // 绘制字模
    void draw_linex(int x1, int x2, int y, CRGB color = 0xffffff, float brightness = 1.0);                     // 绘制横线
    void draw_liney(int x, int y1, int y2, CRGB color = 0xffffff, float brightness = 1.0);                     // 绘制竖线
    void clear();                                                                                              // 清空绘制区域

    void update(unsigned long now_time); // 更新滚动

    void commit(); // 提交到leds

  private:
    static CRGB buf[128][16];
    Rectangle legal_area;    // 合法的绘制区域
    Rectangle view_size;     // 单次可展示的范围大小
    Point view_pos;          // 当前展示区域的左上角坐标
    Point screen_pos;        // 提交到屏幕的位置
    bool scroll_need;        // 是否需要滚动
    int scroll_speed;        // 滚动速度(ms/帧)
    unsigned long last_time; // 上次滚动的时间
};

#endif