# STM32 Microprocessor Labs

Five lab projects in C for an STM32L4 microcontroller, from blinking LEDs with the HAL library to a 4-digit display driven directly through registers.
Built during the Microprocessor Systems course at Lodz University of Technology (Erasmus+, 2026).

Board: KAmeleon-STM32L4 (KAMAMI) · IDE: STM32CubeIDE

<!-- Add a short GIF or video of the board running here -->

## Exercises

| Folder | What it does | How |
| --- | --- | --- |
| [`exercise-1`](exercise-1) | Running light: 8 LEDs light up one by one, left to right and back | HAL, `HAL_Delay` |
| [`exercise-2`](exercise-2) | Running light + RGB LED controlled by the joystick (left = red, down = green, right = blue, center = white) | HAL, non-blocking timing with `HAL_GetTick` |
| [`exercise-3`](exercise-3) | 1-digit 7-segment counter (0–9); joystick button reverses the direction | HAL, segments set in one write with `BSRR` |
| [`exercise-4`](exercise-4) | 4-digit counter (0–9999) with multiplexing | No HAL: registers through pointers, SysTick timer |
| [`exercise-5`](exercise-5) | Same 4-digit counter, cleaner code | No HAL: registers through structs, basic timer TIM6 |

## Key ideas

- **From HAL to bare metal:** exercises 1–3 use ST's HAL library; exercises 4–5 talk to the hardware directly through register addresses.
- **Multiplexing:** only one digit is on at a time. The program switches to the next digit every 1 ms, so all 4 digits look lit at once.
- **Steady timing:** a hardware timer (SysTick in exercise 4, TIM6 in exercise 5) ticks every 1 ms, so the counting speed stays the same whether the button is pressed or not.

## Pins

| Part | Pins |
| --- | --- |
| 8 LEDs | PC6–PC9, PE4, PD3, PE5, PE6 |
| RGB LED | PD13 (red), PB7/PB8 (green), PD12 (blue) |
| Joystick | PE15 (center), PE0 (right), PE1 (left), PE2 (down) |
| 7-segment segments a–g | PG0–PG6 |
| 7-segment digit select | PB2–PB5 |

## Run it

1. Create a new STM32 project for the board in STM32CubeIDE.
2. Replace `Core/Src/main.c` with the `main.c` of the exercise.
3. Connect the board over USB, then build and run.
