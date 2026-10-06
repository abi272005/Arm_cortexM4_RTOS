.syntax unified
.cpu cortex-m4
.thumb

.global PendSV_Handler
.extern currentTask
.extern nextTask

.type PendSV_Handler, %function
PendSV_Handler:
    /* Disable interrupts during context switch */
    cpsid i

    /* 1. Read current Task's PSP */
    mrs r0, psp

    /* 2. Save core registers R4-R11 onto current task stack */
    stmdb r0!, {r4-r11}

    /* 3. Save updated SP into currentTask->sp */
    ldr r1, =currentTask
    ldr r1, [r1]
    str r0, [r1]

    /* 4. Update currentTask = nextTask */
    ldr r2, =nextTask
    ldr r2, [r2]
    ldr r3, =currentTask
    str r2, [r3]

    /* 5. Load new task's SP from currentTask->sp */
    ldr r0, [r2]

    /* 6. Restore R4-R11 from new task stack */
    ldmia r0!, {r4-r11}

    /* 7. Update PSP register with new stack pointer */
    msr psp, r0

    /* Re-enable interrupts */
    cpsie i

    /* 8. Exception return to Thread Mode using PSP (EXC_RETURN = 0xFFFFFFFD) */
    ldr lr, =0xFFFFFFFD
    bx lr
