# 🐹 STM32 Whac-A-Mole (打地鼠游戏)

> 亚东科技大学毕业专题 | Asia Eastern University of Science and Technology Graduation Project

[![STM32](https://img.shields.io/badge/STM32-L053xx-blue)](https://www.st.com)
[![Build System](https://img.shields.io/badge/Build-CMake-orange)](https://cmake.org)

## 📂 项目结构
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
## 📜 代码结构
```cpp
├── drive                      # 驱动
│   ├── basic_graphics_driver.h  # 基础显示驱动
│   │   ├── void screen_clear();
│   │   ├── void screen_clear_specified(uint8_t x, uint8_t y, uint8_t w, uint8_t h);
│   │   ├── void screen_fill();
│   │   ├── void screen_set_pixel(uint8_t x, uint8_t y, uint8_t bit);
│   │   ├── void screen_draw_pixel(uint8_t x, uint8_t y);
│   │   ├── void screen_clear_pixel(uint8_t x, uint8_t y);
│   │   ├── void screen_push_data_u16(uint8_t x, uint8_t y, uint16_t *data, uint8_t len, uint8_t cover);
│   │   ├── void screen_push_data_u8(uint8_t x, uint8_t y, uint8_t *data, uint8_t len, uint8_t cover);
│   │   ├── uint8_t reverse_bits_u8(uint8_t n);
│   │   ├── uint16_t reverse_bits_u16(uint16_t n);
│   │   ├── void screen_push_data_u8_vertical(uint8_t x, uint8_t y, const uint8_t *data, uint8_t len, uint8_t cover);
│   │   └── void screen_push_data_u16_vertical(uint8_t x, uint8_t y, const uint16_t *data, uint8_t len, uint8_t cover);
│   ├── led_matrix_driver.h      # LED矩阵驱动
│   │   ├── void led_matrix_init_lut();
│   │   ├── void led_matrix_init();
│   │   └── void led_matrix_scan_vertical(uint16_t *buf);
│   └── keyboard_driver.h        # 键盘驱动
│       ├── char get_keyboard_currently_pressed_char();
│       ├── uint8_t get_keyboard_currently_pressed_number();
│       ├── void keyboard_scan();
│       └── void keyboard_EXTI_callback(uint16_t GPIO_Pin);
└── core                       # 核心实现
    ├── tool.h                   # 工具
    │   ├── uint32_t RNG_GetRange(uint32_t min, uint32_t max);
    │   ├── uint8_t toBcd(uint8_t num);
    │   └── void sort(uint8_t *array, uint8_t size);
    └── game.h                   # 游戏内容
        ├── void get_binary_random_number(game_status *status);
        ├── void game_mode_0();
        ├── void game_mode_1();
        ├── void game_mode_2();
        ├── void game_mode_3();
        └── void game();
```
