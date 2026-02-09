#ifndef _TASK_H_
#define _TASK_H_

#include "list.h"

#define MAX_PRIORITIES 32

typedef uint32_t priority_mask_t;
typedef uint8_t priority_t;
typedef uint32_t stack_t;

typedef struct task
{
    char *name;
    stack_t* stack;
    stack_t* stack_top;
    priority_t priority;
    size_t tick_delay;
    list_t *current_list;
    item_t item;
} tcb_t;

void create_static_task(tcb_t* tcb, char* task_name,
                        stack_t* stack, size_t stack_size, 
                        void (*entry)(void*), void* arg,
                        priority_t priority);
void create_static_task_with_delay(tcb_t* tcb, char* task_name,
                                   stack_t* stack, size_t stack_size, 
                                   void (*entry)(void*), void* arg,
                                   priority_t priority, size_t delay);
void delete_static_task(tcb_t *tcb);
void delay(size_t ms);

#endif // _TASK_H_