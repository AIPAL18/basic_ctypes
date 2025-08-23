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

    queue_append(q, 1);
    queue_append(q, 2);
    queue_append(q, 3);

    printf("Values:\n");
    queue_display(q);
    
    int ma_valeur = queue_pop(q);

    
    printf("\nma_valeur: %d\n", ma_valeur);

    printf("\nValues:\n");
    queue_display(q);
    
    queue_free(q);

    check_leaks();
    return 0;
}
