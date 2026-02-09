#include "port.h"

volatile ms_t tick_ms = 0;

uint32_t *init_stack(uint32_t *stack_top, void (*entry)(void *), void *arg)
{
    *(--stack_top) = 0x01000000;
    *(--stack_top) = (uint32_t)entry;
    *(--stack_top) = 0xFFFFFFFD;
    *(--stack_top) = 0;
    *(--stack_top) = 0;
    *(--stack_top) = 0;
    *(--stack_top) = 0;
    *(--stack_top) = (uint32_t)arg;

    stack_top -= 8;

    return stack_top;
}


void systick_init()
{
    SysTick->LOAD = (SystemCoreClock / TICK_HZ) - 1; 
    SysTick->VAL  = 0;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk
                  | SysTick_CTRL_TICKINT_Msk 
                  | SysTick_CTRL_ENABLE_Msk;
    NVIC_SetPriority(SysTick_IRQn, 1);
}


void SysTick_Handler()
{
    tick_ms++;
    SCB->ICSR |= SCB_ICSR_PENDSVSET_Msk;
}

void pendsv_init()
{
    NVIC_SetPriority(PendSV_IRQn, 15);
}

void PendSV_Handler()
{
    __asm volatile
    (
        "cpsid i                        \n"
        "mrs   r0, psp                  \n"

        "stmdb r0!, {r4-r11}            \n"

        "ldr   r1, =current_task        \n"
        "ldr   r2, [r1]                 \n"
        "str   r0, [r2]                 \n"

        "bl    switch_context           \n"

        "ldr   r1, =current_task        \n"
        "ldr   r2, [r1]                 \n"
        "ldr   r0, [r2]                 \n"

        "ldmia r0!, {r4-r11}            \n"

        "msr   psp, r0                  \n"
        "cpsie i                        \n"
        "bx    lr                       \n"
    );
}