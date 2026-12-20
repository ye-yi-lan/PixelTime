#include "Software\Canvas.h"
#include "Model\Model_manager.h"
#include "config.h"
#include "tools.h"
extern Model_manager model_manager;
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

void Canvas::draw_number(int x, int y, int number, CRGB color, float brightness, bool is_small, bool is_thin)
{
    if (number < 0 || number >= 10)
        return;
    Model *l = model_manager.get_number(number, is_small, is_thin);
    draw_model(x, y, l, color, brightness);
}

void Canvas::draw_letter(int x, int y, char letter, CRGB color, float brightness)
{
    Model *l = model_manager.get_letter(letter);
    draw_model(x, y, l, color, brightness);
}

void Canvas::draw_interpunction(int x, int y, char interpunction, CRGB color, float brightness)
{
    Model *l = model_manager.get_interpunction(interpunction);
    draw_model(x, y, l, color, brightness);
}

void Canvas::draw_string(int x, int y, const std::string &str, CRGB color, float brightness)
{
    int nx = x;
    for (size_t i = 0; i < str.size(); i++)
    {
        Model *l = nullptr;
        if ((str[i] >= 'A' && str[i] <= 'Z') || (str[i] >= 'a' && str[i] <= 'z'))
        {
            l = model_manager.get_letter(str[i]);
        }
        else if (str[i] >= '0' && str[i] <= '9')
        {
            l = model_manager.get_number(str[i] - '0', false);
        }
        else
        {
            l = model_manager.get_interpunction(str[i]);
        }

        if (l == nullptr)
        {
            nx += 4;
            continue;
        }
        draw_model(nx, y, l, color, brightness);
        nx += l->width + 1;
    }
}

void Canvas::draw_icon(int x, int y, Model_type lx, Scene_type id, CRGB color, float brightness)
{
    draw_model(x, y, lx, static_cast<int>(id), color, brightness);
}

void Canvas::draw_model(int x, int y, Model *model, CRGB color, float brightness)
{
    if (model == nullptr)
    {
#ifdef DEBUG
        Serial.printf("错误--Canvas::draw_model()::该字模指针为空,函数已返回\n");
#endif
        return;
    }
    CRGB out = change_brightness(color, brightness);
    for (int i = 0; i < model->high; i++)
    {
        for (int j = 0; j < model->width; j++)
        {
            if (model->data[j][i])
            {
                if (x + j < legal_area.x1 || x + j > legal_area.x2 || y + i < legal_area.y1 || y + i > legal_area.y2)
                {
#ifdef DEBUG
                    Serial.printf("警告--Canvas::draw_model()::画布坐标(%d,%d)不可访问,该像素已被跳过\n", x + j, y + i);
#endif
                    continue;
                }
                buf[x + j][y + i] = out;
            }
        }
    }
}
void Canvas::draw_model(int x, int y, Model_type lx, int id, CRGB color, float brightness)
{
    Model *l = model_manager.get_model(lx, id);
    draw_model(x, y, l, color, brightness);
}

void Canvas::draw_linex(int x1, int x2, int y, CRGB color, float brightness)
{
    if (y < legal_area.y1 || y > legal_area.y2)
        return;
    CRGB out = change_brightness(color, brightness);
    for (int i = max(legal_area.x1, x1); i <= min(legal_area.x2, x2); i++)
    {
        buf[i][y] = out;
    }
}

void Canvas::draw_liney(int x, int y1, int y2, CRGB color, float brightness)
{
    if (x < legal_area.x1 || x > legal_area.x2)
        return;
    CRGB out = change_brightness(color, brightness);
    for (int i = max(legal_area.y1, y1); i <= min(legal_area.y2, y2); i++)
    {
        buf[x][i] = out;
    }
}

void Canvas::clear()
{
    for (int i = legal_area.x1; i <= legal_area.x2; i++)
    {
        for (int j = legal_area.y1; j <= legal_area.y2; j++)
        {
            buf[i][j] = 0;
        }
    }
}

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
                views.push_back(View{{legal_area.x1, views[0].view_pos.y},
                                     {main_view.width() + scroll_white + views[0].screen_pos.x, views[0].screen_pos.y}});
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
                                     {(views[0].screen_pos.x + view_size.x - main_view.width()) - scroll_white - view_size.x,
                                      views[0].screen_pos.y}});
            }
        }
        if (views[0].view_pos.x + view_size.x - 1 < legal_area.x1 - scroll_white && views.size() > 1)
        {
            views[0].view_pos.x = views[1].view_pos.x;
            views.pop_back();
        }
        break;
    case SCROLL_DIRECTION::down:
        views[0].view_pos.y -= dp;
        for (size_t i = 1; i < views.size(); i++)
        {
            views[i].screen_pos.y += dp;
        }
        if (views[0].view_pos.y < legal_area.y1 - scroll_white)
        {
            if (scroll_once)
            {
                scroll_complete = true;
                views[0].view_pos.y = legal_area.y1 - scroll_white;
            }
            else if (views.size() == 1)
            {
                Rectangle main_view = view_area(views[0]);
                views.push_back(View{{views[0].view_pos.x, legal_area.y2 - view_size.y + 1},
                                     {views[0].screen_pos.x,
                                      (views[0].screen_pos.y + view_size.y - main_view.high()) - scroll_white - view_size.y}});
            }
        }
        if (views[0].view_pos.y + view_size.y - 1 < legal_area.y1 - scroll_white && views.size() > 1)
        {
            views[0].view_pos.y = views[1].view_pos.y;
            views.pop_back();
        }
        break;
    case SCROLL_DIRECTION::up:
        views[0].view_pos.y += dp;
        for (size_t i = 1; i < views.size(); i++)
        {
            views[i].screen_pos.y -= dp;
        }
        if (views[0].view_pos.y + view_size.y - 1 > legal_area.y2 + scroll_white)
        {
            if (scroll_once)
            {
                scroll_complete = true;
                views[0].view_pos.y = legal_area.y2 + scroll_white - view_size.y + 1;
            }
            else if (views.size() == 1)
            {
                Rectangle main_view = view_area(views[0]);
                views.push_back(View{{views[0].view_pos.x, legal_area.y1},
                                     {views[0].screen_pos.x, main_view.high() + scroll_white + views[0].screen_pos.y}});
            }
        }
        if (views[0].view_pos.y > legal_area.y2 + scroll_white && views.size() > 1)
        {
            views[0].view_pos.y = views[1].view_pos.y;
            views.pop_back();
        }
        break;

    default:
        break;
    }
}

void Canvas::commit()
{
    fill_solid(leds, SCREEN_NUM, 0x000000);
    for (auto &view : views)
    {
        Rectangle area = view_area(view);
        int sx = std::max(area.x1, screen_to_world(views[0].screen_pos, view).x);
        int ex = std::min(area.x2, screen_to_world(views[0].screen_pos + view_size - Point{1, 1}, view).x);
        int sy = std::max(area.y1, screen_to_world(views[0].screen_pos, view).y);
        int ey = std::min(area.y2, screen_to_world(views[0].screen_pos + view_size - Point{1, 1}, view).y);
        sx = std::max(sx, screen_to_world({0, 0}, view).x);
        ex = std::min(ex, screen_to_world({SCREEN_WIDTH - 1, SCREEN_HIGH - 1}, view).x);
        sy = std::max(sy, screen_to_world({0, 0}, view).y);
        ey = std::min(ey, screen_to_world({SCREEN_WIDTH - 1, SCREEN_HIGH - 1}, view).y);
        for (int i = sx; i <= ex; i++)
        {
            for (int j = sy; j <= ey; j++)
            {
                leds[screen_to_num(world_to_screen(Point{i, j}, view))] = buf[i][j];
            }
        }
    }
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
    return p - view.view_pos + view.screen_pos;
}

Point Canvas::screen_to_world(Point p, const View &view)
{
    return p + view.view_pos - view.screen_pos;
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
