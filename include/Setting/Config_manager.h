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
    void set(const std::string &path, int value);
    void set(const std::string &path, bool value);
    void set(const std::string &path, CRGB value);
    void set(const std::string &path, const std::string &value);
    int get(const std::string &path, int default_val);
    bool get(const std::string &path, bool default_val);
    CRGB get(const std::string &path, CRGB default_val);
    std::string get(const std::string &path, const std::string &default_val);

  private:
    void parse_path(const std::string &path, std::string &father, std::string &kid);
    Config_manager() = default;
    ~Config_manager() = default;
    static Config_manager *manager;
};

#endif