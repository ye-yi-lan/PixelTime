#include "Setting/Config_manager.h"

Config_manager *Config_manager::manager = nullptr;

Config_manager *Config_manager::rt()
{
    if (manager == nullptr)
    {
        manager = new Config_manager();
    }
    return manager;
}

void Config_manager::register_default(const std::string &path, int value)
{
    if (defualt_list_int_cnt < 40)
    {
        defualt_list_int[defualt_list_int_cnt] = {path, value};
        defualt_list_int_cnt++;
    }
    else
    {
        Serial.printf("错误--Config_manager::register_default()::defualt_list_int超出限制\n");
    }
}

void Config_manager::register_default(const std::string &path, const std::string &value)
{
    if (defualt_list_str_cnt < 5)
    {
        defualt_list_str[defualt_list_str_cnt] = {path, value};
        defualt_list_str_cnt++;
    }
    else
    {
        Serial.printf("错误--Config_manager::register_default()::defualt_list_str超出限制\n");
    }
}

void Config_manager::parse_path(const std::string &path, std::string &father, std::string &kid)
{
    size_t pos = path.find('.');
    if (pos == std::string::npos)
    {
        father = "sys";
        kid = path;
    }
    else
    {
        father = path.substr(0, pos);
        kid = path.substr(pos + 1);
    }
}

void Config_manager::set(const std::string &path, int value)
{
    std::string father, kid;
    parse_path(path, father, kid);
    Preferences prefs;
    prefs.begin(father.c_str(), false);
    prefs.putInt(kid.c_str(), value);
    prefs.end();
}

void Config_manager::set(const std::string &path, bool value)
{
    set(path, value ? 1 : 0);
}

void Config_manager::set(const std::string &path, CRGB value)
{
    int color = 0;
    color += value.r;
    color <<= 8;
    color += value.g;
    color <<= 8;
    color += value.b;
    set(path, color);
}

void Config_manager::set(const std::string &path, const std::string &value)
{
    std::string father, kid;
    parse_path(path, father, kid);
    Preferences prefs;
    prefs.begin(father.c_str(), false);
    prefs.putString(kid.c_str(), value.c_str());
    prefs.end();
}

int Config_manager::get_int(const std::string &path)
{
    int defualt_val=0;
    if(!find_default(path,defualt_val)){
        Serial.printf("警告--Config_manager::get_int()::未找到路径%s的默认值,已回传0\n",path.c_str());
    }
    std::string father, kid;
    parse_path(path, father, kid);
    Preferences prefs;
    prefs.begin(father.c_str(), true);
    int value = prefs.getInt(kid.c_str(), defualt_val);
    prefs.end();
    return value;
}

bool Config_manager::get_bool(const std::string &path)
{
    return get_int(path) == 1 ? true : false;
}

CRGB Config_manager::get_CRGB(const std::string &path)
{
    int tmp = get_int(path);
    CRGB value;
    value.r = (tmp & 0b00000000111111110000000000000000) >> 16;
    value.g = (tmp & 0b00000000000000001111111100000000) >> 8;
    value.b = (tmp & 0b00000000000000000000000011111111) >> 0;
    return value;
}

std::string Config_manager::get_string(const std::string &path)
{
    std::string defualt_val = "";
    if (!find_default(path, defualt_val))
    {
        Serial.printf("警告--Config_manager::get_string()::未找到路径%s的默认值,已回传空字符串\n", path.c_str());
    }
    std::string father, kid;
    parse_path(path, father, kid);
    Preferences prefs;
    prefs.begin(father.c_str(), true);
    String tmp = prefs.getString(kid.c_str(), defualt_val.c_str());
    prefs.end();
    std::string value(tmp.c_str());
    return value;
}

bool Config_manager::find_default(const std::string &path, int &value)
{
    for (int i = 0; i < defualt_list_int_cnt; i++)
    {
        if (defualt_list_int[i].path == path)
        {
            value = defualt_list_int[i].value;
            return true;
        }
    }
    return false;
}

bool Config_manager::find_default(const std::string &path, std::string &value)
{
    for (int i = 0; i < defualt_list_str_cnt; i++)
    {
        if (defualt_list_str[i].path == path)
        {
            value = defualt_list_str[i].value;
            return true;
        }
    }
    return false;
}