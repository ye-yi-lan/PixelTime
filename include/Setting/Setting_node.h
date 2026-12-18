#ifndef _SETTING_NODE_H_
#define _SETTING_NODE_H_

#include <string>

enum class Setting_node_type
{
    undefine,
    menu,
    data,
    reset
};

class Setting_node
{
  public:
    Setting_node() = default;
    virtual ~Setting_node() = default;
    virtual void update() = 0;
    virtual void draw() = 0;
    virtual void enter() = 0;
    virtual void exist() = 0;
    bool get_go_back()
    {
        bool t = go_back;
        go_back = false;
        return t;
    }
    std::string get_name()
    {
        return name;
    }
    std::string set_name(const std::string &str)
    {
        name = str;
        return name;
    }
    void set_path(Setting_node *father, const std::string &str)
    {
        if (father->path == "")
        {
            path = str;
        }
        else
        {
            path = father->path + "." + str;
        }
    }
    void set_path(const std::string &str)
    {
        path = str;
    }

  protected:
    std::string name;
    std::string path;
    Setting_node_type type = Setting_node_type::undefine;
    bool go_back = false;
};

#endif