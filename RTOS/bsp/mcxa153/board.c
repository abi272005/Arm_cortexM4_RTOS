/* FRDM-MCXA153: RGB LED, red = P3_12 (active LOW: 0 = on)
 * All register addresses/offsets taken from NXP's MCXA153.xml (SVD). */
#include "board.h"

#define REG32(addr)        (*(volatile uint32_t *)(addr))

/* MRCC: Module Reset and Clock Control. Peripherals start gated OFF. */
#define MRCC0_BASE         0x40091000UL
#define MRCC_GLB_RST1_SET  REG32(MRCC0_BASE + 0x14) /* write 1 = release reset */
#define MRCC_GLB_CC1_SET   REG32(MRCC0_BASE + 0x54) /* write 1 = clock ON      */
#define MRCC_PORT3         (1u << 0)
#define MRCC_GPIO3         (1u << 8)

/* PORT3: pin muxing (what does the physical pin connect to?) */
#define PORT3_BASE         0x400BF000UL
#define PORT3_PCR12        REG32(PORT3_BASE + 0xB0)

/* GPIO3: the actual output logic */
#define GPIO3_BASE         0x40105000UL
#define GPIO3_PSOR         REG32(GPIO3_BASE + 0x44) /* set bits   (pin = 1) */
#define GPIO3_PCOR         REG32(GPIO3_BASE + 0x48) /* clear bits (pin = 0) */
#define GPIO3_PTOR         REG32(GPIO3_BASE + 0x4C) /* toggle bits          */
#define GPIO3_PDDR         REG32(GPIO3_BASE + 0x54) /* direction: 1 = out   */

#define LED_PIN            12u
#define LED_MASK           (1u << LED_PIN)

#define ITERS_PER_MS       15000u   /* rough, tune by eye. See lesson notes. */

void board_init(void)
{
    /* Clock first, then release reset: otherwise register writes
     * go nowhere (or bus-fault). */
    MRCC_GLB_CC1_SET  = MRCC_PORT3 | MRCC_GPIO3;
    MRCC_GLB_RST1_SET = MRCC_PORT3 | MRCC_GPIO3;

    PORT3_PCR12 = 0;               /* MUX = 0 -> plain GPIO function     */

    GPIO3_PSOR = LED_MASK;         /* drive high FIRST = LED off         */
    GPIO3_PDDR |= LED_MASK;        /* THEN make it an output             */
}

void board_led_toggle(void)
{
    GPIO3_PTOR = LED_MASK;         /* hardware toggle, one write         */
}

void board_delay_ms(uint32_t ms)
{
    for (volatile uint32_t i = 0; i < ms * ITERS_PER_MS; i++) { }
}
