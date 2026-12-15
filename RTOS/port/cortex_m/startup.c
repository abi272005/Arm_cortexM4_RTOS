/* Reset-to-main() path, shared by every Cortex-M board.
 *
 * Power-on sequence:
 *   1. CPU loads SP   from address 0x0 of the vector table (word 0)
 *   2. CPU loads PC   from word 1 of the vector table  -> Reset_Handler
 *   3. Reset_Handler prepares RAM (C's guarantees), then calls main()
 */
#include <stdint.h>

/* Symbols created by the linker script (their ADDRESS is the value). */
extern uint32_t _estack;
extern uint32_t _sidata, _sdata, _edata;
extern uint32_t _sbss, _ebss;

extern int main(void);

typedef void (*vector_t)(void);

void Reset_Handler(void);
void Default_Handler(void);

/* Weak aliases: every handler defaults to Default_Handler, but later
 * (e.g. in the kernel) we can define a real one with the same name
 * and the linker silently prefers it. */
#define WEAK_DEFAULT __attribute__((weak, alias("Default_Handler")))

void NMI_Handler(void)        WEAK_DEFAULT;
void HardFault_Handler(void)  WEAK_DEFAULT;
void MemManage_Handler(void)  WEAK_DEFAULT;
void BusFault_Handler(void)   WEAK_DEFAULT;
void UsageFault_Handler(void) WEAK_DEFAULT;
void SVC_Handler(void)        WEAK_DEFAULT;
void DebugMon_Handler(void)   WEAK_DEFAULT;
void PendSV_Handler(void)     WEAK_DEFAULT;
void SysTick_Handler(void)    WEAK_DEFAULT;

__attribute__((section(".isr_vector"), used))
const vector_t g_core_vectors[16] = {
    (vector_t)(uintptr_t)&_estack,  /*  0: initial stack pointer          */
    Reset_Handler,                  /*  1: reset                          */
    NMI_Handler,                    /*  2                                 */
    HardFault_Handler,              /*  3                                 */
    MemManage_Handler,              /*  4                                 */
    BusFault_Handler,               /*  5                                 */
    UsageFault_Handler,             /*  6                                 */
    0,                              /*  7: reserved (SecureFault on M33)  */
    0, 0, 0,                        /*  8-10: reserved                    */
    SVC_Handler,                    /* 11: supervisor call                */
    DebugMon_Handler,               /* 12                                 */
    0,                              /* 13: reserved                       */
    PendSV_Handler,                 /* 14: our future context switch      */
    SysTick_Handler,                /* 15: our future kernel tick         */
};

void Reset_Handler(void)
{
    /* 1. Copy initial values of .data from flash to RAM. */
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    /* 2. Zero .bss (globals with no initialiser must start as 0). */
    for (dst = &_sbss; dst < &_ebss; ) {
        *dst++ = 0;
    }

    /* 3. Hand over to the application. */
    main();

    /* main() must never return on an embedded system. */
    for (;;) { }
}

void Default_Handler(void)
{
    /* Any unexpected exception lands here. Halt so a debugger can see it. */
    for (;;) { }
}
