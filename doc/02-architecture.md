# 总体设计 (Architecture)

## 软硬件架构
- 芯片：ESP32-C3
- 框架：Arduino (PlatformIO)
- 核心库：FastLED (显示), RTClib (时间)

## 核心设计模式

### 软硬件分层

| 层级 | 职责 | 本项目对应模块 | 依赖约束 |
| :--- | :--- | :--- | :--- |
| **硬件** | 执行实际操作 | `ESP32-C3 主控`，`WS2812B LED点阵`，`DS3231 RTC时钟`，`按键`等 |  |
| **硬件抽象层** | 芯片与外设的底层库 | `Arduino.h`，`FastLED`，`RTClib`等 | 最底层 |
| **驱动层** | 封装具体外设的协议与操作 | `Screen`，`Hardware_key`等 | 仅依赖硬件层 |
| **服务层** | 提供与业务无关的通用能力 | `Virtual_screen`，`Virtual_key`等 | 可依赖驱动层与硬件层 |
| **应用层** | 业务逻辑、场景调度、状态机 | `main.cpp`，`Scene_manager`，各个具体的 `Scene_xxx` | 可依赖下层所有模块 |

#### 屏幕

- WS2812B 8\*32LED点阵
- 全局`leds`数组作为硬件缓冲区
- 保证全局唯一实例`Screen`，负责写入`leds`数组，通过调用`FastLED`库刷新屏幕
- `Virtual_screen`作为虚拟渲染缓冲，通过调用`Model_manager`获取字模进行虚拟渲染，通过`Screen`统一执行渲染逻辑

#### 按键

- 4个按键模块
- 保证全局唯四实例`Hardware_key`，直接读取对应引脚电平状态，按键消抖，抽象成悬空、短按、长按三种状态
- `Virtual_key`通过获取`Hardware_key`对应状态，调用回调函数执行对应业务逻辑

### 场景管理器

- `Scene_manager`采用单例模式，管理所有场景的生命周期，负责不同场景之间切换。
- `Scene`是抽象基类，被不同具体场景继承。
