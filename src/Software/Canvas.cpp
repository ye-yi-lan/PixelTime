#include "Software\Canvas.h"
#include "config.h"
extern CRGB leds[SCREEN_NUM];

CRGB Canvas::buf[CANVAS_WIDTH][CANVAS_HIGH] = {0};

Canvas::Canvas()
{
    legal_area = {0, CANVAS_WIDTH - 1, 0, CANVAS_HIGH - 1};
    view_size = {SCREEN_WIDTH, SCREEN_HIGH};
    views.push_back(View{{0, 0}, {0, 0}});
    scroll_allow = false;
    scroll_switch = false;
    scroll_once = false;
    scroll_complete = false;
    scroll_direction = SCROLL_DIRECTION::null;
    scroll_speed = 0;
    scroll_white = 0;
    last_time = 0;
}

//=====设置接口=====

void Canvas::set_legal_area(int x1, int x2, int y1, int y2)
{
    legal_area = {x1, x2, y1, y2};
}

void Canvas::set_view_size(int w, int h)
{
    view_size = {w, h};
}

void Canvas::set_view_pos(int x, int y)
{
    views[0].view_pos = {x, y};
}

void Canvas::set_screen_pos(int x, int y)
{
    views[0].screen_pos = {x, y};
}

//=====滚动相关接口=====

void Canvas::set_scroll(SCROLL_DIRECTION direction, int speed, bool once, int white_pixel)
{
    scroll_allow = true;
    scroll_once = once;
    scroll_direction = direction;
    scroll_speed = speed;
    scroll_white = white_pixel;
}

void Canvas::reset_and_scroll_on(unsigned long now_time)
{
    last_time = now_time;
    scroll_complete = false;
    scroll_switch = true;
    while (views.size() > 1)
    {
        views.pop_back();
    }
    switch (scroll_direction)
    {
    case SCROLL_DIRECTION::left:
        views[0].view_pos.x = legal_area.x1;
        break;
    case SCROLL_DIRECTION::right:
        views[0].view_pos.x = legal_area.x2 - view_size.x + 1;
        break;
    case SCROLL_DIRECTION::down:
        views[0].view_pos.y = legal_area.y1;
        break;
    case SCROLL_DIRECTION::up:
        views[0].view_pos.y = legal_area.y2 - view_size.y + 1;
        break;

    default:
        break;
    }
}

void Canvas::scroll_on()
{
    scroll_switch = true;
}

void Canvas::scroll_off()
{
    scroll_switch = false;
}

bool Canvas::get_scroll_complete()
{
    return scroll_complete;
}

//=====绘图相关接口=====

//=====功能接口=====

void Canvas::update(unsigned long now_time)
{
    if (!scroll_is())
        return;
    int dp = (now_time - last_time) / scroll_speed;
    if (dp == 0)
        return;
    last_time += dp * scroll_speed;
    switch (scroll_direction) // 太烧脑了！！！
    {
    case SCROLL_DIRECTION::left:
        views[0].view_pos.x += dp;
        for (size_t i = 1; i < views.size(); i++)
        {
            views[i].screen_pos.x -= dp;
        }
        if (views[0].view_pos.x + view_size.x - 1 > legal_area.x2 + scroll_white)
        {
            if (scroll_once)
            {
                scroll_complete = true;
                views[0].view_pos.x = legal_area.x2 + scroll_white - view_size.x + 1;
            }
            else if (views.size() == 1)
            {
                Rectangle main_view = view_area(views[0]);
                views.push_back(
                    View{{legal_area.x1, views[0].view_pos.y}, {main_view.width() + scroll_white, views[0].screen_pos.y}});
            }
        }
        if (views[0].view_pos.x > legal_area.x2 + scroll_white && views.size() > 1)
        {
            views[0].view_pos.x = views[1].view_pos.x;
            views.pop_back();
        }
        break;
    case SCROLL_DIRECTION::right:
        views[0].view_pos.x -= dp;
        for (size_t i = 1; i < views.size(); i++)
        {
            views[i].screen_pos.x += dp;
        }
        if (views[0].view_pos.x < legal_area.x1 - scroll_white)
        {
            if (scroll_once)
            {
                scroll_complete = true;
                views[0].view_pos.x = legal_area.x1 - scroll_white;
            }
            else if (views.size() == 1)
            {
                Rectangle main_view = view_area(views[0]);
                views.push_back(View{{legal_area.x2 - view_size.x + 1, views[0].view_pos.y},
                                     {SCREEN_WIDTH - (main_view.width() + scroll_white) - view_size.x, views[0].screen_pos.y}});
            }
        }
        if (views[0].view_pos.x + view_size.x - 1 < legal_area.x1 - scroll_white && views.size() > 1)
        {
            views[0].view_pos.x = views[1].view_pos.x;
            views.pop_back();
        }
        break;
    case SCROLL_DIRECTION::down:
        break;
    case SCROLL_DIRECTION::up:
        break;

    default:
        break;
    }
}

void Canvas::commit()
{
}

//=====工具函数=====

Rectangle Canvas::view_area(const View &view)
{
    return {std::max(view.view_pos.x, legal_area.x1), std::min(view.view_pos.x + view_size.x - 1, legal_area.x2),
            std::max(view.view_pos.y, legal_area.y1), std::min(view.view_pos.y + view_size.y - 1, legal_area.y2)};
}

bool Canvas::scroll_is()
{
    return scroll_allow && scroll_switch && (!scroll_complete);
}

Point Canvas::world_to_screen(Point p, const View &view)
{
    return p - view.view_pos;
}

Point Canvas::screen_to_world(Point p, const View &view)
{
    return p + view.view_pos;
}

int Canvas::screen_to_num(Point p)
{
    if (p.x < 0 || p.x >= SCREEN_WIDTH || p.y < 0 || p.y >= SCREEN_HIGH)
    {
#ifdef DEBUG
        Serial.printf("警告--Canvas::screen_to_num()::坐标(%d,%d)已越界,已回传0\n", p.x, p.y);
#endif
        return 0;
    }
    int ret;
    if (p.x % 2 == 0)
    {
        ret = SCREEN_HIGH * p.x + p.y;
    }
    else
    {
        ret = SCREEN_HIGH * (p.x + 1) - p.y - 1;
    }
    return ret;
}

Point Canvas::num_to_screen(int n)
{
    Point ret;
    ret.x = n / SCREEN_HIGH;
    if (ret.x % 2 == 0)
    {
        ret.y = n - ret.x * SCREEN_HIGH;
    }
    else
    {
        ret.y = SCREEN_HIGH - (n - ret.x * SCREEN_HIGH) - 1;
    }
    return ret;
}
