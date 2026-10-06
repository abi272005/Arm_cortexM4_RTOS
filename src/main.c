#include <stdint.h>

/* Hardware Register Definitions */
#define SCB_ICSR           (*((volatile uint32_t *)0xE000ED04))
#define SCB_ICSR_PENDSV    (1 << 28)

#define SYSTICK_CTRL       (*((volatile uint32_t *)0xE000E010))
#define SYSTICK_LOAD       (*((volatile uint32_t *)0xE000E014))
#define SYSTICK_VAL        (*((volatile uint32_t *)0xE000E018))

#define SYSTICK_CLK_SRC    (1 << 2)
#define SYSTICK_INT_EN     (1 << 1)
#define SYSTICK_ENABLE     (1 << 0)

#define MAX_TASKS          4
#define STACK_SIZE         256

typedef struct {
    uint32_t *sp;
} TCB_t;

/* Task Table & Kernel State */
TCB_t g_taskTable[MAX_TASKS];
uint8_t g_taskCount = 0;
uint8_t g_currentTaskIdx = 0;

TCB_t *currentTask = 0;
TCB_t *nextTask = 0;

/* User Task Stacks */
__attribute__((aligned(8))) uint32_t stackTask1[STACK_SIZE];
__attribute__((aligned(8))) uint32_t stackTask2[STACK_SIZE];
__attribute__((aligned(8))) uint32_t stackTask3[STACK_SIZE];

/* Continuous Task Loops */
void Task1(void) {
    volatile uint32_t count1 = 0;
    while(1) {
        count1++;
    }
}

void Task2(void) {
    volatile uint32_t count2 = 0;
    while(1) {
        count2++;
    }
}

void Task3(void) {
    volatile uint32_t count3 = 0;
    while(1) {
        count3++;
    }
}

/* Generalized Task Frame Initialization */
int MyRTOS_TaskCreate(void (*taskFunc)(void), uint32_t *stackArray, uint32_t stackSize) {
    if (g_taskCount >= MAX_TASKS) return -1;

    TCB_t *tcb = &g_taskTable[g_taskCount];
    
    /* Ensure Top of Stack is strictly 8-byte aligned */
    uint32_t *sp = &stackArray[stackSize];
    sp = (uint32_t *)((uint32_t)sp & ~0x7);

    /* Hardware frame */
    *(--sp) = 0x01000000;          /* xPSR (Thumb State) */
    *(--sp) = (uint32_t)taskFunc;  /* PC (Task Entry) */
    *(--sp) = 0xFFFFFFFD;          /* LR */
    *(--sp) = 0x12121212;          /* R12 */
    *(--sp) = 0x03030303;          /* R3 */
    *(--sp) = 0x02020202;          /* R2 */
    *(--sp) = 0x01010101;          /* R1 */
    *(--sp) = 0x00000000;          /* R0 */

    /* Software frame */
    *(--sp) = 0x11111111;          /* R11 */
    *(--sp) = 0x10101010;          /* R10 */
    *(--sp) = 0x09090909;          /* R9 */
    *(--sp) = 0x08080808;          /* R8 */
    *(--sp) = 0x07070707;          /* R7 */
    *(--sp) = 0x06060606;          /* R6 */
    *(--sp) = 0x05050505;          /* R5 */
    *(--sp) = 0x04040404;          /* R4 */

    tcb->sp = sp;
    g_taskCount++;
    return 0;
}

/* Round-Robin Scheduler Callback */
void vTaskSwitchContext(void) {
    g_currentTaskIdx = (g_currentTaskIdx + 1) % g_taskCount;
    nextTask = &g_taskTable[g_currentTaskIdx];
}

/* SysTick Interrupt Handler */
void SysTick_Handler(void) {
    vTaskSwitchContext();
    SCB_ICSR |= SCB_ICSR_PENDSV;
}

/* SysTick Hardware Timer Setup */
void SysTick_Init(uint32_t ticks) {
    SYSTICK_LOAD = ticks - 1;
    SYSTICK_VAL  = 0;
    SYSTICK_CTRL = SYSTICK_CLK_SRC | SYSTICK_INT_EN | SYSTICK_ENABLE;
}

/* Launch RTOS */
void Start_First_Task(void) {
    __asm volatile (
        "ldr r0, =currentTask \n"
        "ldr r0, [r0]         \n"
        "ldr r0, [r0]         \n"
        "msr psp, r0          \n"
        "mov r0, #2           \n"
        "msr control, r0      \n"
        "isb                  \n"
        "svc #0               \n"
    );
}

void SVC_Handler(void) {
    __asm volatile (
        "mrs r0, psp          \n"
        "ldmia r0!, {r4-r11}  \n"
        "msr psp, r0          \n"
        "ldr lr, =0xFFFFFFFD  \n"
        "bx lr                \n"
    );
}

int main(void) {
    /* Dynamically Register 3 Independent Tasks */
    MyRTOS_TaskCreate(Task1, stackTask1, STACK_SIZE);
    MyRTOS_TaskCreate(Task2, stackTask2, STACK_SIZE);
    MyRTOS_TaskCreate(Task3, stackTask3, STACK_SIZE);

    currentTask = &g_taskTable[0];
    nextTask    = &g_taskTable[0];

    /* Initialize SysTick (160000 ticks = 10ms at 16MHz) */
    SysTick_Init(160000);

    /* Launch RTOS */
    Start_First_Task();

    while(1);
}
