/* Nucleo-F446RE: user LED LD2 = PA5 (active HIGH: 1 = on)
 * Reset clock: HSI 16 MHz. We leave it alone for now. */
#include "board.h"

#define REG32(addr)   (*(volatile uint32_t *)(addr))

#define RCC_BASE      0x40023800UL
#define RCC_AHB1ENR   REG32(RCC_BASE + 0x30)   /* peripheral clock enables */

#define GPIOA_BASE    0x40020000UL
#define GPIOA_MODER   REG32(GPIOA_BASE + 0x00) /* 2 bits per pin: mode     */
#define GPIOA_ODR     REG32(GPIOA_BASE + 0x14) /* output data (read back)  */
#define GPIOA_BSRR    REG32(GPIOA_BASE + 0x18) /* atomic set/reset         */

#define LED_PIN       5u
#define LED_MASK      (1u << LED_PIN)

#define ITERS_PER_MS  2000u   /* rough, tune by eye. See lesson notes. */

void board_init(void)
{
    RCC_AHB1ENR |= (1u << 0);              /* GPIOA clock ON            */
    (void)RCC_AHB1ENR;                     /* read back: let it settle  */

    GPIOA_MODER &= ~(3u << (LED_PIN * 2)); /* clear the 2 mode bits     */
    GPIOA_MODER |=  (1u << (LED_PIN * 2)); /* 01 = general purpose out  */
}

void board_led_toggle(void)
{
    if (GPIOA_ODR & LED_MASK) {
        GPIOA_BSRR = LED_MASK << 16;       /* upper half = reset (LED off) */
    } else {
        GPIOA_BSRR = LED_MASK;             /* lower half = set   (LED on)  */
    }
}

void board_delay_ms(uint32_t ms)
{
    for (volatile uint32_t i = 0; i < ms * ITERS_PER_MS; i++) { }
}
