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
    std::string get_name(){
      return name;
    }

  protected:
    std::string name;
    std::string path;
    Setting_node_type type = Setting_node_type::undefine;
    bool go_back = false;
};

#endif