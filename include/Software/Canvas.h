#ifndef _CANVAS_H_
#define _CANVAS_H_

#include "Model\Model_manager.h"
#include "Scene\Scene_manager.h"
#include "config.h"
#include <Arduino.h>
#include <FastLED.h>

struct Rectangle
{
    int x1, x2, y1, y2;
    int width()
    {
        return x2 - x1 + 1;
    }
    int high()
    {
        return y2 - y1 + 1;
    }
};
struct Point
{
    int x, y;
    Point operator+(const Point &p) const
    {
        return {x + p.x, y + p.y};
    }
    Point operator-(const Point &p) const
    {
        return {x - p.x, y - p.y};
    }
    void operator+=(const Point &p)
    {
        x += p.x;
        y += p.y;
    }
    void operator-=(const Point &p)
    {
        x -= p.x;
        y -= p.y;
    }
};

class Canvas
{
  public:
    enum class SCROLL_DIRECTION // 内容向哪个方向移动
    {
        left,
        right,
        up,
        down,
        null
    };

    struct View // 可视窗口
    {
        Point view_pos;   // 当前展示区域的左上角坐标
        Point screen_pos; // 提交到屏幕的位置
    };

    Canvas();
    ~Canvas() = default;

    void set_legal_area(int x1, int x2, int y1, int y2); // 设置合法的绘制区域（闭区间）
    void set_view_size(int w, int h);                    // 设置单次可展示的范围大小（闭区间）
    void set_view_pos(int x, int y);                     // 设置当前视窗位置（左上角）
    void set_screen_pos(int x, int y);                   // 提交到屏幕的位置（左上角）

    void set_scroll(SCROLL_DIRECTION direction = SCROLL_DIRECTION::left, int speed = 200, bool once = false,
                    int white_pixel = 4);             // 设置滚动(speed:ms/帧)
    void reset_and_scroll_on(unsigned long now_time); // 重置并开始滚动（如果允许）
    void scroll_on();                                 // 开始滚动（不重置时间）（如果允许）
    void scroll_off();                                // 停止滚动
    bool get_scroll_complete();                       // 获取是否滚动完成（仅单次滚动有效）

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
    Rectangle view_area(const View &view);            // 计算现在的显示范围
    bool scroll_is();                                 // 计算现在是否要滚动（综合判断后得出的当前状态）
    Point world_to_screen(Point p, const View &view); // 世界坐标转屏幕坐标
    Point screen_to_world(Point p, const View &view); // 屏幕坐标转世界坐标
    int screen_to_num(Point p);                       // 屏幕坐标转led编号
    Point num_to_screen(int n);                       // led编号转屏幕坐标

    static CRGB buf[CANVAS_WIDTH][CANVAS_HIGH];
    Rectangle legal_area;              // 合法的绘制区域
    Point view_size;                   // 单次可展示的范围大小
    std::vector<View> views;           // 可视窗口([0]为主窗口 可进行设置，其他窗口由滚动逻辑处理)
    bool scroll_allow;                 // 是否允许滚动（初始化时设置）
    bool scroll_switch;                // 是否滚动（开关）
    bool scroll_once;                  // 是否只滚动一次
    bool scroll_complete;              // 是否已经完成滚动
    SCROLL_DIRECTION scroll_direction; // 滚动方向
    int scroll_speed;                  // 滚动速度(ms/帧)
    int scroll_white;                  // 两次滚动之间的空白像素宽(高)度
    unsigned long last_time;           // 上次滚动的时间
};

#endif