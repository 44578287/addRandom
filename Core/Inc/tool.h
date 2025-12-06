#ifndef TOOL_H
#define TOOL_H
#include <stdio.h>
#include <stm32l0xx.h>
#include "usart.h"

int _write(int file, char *ptr, int len)
{
    HAL_UART_Transmit(&huart2, (uint8_t *)ptr, len, HAL_MAX_DELAY);
    return len;
}

#define SET_PIN_HIGH(port, pin) ((port)->BSRR = (pin))
#define SET_PIN_LOW(port, pin)  ((port)->BSRR = (uint32_t)(pin) << 16)


typedef struct
{
    GPIO_TypeDef *port;
    uint16_t pin;
} GPIO_Pin;

static inline uint32_t RNG_GetRange(uint32_t min, uint32_t max)
{
    uint32_t rnd;
    HAL_RNG_GenerateRandomNumber(&hrng, &rnd);
    return min + (rnd % (max - min + 1));
}

static inline uint8_t toBcd(uint8_t num)
{
    return ((num/10)<<4 | (num%10));
}

static inline void sort(uint8_t *array, uint8_t size)
{
    uint8_t temp = 0;
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (array[j] > array[j + 1])
            {
                temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

#endif //TOOL_H