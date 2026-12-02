# PixelTime

![Platform](https://img.shields.io/badge/Platform-ESP32--C3-blue)
![Framework](https://img.shields.io/badge/Framework-Arduino%20%7C%20PlatformIO-orange)
![License](https://img.shields.io/badge/License-MIT-green)

## 项目简介
这是一个简易的桌面像素时钟项目。\
该项目仍在开发中，部分功能暂未实现。

## 核心功能
- **时间和日期**：联网自动校时/手动调时。
- **天气**：天气状况，气温，风向等。
- **正计时倒计时**：时间到后闪屏提示。
- **小游戏**：贪吃蛇。
- **渲染**：手绘功能图标，时间 日历颜色随日出日落 四季更替变化。
- **个性化设置**：颜色，字体，格式等均可自行调整。
- **更多功能**：显示特定图案等更多功能有待开发。
详细信息参见[需求文档](./doc/01-requirements.md)

## 硬件需求
- **开发板**：ESP32-C3 Mini
- **时钟模块**：DS3231
- **显示模块**：WS2812B 8×32柔性RGB点阵屏
- **电源**：5V直流电源适配器
- **其他**：轻触按键，LED等
详细信息及接线图见[硬件说明](./doc/04-hardware.md)

## 快速开始

### 1. 准备环境
- 安装 [VSCode](https://code.visualstudio.com/)
- 安装 VSCode 插件：[PlatformIO IDE](https://platformio.org/)

### 2. 克隆项目
``` bash
git clone https://github.com/ye-yi-lan/PixelTime.git
cd PixelTime
```

### 3. 编译与烧录
1. 用 VSCode 打开项目文件夹。
2. 用 USB 线连接开发板。
3. 点击底部状态栏的 `✓` 编译，点击 `→` 烧录。
4. 点击 `🔌` 打开串口监视器（波特率 `115200`）。

### 4. 串口调试命令
在串口监视器中输入以下格式的指令并回车即可校准时间：\
`set YYYY,M,D,H,M,S`   例如：`set 2026,12,1,23,30,0`

更多串口调试命令见[串口命令](./doc/05-serial_command.md)


## 项目结构
``` text
PixelTime/
├── .clinerules             # 此项目中仅规划验证和错误调试阶段使用ai辅助，全部代码均为手敲
├── README.md
├── platformio.ini          # PlatformIO 配置文件
├── src/                    # 核心源码
├── include/                # 全局头文件
└── doc/                    # 更多文档
    ├── 01-requirements.md      # 需求文档
    ├── 02-architecture.md      # 总体设计文档
    ├── 03-roadmap.md           # 近期工作计划/待办
    ├── 04-hardware.md          # 硬件说明与引脚分配
    └── 05-serial_command.md    # 串口调试命令
```

## 开源协议
本项目基于 [MIT License](LICENSE) 协议开源。

## 关于
~~这里是高中牲的嵌入式开发实验室~~

这是我的第一个项目\
项目的结构和想法都很不成熟\
欢迎提出宝贵意见~
