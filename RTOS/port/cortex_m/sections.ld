/* Shared by every Cortex-M board.
 * The board's memory.ld (loaded first) provides:
 *   MEMORY { FLASH, RAM }   and the symbol  _estack
 */

ENTRY(Reset_Handler)

SECTIONS
{
    /* Vector table MUST sit at the very start of flash. The CPU reads
     * word 0 (initial SP) and word 1 (reset vector) from here at boot. */
    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))        /* 16 core entries (port/cortex_m)   */
        KEEP(*(.isr_vector_irq))    /* chip IRQ entries (board, later)   */
        . = ALIGN(4);
    } > FLASH

    .text :
    {
        . = ALIGN(4);
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > FLASH

    /* Initialised globals: they LIVE in RAM at run time, but their
     * starting values are STORED in flash. LOADADDR is that flash copy. */
    _sidata = LOADADDR(.data);

    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT > FLASH

    .bss :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM

    /DISCARD/ : { *(.ARM.exidx*) *(.comment) }
}
