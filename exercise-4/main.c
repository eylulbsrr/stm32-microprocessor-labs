#include <stdint.h>

#define STEP_MS 1000   // number changes every 1000 ms (change here)

// registers
#define RCC_AHB2ENR   (volatile uint32_t *)0x4002104C
#define RCC_APB1ENR1  (volatile uint32_t *)0x40021058
#define PWR_CR2       (volatile uint32_t *)0x40007004

#define GPIOB_MODER   (volatile uint32_t *)0x48000400
#define GPIOB_ODR     (volatile uint32_t *)0x48000414
#define GPIOE_MODER   (volatile uint32_t *)0x48001000
#define GPIOE_IDR     (volatile uint32_t *)0x48001010
#define GPIOG_MODER   (volatile uint32_t *)0x48001800
#define GPIOG_ODR     (volatile uint32_t *)0x48001814

#define SYST_CTRL     (volatile uint32_t *)0xE000E010
#define SYST_LOAD     (volatile uint32_t *)0xE000E014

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
    *GPIOG_MODER = 0;            // start: all pins input
    *GPIOG_MODER |= (1 << 0);    // PG0
    *GPIOG_MODER |= (1 << 2);    // PG1
    *GPIOG_MODER |= (1 << 4);    // PG2
    *GPIOG_MODER |= (1 << 6);    // PG3
    *GPIOG_MODER |= (1 << 8);    // PG4
    *GPIOG_MODER |= (1 << 10);   // PG5
    *GPIOG_MODER |= (1 << 12);   // PG6

    // digits PB2-PB5 = outputs
    *GPIOB_MODER = 0;            // start: all pins input
    *GPIOB_MODER |= (1 << 4);    // PB2
    *GPIOB_MODER |= (1 << 6);    // PB3
    *GPIOB_MODER |= (1 << 8);    // PB4
    *GPIOB_MODER |= (1 << 10);   // PB5

    // button PE15 = input
    *GPIOE_MODER = 0;            // all pins input

    // timer: 1 ms = 4000 steps at 4 MHz
    *SYST_LOAD = 3999;
    *SYST_CTRL = 5;          // 5 = 101: bit 0 = start timer, bit 2 = use cpu clock

    while (1)
    {
        // bit 16 of CTRL = flag, it is 1 when the timer counted 1 ms
        if (*SYST_CTRL & (1 << 16))
        {
            // pick the number for this digit
            if (pos == 0) number = counter / 1000 % 10;
            if (pos == 1) number = counter / 100 % 10;
            if (pos == 2) number = counter / 10 % 10;
            if (pos == 3) number = counter % 10;

            *GPIOB_ODR = 0;                  // all digits off
            *GPIOG_ODR = DIGITS[number];     // segments

            // turn on one digit (digits are on PB2, PB3, PB4, PB5)
            if (pos == 0) *GPIOB_ODR = (1 << 2);   // left digit
            if (pos == 1) *GPIOB_ODR = (1 << 3);
            if (pos == 2) *GPIOB_ODR = (1 << 4);
            if (pos == 3) *GPIOB_ODR = (1 << 5);   // right digit

            // next digit
            pos++;
            if (pos == 4)
            {
                pos = 0;
            }

            // every STEP_MS
            ms++;
            if (ms == STEP_MS)
            {
                ms = 0;

                // button pressed = pin is 0
                if ((*GPIOE_IDR & (1 << 15)) == 0)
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
}
