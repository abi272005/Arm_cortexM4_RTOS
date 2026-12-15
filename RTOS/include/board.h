#ifndef BOARD_H
#define BOARD_H

#include <stdint.h>

/* The contract between the application and ANY board.
 * app/main.c only ever uses these functions, so it never changes
 * when we add or switch boards. */

void board_init(void);                /* clocks, pins: get the LED ready   */
void board_led_toggle(void);          /* flip the user LED                 */
void board_delay_ms(uint32_t ms);     /* crude busy-wait (replaced later)  */

#endif /* BOARD_H */
