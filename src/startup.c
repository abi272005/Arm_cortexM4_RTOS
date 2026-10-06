#include <stdint.h>

extern void main(void);
extern void PendSV_Handler(void);
extern void SVC_Handler(void);
extern void SysTick_Handler(void);

void Reset_Handler(void) {
    main();
    while(1);
}

void HardFault_Handler(void) {
    /* Trap HardFaults here for debugging */
    while(1);
}

void Default_Handler(void) {
    while(1);
}

__attribute__((section(".isr_vector")))
void (* const g_pfnVectors[])(void) = {
    (void (*)(void))0x20018000, /* Top of Stack */
    Reset_Handler,              /* Reset Handler */
    Default_Handler,            /* NMI Handler */
    HardFault_Handler,          /* HardFault Handler */
    Default_Handler,            /* MemManage Handler */
    Default_Handler,            /* BusFault Handler */
    Default_Handler,            /* UsageFault Handler */
    0, 0, 0, 0,                 /* Reserved */
    SVC_Handler,                /* SVC Vector */
    Default_Handler,            /* Debug Monitor */
    0,                          /* Reserved */
    PendSV_Handler,             /* PendSV Vector */
    SysTick_Handler,            /* SysTick Vector */
};
