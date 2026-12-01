#include <stdint.h>

#define STEP_MS 1000   // number changes every 1000 ms (change here)

// registers of a GPIO port
typedef struct
{
    uint32_t MODER;        // 0x00
    uint32_t unused[3];    // 0x04-0x0C
    uint32_t IDR;          // 0x10
    uint32_t ODR;          // 0x14
} GPIO_t;

// registers of the basic timer TIM6
typedef struct
{
    uint32_t CR1;          // 0x00
    uint32_t unused1[3];   // 0x04-0x0C
    uint32_t SR;           // 0x10
    uint32_t unused2[6];   // 0x14-0x28
    uint32_t ARR;          // 0x2C
} TIM_t;

// volatile is only here: everything inside the struct is volatile too
#define GPIOB  ((volatile GPIO_t *)0x48000400)
#define GPIOE  ((volatile GPIO_t *)0x48001000)
#define GPIOG  ((volatile GPIO_t *)0x48001800)
#define TIM6   ((volatile TIM_t *)0x40001000)

// other registers
#define RCC_AHB2ENR   (volatile uint32_t *)0x4002104C
#define RCC_APB1ENR1  (volatile uint32_t *)0x40021058
#define PWR_CR2       (volatile uint32_t *)0x40007004

// segments for 0-9, 1 = segment on (order: g f e d c b a)
int DIGITS[10] = {
    0b0111111,   // 0
    0b0000110,   // 1
    0b1011011,   // 2
    0b1001111,   // 3
    0b1100110,   // 4
    0b1101101,   // 5
    0b1111101,   // 6
    0b0000111,   // 7
    0b1111111,   // 8
    0b1101111    // 9
};

// start TIM6: 1 flag every 1 ms
void timer_init(void)
{
    *RCC_APB1ENR1 |= (1 << 4);   // clock for TIM6
    TIM6->ARR = 3999;            // 4000 steps at 4 MHz = 1 ms
    TIM6->CR1 |= (1 << 0);       // CEN: start the counter
}

// wait ms milliseconds
void delay_ms(int ms)
{
    for (int i = 0; i < ms; i++)
    {
        while ((TIM6->SR & (1 << 0)) == 0)
        {
            // wait for the flag (UIF)
        }
        TIM6->SR = 0;            // clear the flag
    }
}

int main(void)
{
    int counter = 0;   // number on the display
    int ms = 0;        // counts ms
    int pos = 0;       // which digit: 0 = left ... 3 = right
    int number;        // digit to show now

    // clock for ports B, E, G
    *RCC_AHB2ENR |= (1 << 1);   // port B
    *RCC_AHB2ENR |= (1 << 4);   // port E
    *RCC_AHB2ENR |= (1 << 6);   // port G

    // power for port G (2 steps)
    *RCC_APB1ENR1 |= (1 << 28);   // 1) clock for the power unit
    *PWR_CR2 |= (1 << 9);         // 2) power for port G pins

    // each pin has 2 bits in MODER: 00 = input, 01 = output
    // pin n uses bits 2n and 2n+1, so 01 = bit 2n on

    // segments PG0-PG6 = outputs
    GPIOG->MODER = 0;            // start: all pins input
    GPIOG->MODER |= (1 << 0);    // PG0
    GPIOG->MODER |= (1 << 2);    // PG1
    GPIOG->MODER |= (1 << 4);    // PG2
    GPIOG->MODER |= (1 << 6);    // PG3
    GPIOG->MODER |= (1 << 8);    // PG4
    GPIOG->MODER |= (1 << 10);   // PG5
    GPIOG->MODER |= (1 << 12);   // PG6

    // digits PB2-PB5 = outputs
    GPIOB->MODER = 0;            // start: all pins input
    GPIOB->MODER |= (1 << 4);    // PB2
    GPIOB->MODER |= (1 << 6);    // PB3
    GPIOB->MODER |= (1 << 8);    // PB4
    GPIOB->MODER |= (1 << 10);   // PB5

    // button PE15 = input
    GPIOE->MODER = 0;            // all pins input

    timer_init();

    while (1)
    {
        // pick the number for this digit
        if (pos == 0) number = counter / 1000 % 10;
        if (pos == 1) number = counter / 100 % 10;
        if (pos == 2) number = counter / 10 % 10;
        if (pos == 3) number = counter % 10;

        GPIOB->ODR = 0;                  // all digits off
        GPIOG->ODR = DIGITS[number];     // segments

        // turn on one digit (digits are on PB2, PB3, PB4, PB5)
        if (pos == 0) GPIOB->ODR = (1 << 2);   // left digit
        if (pos == 1) GPIOB->ODR = (1 << 3);
        if (pos == 2) GPIOB->ODR = (1 << 4);
        if (pos == 3) GPIOB->ODR = (1 << 5);   // right digit

        // next digit
        pos++;
        if (pos == 4)
        {
            pos = 0;
        }

        delay_ms(1);   // 1 ms per digit

        // every STEP_MS
        ms++;
        if (ms == STEP_MS)
        {
            ms = 0;

            // button pressed = pin is 0
            if ((GPIOE->IDR & (1 << 15)) == 0)
            {
                counter--;
            }
            else
            {
                counter++;
            }

            if (counter < 0)
            {
                counter = 9999;
            }
            if (counter > 9999)
            {
                counter = 0;
            }
        }
    }
}
