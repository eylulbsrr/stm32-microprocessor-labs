#include "main.h"

#define DIGIT_TO_USE 4U
#define COUNT_PERIOD_MS 1000U

#define SEG_PORT GPIOG
#define SEG_ALL_MASK 0x007FU
#define SEG_DP_PIN GPIO_PIN_9

#define DIG_PORT GPIOB
#define DIG_ALL_MASK (GPIO_PIN_2 | GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5)

#define JOY_OK_PORT GPIOE
#define JOY_OK_PIN GPIO_PIN_15

static const uint8_t seg_code[10] = {
    0x3F,
    0x06,
    0x5B,
    0x4F,
    0x66,
    0x6D,
    0x7D,
    0x07,
    0x7F,
    0x6F
};

static const uint16_t digit_pin[4] = { GPIO_PIN_2, GPIO_PIN_3, GPIO_PIN_4, GPIO_PIN_5 };

static void GPIO_Init(void);
static void Display_SelectDigit(uint8_t digit);
static void Display_Show(uint8_t value);

int main(void)
{
    uint8_t value = 0;
    uint32_t last_tick;

    HAL_Init();
    GPIO_Init();

    Display_SelectDigit(DIGIT_TO_USE);
    Display_Show(value);
    last_tick = HAL_GetTick();

    while (1)
    {
        if ((HAL_GetTick() - last_tick) >= COUNT_PERIOD_MS)
        {
            last_tick += COUNT_PERIOD_MS;

            if (HAL_GPIO_ReadPin(JOY_OK_PORT, JOY_OK_PIN) == GPIO_PIN_RESET)
            {
                value = (value == 0) ? 9 : (value - 1);
            }
            else
            {
                value = (value == 9) ? 0 : (value + 1);
            }
            Display_Show(value);
        }
    }
}

static void GPIO_Init(void)
{
    GPIO_InitTypeDef gpio = {0};

    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOE_CLK_ENABLE();
    __HAL_RCC_GPIOG_CLK_ENABLE();

    __HAL_RCC_PWR_CLK_ENABLE();
    HAL_PWREx_EnableVddIO2();

    HAL_GPIO_WritePin(SEG_PORT, (uint16_t)SEG_ALL_MASK | SEG_DP_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(DIG_PORT, DIG_ALL_MASK, GPIO_PIN_RESET);

    gpio.Pin = (uint16_t)SEG_ALL_MASK | SEG_DP_PIN;
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(SEG_PORT, &gpio);

    gpio.Pin = DIG_ALL_MASK;
    HAL_GPIO_Init(DIG_PORT, &gpio);

    gpio.Pin = JOY_OK_PIN;
    gpio.Mode = GPIO_MODE_INPUT;
    gpio.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(JOY_OK_PORT, &gpio);
}

static void Display_SelectDigit(uint8_t digit)
{
    if (digit < 1 || digit > 4) digit = 4;
    HAL_GPIO_WritePin(DIG_PORT, DIG_ALL_MASK, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(DIG_PORT, digit_pin[digit - 1], GPIO_PIN_SET);
}

static void Display_Show(uint8_t value)
{
    uint32_t on = seg_code[value % 10];
    uint32_t off = (~on) & SEG_ALL_MASK;
    SEG_PORT->BSRR = (off << 16) | on;
}

void Error_Handler(void)
{
    __disable_irq();
    while (1) { }
}

