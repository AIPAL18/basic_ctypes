#include <assert.h>
#include <stdio.h>

// #define CHECK_ALLOC_VERBOSE
#define CHECK_ALLOC_IMPLEMENTATION
#include "../../safe_alloc/safe_alloc.h"

#define QUEUE_MALLOC my_malloc
#define QUEUE_FREE my_free
#include "../src/queue.h"

queue_define(Myq, int);

int main(void)
{
    Myq* q = queue_new();
    queue_init(q);
    
    dll_adjoin_value(q->item_list, 2);
    dll_adjoin_value(q->item_list, 3);

    printf("%p\n", (void*)q->item_list);
    
    queue_free(q);

    check_leaks();
    return 0;
}
