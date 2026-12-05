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

int Config_manager::get(const std::string &path, int default_val)
{
    std::string father, kid;
    parse_path(path, father, kid);
    Preferences prefs;
    prefs.begin(father.c_str(), true);
    int value = prefs.getInt(kid.c_str(), default_val);
    prefs.end();
    return value;
}

bool Config_manager::get(const std::string &path, bool default_val)
{
    return get(path, default_val ? 1 : 0) == 1 ? true : false;
}

CRGB Config_manager::get(const std::string &path, CRGB default_val)
{
    int color = 0;
    color += default_val.r;
    color <<= 8;
    color += default_val.g;
    color <<= 8;
    color += default_val.b;
    int tmp = get(path, color);
    CRGB value;
    value.r = (tmp & 0b00000000111111110000000000000000) >> 16;
    value.g = (tmp & 0b00000000000000001111111100000000) >> 8;
    value.b = (tmp & 0b00000000000000000000000011111111) >> 0;
    return value;
}

std::string Config_manager::get(const std::string &path, const std::string &default_val)
{
    std::string father, kid;
    parse_path(path, father, kid);
    Preferences prefs;
    prefs.begin(father.c_str(), true);
    String tmp = prefs.getString(kid.c_str(), default_val.c_str());
    prefs.end();
    std::string value(tmp.c_str());
    return value;
}