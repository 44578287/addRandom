#ifndef GAME_H
#define GAME_H
#include <stdint.h>
#include "basic_graphics_driver.h"

uint8_t number_5x7[12][7] =
{
    {0x0E, 0x11, 0x19, 0x15, 0x13, 0x11, 0x0E}, // 0
    {0x04, 0x06, 0x04, 0x04, 0x04, 0x04, 0x0E}, // 1
    {0x0E, 0x11, 0x10, 0x08, 0x04, 0x02, 0x1F}, // 2
    {0x1F, 0x08, 0x04, 0x08, 0x10, 0x11, 0x0E}, // 3
    {0x08, 0x0C, 0x0A, 0x09, 0x1F, 0x08, 0x08}, // 4
    {0x1F, 0x01, 0x0F, 0x10, 0x10, 0x11, 0x0E}, // 5
    {0x0C, 0x02, 0x01, 0x0F, 0x11, 0x11, 0x0E}, // 6
    {0x1F, 0x10, 0x08, 0x04, 0x02, 0x02, 0x02}, // 7
    {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E}, // 8
    {0x0E, 0x11, 0x11, 0x1E, 0x10, 0x08, 0x06}, // 9
    {0x00, 0x11, 0x0a, 0x1f, 0x0a, 0x11, 0x00}, // *
    {0x00, 0x0a, 0x1f, 0x0a, 0x1f, 0x0a, 0x00} // #
};


static inline void get_binary_random_number(uint8_t *rand_array, uint8_t *bcd_array)
{
    //改为BCD
    for (int i = 0; i < 16; i++)
    {
        rand_array[i] = RNG_GetRange(1,99);
        bcd_array[i] = ((rand_array[i] / 10) << 4) | (rand_array[i] % 10);
    }
}

uint8_t mode = 0, pressedKeyNum = 0xFF;

static inline void game_mode_0()
{
    for (int i = 0; i < 3; i++)
    {
        screen_fill();
        HAL_Delay(500);
        screen_clear();
        HAL_Delay(500);
    }
    mode = 1;
}

static inline void game_mode_1()
{
    screen_push_data_u8(1, 0, number_5x7[5], 7, 1);
    screen_push_data_u8(9, 0, number_5x7[0], 7, 1);

    screen_push_data_u8(1, 8, number_5x7[2], 7, 1);
    screen_push_data_u8(9, 8, number_5x7[5], 7, 1);
    mode = 2;
}

static inline void game_mode_2()
{
    while (1)
    {
        if (pressedKeyNum == 10) // '*'
        {
            mode = 3;
            pressedKeyNum = 0xFF;
            break;
        }
        else if (pressedKeyNum != 0xFF)
        {
            screen_clear();
            screen_push_data_u8(0, 0, number_5x7[pressedKeyNum], 7, 1);
            pressedKeyNum = 0xFF;
        }

        HAL_Delay(100);
    }
}

static inline void game_mode_3()
{
    screen_clear();
    uint8_t rand_num[16] = {0},bcd_num[16] = {0}, sort_num[16] = {0};
    uint16_t sum = 0, ave = 0;
    uint8_t H = 0, T = 0, U = 0;



    while (1)
    {
        if (pressedKeyNum != 0xFF)
        {
            switch (pressedKeyNum)
            {
                case 1:
                    get_binary_random_number(rand_num, bcd_num);
                    copy(rand_num, sort_num, 16);
                    sort(sort_num, 16);

                    sum = sum_up(rand_num, 16);
                    ave = sum / 16;
                    screen_push_data_u8_vertical(0, 0, rand_num, 16, 1);
                    break;
                case 2:
                    screen_push_data_u8_vertical(0, 0, sort_num, 16, 1);
                    break;
                case 3:
                    H = sum / 100, T = (sum / 10) % 10, U = sum % 10;
                    screen_push_data_u8(1, 9, number_5x7[H], 7, 1);
                    screen_push_data_u8(6, 9, number_5x7[T], 7, 1);
                    screen_push_data_u8(11, 9, number_5x7[U], 7, 1);
                    break;
                case 4:
                    H = ave / 100, T = (ave / 10) % 10, U = ave % 10;
                    screen_push_data_u8(1, 9, number_5x7[H], 7, 1);
                    screen_push_data_u8(6, 9, number_5x7[T], 7, 1);
                    screen_push_data_u8(11, 9, number_5x7[U], 7, 1);
                    break;
            }
            pressedKeyNum = 0xFF;
        }

        HAL_Delay(100);
    }
}

typedef void (*FuncPtr)(void);

FuncPtr game_mode[] = {game_mode_0, game_mode_1, game_mode_2, game_mode_3};

static inline void game()
{
    uint8_t temp_mode = 255;
    while (1)
    {
        if (temp_mode != mode)
        {
            temp_mode = mode;
            pressedKeyNum = 0xFF;
            game_mode[mode]();
        } else
        {
            HAL_Delay(100);
        }
    }
}

#endif //GAME_H
