#ifndef _CONFIG_MANAGER_H_
#define _CONFIG_MANAGER_H_

#include <Arduino.h>
#include <FastLED.h>
#include <Preferences.h>
#include <string>

class Config_manager
{
  public:
    static Config_manager *rt();
    void register_default(const std::string &path, int value);
    void register_default(const std::string &path, const std::string &value);
    void set(const std::string &path, int value);
    void set(const std::string &path, bool value);
    void set(const std::string &path, CRGB value);
    void set(const std::string &path, const std::string &value);
    int get_int(const std::string &path);
    bool get_bool(const std::string &path);
    CRGB get_CRGB(const std::string &path);
    std::string get_string(const std::string &path);

  private:
    void parse_path(const std::string &path, std::string &father, std::string &kid);
    Config_manager() = default;
    ~Config_manager() = default;
    static Config_manager *manager;

    struct Default_item_int
    {
        std::string path;
        int value;
    };
    struct Default_item_str
    {
        std::string path;
        std::string value;
    };
    Default_item_int defualt_list_int[40];
    int defualt_list_int_cnt = 0;
    Default_item_str defualt_list_str[5];
    int defualt_list_str_cnt = 0;
    bool find_default(const std::string &path, int &value);
    bool find_default(const std::string &path, std::string &value);
};

#endif