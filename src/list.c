#include "list.h"

#include <stddef.h>
#include <assert.h>

// function for item_t

void item_init(item_t* item, void* data)
{
    assert(item != NULL);
    assert(data != NULL);

    item->next = NULL;
    item->prev = NULL;
    item->data = data;
}

void* item_get_data(item_t* item)
{
    assert(item != NULL);
    assert(item->data != NULL);

    return item->data;
}

item_t* item_get_next(item_t* item)
{
    assert(item != NULL);
    
    return item->next;
}

item_t* item_get_prev(item_t* item)
{
    assert(item != NULL);
    
    return item->prev;
}

// function for list_t

void list_init(list_t* list)
{
    assert(list != NULL);

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

void list_push_back(list_t* list, item_t* item)
{
    assert(list != NULL);
    assert(item != NULL);

    if (!list->head && !list->tail) // Empty list
    {
        list->head = item;
        list->tail = item;
    }
    else
    {
        list->tail->next = item;
        item->prev = list->tail;
        list->tail = item;
    }
    list->size++;
}

void list_push_front(list_t* list, item_t* item)
{
    assert(list != NULL);
    assert(item != NULL);

    if (!list->head && !list->tail) // Empty list
    {
        list->head = item;
        list->tail = item;
    }
    else
    {
        item->next = list->head;
        list->head->prev = item;
        list->head = item;
    }
    list->size++;
}

void list_insert(list_t* list, item_t* item, bool (*cmp)(item_t*, item_t*))
{
    assert(list != NULL);
    assert(item != NULL);
    assert(cmp != NULL);

    if (!list->head && !list->tail) // Empty list
        return list_push_front(list, item);
    
    for (item_t* item_it = list_get_first(list); item_it; item_it = item_get_next(item_it))
    {
        if (cmp(item_it, item))
        {
            if (list->head == item_it)          // Insert front
                return list_push_front(list, item);
            else                                // Insert middle
            {
                item_it->prev->next = item;
                item->prev = item_it->prev;
                item->next = item_it;
                item_it->prev = item;
                list->size++;
                return;
            }
        }
    }
    return list_push_back(list, item);               // Insert back
}

item_t* list_pop_back(list_t* list)
{
    assert(list != NULL);

    if (!list->head && !list->tail) // Empty list
        return NULL;

    
    item_t* item_pop = list->tail;
    list->tail = list->tail->prev;
    list->tail->next = NULL;
    list->size--;

    return item_pop;
}

item_t* list_pop_front(list_t* list)
{
    assert(list != NULL);

    if (!list->head && !list->tail) // Empty list
        return NULL;

    item_t* item_pop = list->head;
    list->head = list->head->next;
    list->head->prev = NULL;
    list->size--;

    return item_pop;
}

item_t* list_erase(list_t* list, item_t* item)
{
    assert(list != NULL);
    assert(item != NULL);

    if (!list->head && !list->tail) // Empty list
        return NULL;
    
    for (item_t* item_it = list_get_first(list); item_it; item_it = item_get_next(item_it))
    {
        if (item_it == item)
        {
            if (list->head == item_it)
                return list_pop_front(list);
            else if (list->tail == item_it)
                return list_pop_back(list);
            else
            {
                item_it->prev->next = item_it->next;
                item_it->next->prev = item_it->prev;
                list->size--;
                return item_it;
            }
        }
    }

    return NULL;
}

bool list_is_empty(list_t* list)
{
    assert(list != NULL);
    return list->size == 0;
}

size_t list_get_size(list_t* list)
{
    assert(list != NULL);
    return list->size;
}

item_t* list_get_last(list_t* list)
{
    assert(list != NULL);
    return list->tail;
}

item_t* list_get_first(list_t* list)
{
    assert(list != NULL);
    return list->head;
}