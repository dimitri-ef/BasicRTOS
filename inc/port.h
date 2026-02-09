#ifndef _PORT_H_
#define _PORT_H_

#include <stdint.h>

#define TICK_HZ 1000

typedef uint32_t ms_t;

extern volatile ms_t tick_ms;

uint32_t *init_stack(uint32_t *stack_top, void (*entry)(void *), void *arg);

void systick_init();
void pendsv_init();


#endif // _PORT_H_