#include "task.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "port.h"

priority_mask_t next_task_ready;
list_t task_ready[MAX_PRIORITIES];
list_t task_delay;

tcb_t* current_task;

tcb_t task_idle_tcb;
char task_idle_name[] = "idle";
const size_t task_idle_stack_size = 1024;
stack_t task_idle_stack[task_idle_stack_size];
void task_idle() { while (true); }
uint8_t priority_idle = MAX_PRIORITIES - 1;
size_t delay_idle = 0;

void kernel_init()
{
    for (size_t i = 0; i < MAX_PRIORITIES; i++)
        init_list(&task_ready[i]);
    
    init_list(&task_delay);

    next_task_ready = 0;

    // init idle
    init_tcb(&task_idle_tcb, task_idle_name,
             task_idle_stack, task_idle_stack_size,
             task_idle, NULL,
             priority_idle, delay_idle);

    systick_init();
    pendsv_init();
}

void tcb_init(tcb_t *tcb, char *task_name,
              stack_t *stack, size_t stack_size, 
              void (*entry)(void *), void *arg,
              priority_t priority, size_t delay)
{
    tcb->stack = stack;
    tcb->stack_top = init_stack(stack[stack_size], entry, arg);
    tcb->priority = priority;
    tcb->current_list = NULL;
    tcb->tick_delay = delay;

    init_list_item(&tcb->item, tcb);
}

bool tcb_cmp_delay(item_t* first_item, item_t* second_item)
{
    tcb_t* first_struct = (tcb_t*)item_get_data(first_item);
    tcb_t* second_struct = (tcb_t*)item_get_data(second_item);
    if (first_struct->tick_delay > second_struct->tick_delay)
        return true;
    return false;
}

void add_task_ready(tcb_t *tcb)
{
    tcb->current_list = &task_ready[tcb->priority];
    push_back(tcb->current_list, &tcb->item);
    next_task_ready |= (1 << tcb->priority);
}

void _create_static_task(tcb_t *tcb, char *task_name,
                         stack_t *stack, size_t stack_size, 
                         void (*entry)(void *), void *arg,
                         priority_t priority, size_t delay)
{
    assert(priority < MAX_PRIORITIES);

    init_tcb(tcb, stack, stack_size, entry, arg, priority, 0);

    add_task_ready(tcb);
}


void create_static_task(tcb_t* tcb, char* task_name,
                        stack_t* stack, size_t stack_size, 
                        void (*entry)(void*), void* arg,
                        priority_t priority)
{
    _create_static_task(tcb, task_name, stack, stack_size, entry, arg, priority, 0);
}

void create_static_task_with_delay(tcb_t* tcb, char* task_name,
                                   stack_t* stack, size_t stack_size, 
                                   void (*entry)(void*), void* arg,
                                   uint8_t priority, size_t delay)
{
    _create_static_task(tcb, task_name, stack, stack_size, entry, arg, priority, delay);
}

void delete_static_task(tcb_t *tcb)
{
    list_erase(tcb->current_list, &tcb->item);
    if (tcb->current_list == &task_ready[tcb->priority] && list_is_empty(&task_ready[tcb->priority]))
        next_task_ready &= ~(1 << tcb->priority);
}

void switch_context()
{
    // delayed 
    while (!list_is_empty(&task_delay) && tick_ms > ((tcb_t*)item_get_data(list_get_first(&task_delay)))->tick_delay)
    {
        item_t* item = list_pop_front(&task_delay);
        add_task_ready((tcb_t*)item_get_data(item));
    }
    current_task = list_get_first(&task_ready[__builtin_ctz(next_task_ready)]);
}

void delay(size_t ms)
{
    item_t* item = list_erase(current_task->current_list, &current_task->item);
    list_insert(&task_delay, item, tcb_cmp_delay);
}