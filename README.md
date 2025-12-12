
# 🎲 STM32 Random sorting (乱数排序游戏)

> 亚东科技大学毕业专题 | Asia Eastern University of Science and Technology Graduation Project

[![STM32](https://img.shields.io/badge/STM32-L053xx-blue)](https://www.st.com)
[![Build System](https://img.shields.io/badge/Build-CMake-orange)](https://cmake.org)

## 🎯 实现目标

---
1. 当系统复位后 LED矩阵 **全亮->全灭** 切换间隔为 **500ms** 并且循环 **3** 次 用于测试LED矩阵
2. 显示四个随机数字于LED矩阵的 **4** 个角落 用于测试字库
3. 当上述显示完成后 按下键盘 **0~9 #** 时于屏幕 **左上方** 显示其值 用于测试按键
4. 处于上述状态时 当按下 * 时进入乱数排序游戏初始UI
    1. 初始UI定义
        1. 游戏初始状态屏幕全灭
        2. 屏幕上半部份 **16x8** 区域为显示乱数区域
        3. 乱数以二进制 **BCD** 码 **MSB** 至于上方 **LSB** 至于下方显示
        4. 屏幕下半部 **16x8** 以三位数显示乱数 **总和** 或 **平均值**
    2. 游戏设定
        1. 当用户按下 **1** 时 产生 **16** 个乱数 按上述规则显示于屏幕上半部
        2. 当用户按下 **2** 时 将乱数由小至大排序后于屏幕上半部显示
        3. 当用户按下 **3** 时 于屏幕下半部显示所有乱数之总和 未用到位数显示为0
        4. 当用户按下 **4** 时 于屏幕下半部显示所有乱数之平均值 **(无条件舍弃)** 至整数 未用到位数显示为0

## 🔩 BOM

---
+ ***STM32L053R8Tx - NUCLEO-L053R8***(STM32官方开发板)
+ ***LM154164XXX/LM154163XXX***(LED16x16矩阵)
+ ***3x4 keypad***
+ ***74HC244 & ULN2003A***(IO缓冲器)

## 🔗 IO定义

---
<details>
<summary>16*16 LED 矩阵</summary>

| **PORT** | **IO** | **功能**   | **注释**     |
|----------|--------|----------|------------|
| PA       | 0      | LedM-R1  | 行1/Output  |
| PA       | 1      | LedM-R2  | 行2/Output  |
| PC       | 7      | LedM-R3  | 行3/Output  |
| PC       | 10     | LedM-R4  | 行4/Output  |
| PA       | 4      | LedM-R5  | 行5/Output  |
| PA       | 5      | LedM-R6  | 行6/Output  |
| PA       | 6      | LedM-R7  | 行7/Output  |
| PA       | 7      | LedM-R8  | 行8/Output  |
| PA       | 8      | LedM-R9  | 行9/Output  |
| PA       | 9      | LedM-R10 | 行10/Output |
| PA       | 10     | LedM-R11 | 行11/Output |
| PA       | 11     | LedM-R12 | 行12/Output |
| PA       | 12     | LedM-R13 | 行13/Output |
| PC       | 11     | LedM-R14 | 行14/Output |
| PC       | 12     | LedM-R15 | 行15/Output |
| PA       | 15     | LedM-R16 | 行16/Output |
|          |        |          |            |
| PB       | 0      | LedM-C1  | 列1/Output  |
| PB       | 1      | LedM-C2  | 列2/Output  |
| PB       | 2      | LedM-C3  | 列3/Output  |
| PD       | 2      | LedM-C4  | 列4/Output  |
| PB       | 4      | LedM-C5  | 列5/Output  |
| PB       | 5      | LedM-C6  | 列6/Output  |
| PB       | 6      | LedM-C7  | 列7/Output  |
| PB       | 7      | LedM-C8  | 列8/Output  |
| PB       | 8      | LedM-C9  | 列9/Output  |
| PB       | 9      | LedM-C10 | 列10/Output |
| PB       | 10     | LedM-C11 | 列11/Output |
| PB       | 11     | LedM-C12 | 列12/Output |
| PB       | 12     | LedM-C13 | 列13/Output |
| PB       | 13     | LedM-C14 | 列14/Output |
| PB       | 14     | LedM-C15 | 列15/Output |
| PB       | 15     | LedM-C16 | 列16/Output |
</details>

<details>
<summary>3x4键盘</summary>

| **PORT** | **IO** | **功能** | **注释**         |
|----------|--------|--------|----------------|
| PC       | 0      | Key-R0 | 行0/Output      |
| PC       | 1      | Key-R1 | 行1/Output      |
| PC       | 2      | Key-R2 | 行2/Output      |
| PC       | 3      | Key-R3 | 行3/Output      |
| PC       | 4      | Key-C0 | 列0/Input/EXTI4 |
| PC       | 5      | Key-C1 | 列1/Input/EXT5  |
| PC       | 6      | Key-C2 | 列2/Input/EXTI6 |
</details>

<details>
<summary>缓冲器</summary>

| **PORT** | **IO** | **功能** | **注释**                     |
|----------|--------|--------|----------------------------|
| PC       | 8      | BFOE-1 | 74HC245 线路缓冲器使能 通路1/Output |
| PC       | 9      | BFOE-2 | 74HC245 线路缓冲器使能 通路2/Output |
</details>

## 📝 原理图

---
![原理图](./docs/image/Schematic%20diagram01.jpg)

## 📂 项目结构

---
```ruby            
Core/                            # 核心代码
├── Inc/                         # 头文件
│   ├── basic_graphics_driver.h    # 基础显示驱动
│   ├── led_matrix_driver.h        # LED矩阵驱动
│   ├── keyboard_driver.h          # 键盘驱动
│   ├── tool.h                     # 工具
│   └── game.h                     # 游戏内容
└── Src/                         # 源文件
```

## 📑 API 接口说明

---
### 📺 基础图形驱动 (`basic_graphics_driver.h`)

| **功能分类** | **函数原型**                                                 | **返回值**  | **说明**                     |
|----------|----------------------------------------------------------|----------|----------------------------|
| **结构定义** | `screen_buffer[16]`                                      |          | 屏幕刷新缓冲(显存)                 |
| **基础操作** | `screen_clear()`                                         | void     | 清空屏幕缓冲区                    |
|          | `screen_fill()`                                          | void     | 填满屏幕缓冲区                    |
| **像素控制** | `screen_clear_specified(x, y, w, h)`                     | void     | 清空指定区域像素                   |
|          | `screen_set_pixel(x, y, bit)`                            | void     | 设置指定位置像素内容(0/1)            |
|          | `screen_draw_pixel(x, y)`                                | void     | 点亮指定像素                     |
|          | `screen_clear_pixel(x, y)`                               | void     | 清空指定像素                     |
| **图形绘制** | `screen_draw_line(x0, y0, x1, y1)`                       | void     | 绘制(x0, y0)与(x1, y1)之间的线    |
|          | `screen_draw_rectangle(x0, y0, x1, y1)`                  | void     | 绘制(x0, y0)与(x1, y1)之间的空心矩形 |
|          | `screen_fill_rectangle(x0, y0, x1, y1)`                  | void     | 绘制(x0, y0)与(x1, y1)之间的实心矩形 |
| **显存操作** | `screen_push_data_u8(x, y, *data, len, cover)`           | void     | 推送 8-bit 数据块 (横向)          |
|          | `screen_push_data_u16(x, y, *data, len, cover)`          | void     | 推送 16-bit 数据块 (横向)         |
|          | `screen_push_data_u8_vertical(x, y, *data, len, cover)`  | void     | 推送 8-bit 数据块 (垂直)          |
|          | `screen_push_data_u16_vertical(x, y, *data, len, cover)` | void     | 推送 16-bit 数据块 (垂直)         |
| **辅助函数** | `reverse_bits_u8(n)`                                     | uint8_t  | 反转8-bit                    |
|          | `reverse_bits_u16(n)`                                    | uint16_t | 反转16-bit                   |
|          | `screen_show()`                                          | void     | 用户实现屏幕刷新                   |


### 📺 LED矩阵屏驱动 (`led_matrix_driver.h`)
| **功能分类** | **函数原型**                         | **返回值** | **说明**                                        |
|----------|----------------------------------|---------|-----------------------------------------------|
| **初始化**  | `led_matrix_init()`              | void    | LED矩阵屏初始化                                     |
| **驱动实现** | `led_matrix_scan_vertical(*buf)` | void    | 将数据推送到LED矩阵屏上(每次一行)                           |
| **辅助函数** | `led_matrix_init_lut()`          | void    | 初始化LED矩阵IO寄存器映射表                              |




### ⌨️ 键盘驱动 (`keyboard_driver.h`)
| 功能分类     | 函数原型                                                                                                                | 返回值     | 说明            |
|----------|---------------------------------------------------------------------------------------------------------------------|---------|---------------|
| **驱动实现** | `keyboard_scan()`                                                                                                   | void    | 键盘扫描          |
| **事件回调** | `keyboard_EXTI_callback(GPIO_Pin)`                                                                                  | void    | 键盘扫描中断回调      |
| **取值解析** | `get_keyboard_currently_pressed_char()`                                                                             | char    | 获取当前键盘按下所映射字符 |
|          | `get_keyboard_currently_pressed_number()`                                                                           | uint8_t | 获取当前键盘按下所映射数字 |

### 🎲 游戏核心 (`game.h`)
| 功能分类     | 函数原型                                          | 返回值  | 说明        |
|----------|-----------------------------------------------|------|-----------|
| **游戏内容** | `game()`                                      | void | 运行游戏入口    |
|          | `game_mode_0() ~ game_mode_2()`               | void | 游戏阶段入口    |
|          | `play_whack_a_mole(game_config, game_status)` | void | 打地鼠游戏入口   |
| **驱动核心** | `game_mode_3()`                               | void | 乱数排序游戏入口  |
|          | `get_binary_random_number()`                  | void | 获取乱数及计算核心 |

### 🧰 辅助函数(`tool.h`)
| 功能分类    | 函数原型                      | 返回值      | 说明                  |
|---------|---------------------------|----------|---------------------|
| **宏定义** | `SET_PIN_HIGH(port, pin)` |          | 获取开启指定PORT PIN的寄存器值 |
|         | `SET_PIN_LOW(port, pin)`  |          | 获取关闭指定PORT PIN的寄存器值 |
| **函数**  | `RNG_GetRange(min, max)`  | uint32_t | 获取[min~max]之间的随机数   |
|         | `toBcd(uint8_t num)`      | uint8_t  | 将数字转为BCD            |
|         | `sort(*array,  size)`     | void     | 将传入阵列数值排序           |

# 🎞️ 展示

---
https://github.com/user-attachments/assets/be5cd1bd-8725-487f-a93a-cde2e3cb97cb
