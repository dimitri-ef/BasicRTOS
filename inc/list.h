#ifndef _LIST_H_
#define _LIST_H_

#include <stdbool.h>
#include <stdio.h>

typedef struct item
{
    struct item* next;
    struct item* prev;
    void* data;
} item_t;

void item_init(item_t* item, void* data);
void* item_get_data(item_t* item);
item_t* item_get_next(item_t* item);
item_t* item_get_prev(item_t* item);

typedef struct list
{
    item_t* head;
    item_t* tail;
    size_t size;
} list_t;

void list_init(list_t* list);

void list_push_back(list_t* list, item_t* item);
void list_push_front(list_t* list, item_t* item);
void list_insert(list_t* list, item_t* item, bool (*cmp)(item_t*, item_t*));

item_t* list_pop_back(list_t* list);
item_t* list_pop_front(list_t* list);
item_t* list_erase(list_t* list, item_t* item);

bool list_is_empty(list_t* list);
size_t list_get_size(list_t* list);
item_t* list_get_last(list_t* list);
item_t* list_get_first(list_t* list);

#endif // _LIST_H_