#include <stdio.h>
#include <string.h>
#include <assert.h>

#include "list.h"

typedef struct test_struct
{
    item_t item;
    int cmp;
} test_struct_t;

void test_struct_init(test_struct_t* test_struct, int cmp)
{
    test_struct->cmp = cmp;
    item_init(&test_struct->item, (void*)test_struct);
}

bool test_struct_cmp_delay(item_t* first_item, item_t* second_item)
{
    test_struct_t* first_struct = (test_struct_t*)item_get_data(first_item);
    test_struct_t* second_struct = (test_struct_t*)item_get_data(second_item);
    if (first_struct->cmp > second_struct->cmp)
        return true;
    return false;
}

void list_print(list_t *list)
{
    printf("list -----------------------\n");
    printf("  size = %ld\n", list->size);
    printf("  head = %p\n", list->head);
    printf("  tail = %p\n", list->tail);
    printf("----------------------------\n");

    for (item_t* item_it = list_get_first(list); item_it; item_it = item_get_next(item_it))
    {
        printf("\t |\n");
        printf("\t V\n");
        printf("item -----------------------\n");
        printf("  self = %p\n", item_it);
        printf("  next = %p\n", item_get_next(item_it));
        printf("  prev = %p\n", item_get_prev(item_it));
        printf("  data.cmp = %d\n", ((test_struct_t*)item_get_data(item_it))->cmp);
        printf("----------------------------\n");
    }
}

void test_empty_list()
{
    list_t list;
    list_init(&list);

    assert(list_get_first(&list) == NULL);
    assert(list_get_last(&list) == NULL);
    assert(list_get_size(&list) == 0);
}

void test_empty_item()
{
    test_struct_t test_struct;
    test_struct_init(&test_struct, 0);

    assert(item_get_next(&test_struct.item) == NULL);
    assert(item_get_prev(&test_struct.item) == NULL);
    assert(item_get_data(&test_struct.item) == (void*)&test_struct);
}

void test_push_back_one()
{
    list_t list;
    list_init(&list);

    test_struct_t test_struct;
    test_struct_init(&test_struct, 0);

    list_push_back(&list, &test_struct.item);

    assert(list_get_first(&list) == &test_struct.item);
    assert(list_get_last(&list) == &test_struct.item);
    assert(list_get_size(&list) == 1);
}

void test_push_back_multiple()
{
    list_t list;
    list_init(&list);

    size_t N = 100;
    item_t* items[N];
    test_struct_t test_structs[N];
    for (size_t i = 0; i < N; i++)
    {
        test_struct_init(&test_structs[i], i);

        list_push_back(&list, &test_structs[i].item);
        items[i] = &test_structs[i].item;
    }

    size_t i = 0;
    for (item_t* item_it = list_get_first(&list); item_get_next(item_it); item_it = item_get_next(item_it))
        assert(item_it == items[i++]);
    
    assert(list_get_first(&list) == items[0]);
    assert(list_get_last(&list) == items[N-1]);
    assert(list_get_size(&list) == N);
}

void test_push_front_one()
{
    list_t list;
    list_init(&list);

    test_struct_t test_struct;
    test_struct_init(&test_struct, 0);

    list_push_front(&list, &test_struct.item);

    assert(list_get_first(&list) == &test_struct.item);
    assert(list_get_last(&list) == &test_struct.item);
    assert(list_get_size(&list) == 1);
}

void test_push_front_multiple()
{
    list_t list;
    list_init(&list);

    size_t N = 5;
    item_t* items[N];
    test_struct_t test_structs[N];
    for (size_t i = 0; i < N; i++)
    {
        test_struct_init(&test_structs[i], i);

        list_push_front(&list, &test_structs[i].item);
        items[i] = &test_structs[i].item;
    }

    size_t i = 0;
    for (item_t* item_it = list_get_first(&list); item_get_next(item_it); item_it = item_get_next(item_it))
        assert(item_it == items[N-i++-1]);

    assert(list_get_first(&list) == items[N-1]);
    assert(list_get_last(&list) == items[0]);
    assert(list_get_size(&list) == N);
}

void test_insert_one()
{
    list_t list;
    list_init(&list);

    test_struct_t test_struct;
    test_struct_init(&test_struct, 0);

    list_insert(&list, &test_struct.item, test_struct_cmp_delay);

    assert(list_get_first(&list) == &test_struct.item);
    assert(list_get_last(&list) == &test_struct.item);
    assert(list_get_size(&list) == 1);
}

// void test_insert_multiple()
// {
//     list_t list;
//     list_init(&list);

//     size_t N = 5;
//     item_t* items[N];
//     test_struct_t datas[N];
//     size_t cmps[] = { 2, 4, 1, 3, 0 };
//     for (size_t i = 0; i < N; i++)
//     {
//         init_test_data(&datas[i], cmps[i]);

//         list_insert(&list, &datas[i].item, cmp);
//         items[cmps[i]] = &datas[i].item;
//     }

//     size_t i = 0;
//     for (item_t* item_it = list_get_first(&list); item_get_next(item_it); item_it = item_get_next(item_it))
//         cmp_list_item(item_it, items[i++]);

//     cmp_list_head(&list, items[0]);
//     cmp_list_tail(&list, items[N-1]);

//     cmp_list_size(&list, 5);
// }

int list_test(const char* test_name)
{
    if (strcmp(test_name, "test_empty_list") == 0)
        test_empty_list();
    else if (strcmp(test_name, "test_empty_item") == 0)
        test_empty_item();
    else if (strcmp(test_name, "test_push_back_one") == 0)
        test_push_back_one();
    else if (strcmp(test_name, "test_push_back_multiple") == 0)
        test_push_back_multiple();
    else if (strcmp(test_name, "test_push_front_one") == 0)
        test_push_front_one();
    else if (strcmp(test_name, "test_push_front_multiple") == 0)
        test_push_front_multiple();
    else if (strcmp(test_name, "test_insert_one") == 0)
        test_insert_one();
    // else if (strcmp(test_name, "test_insert_multiple") == 0)
    //     test_insert_multiple();
    return 0;
}