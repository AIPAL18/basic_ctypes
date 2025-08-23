#include <assert.h>
#include <stdio.h>

// #define CHECK_ALLOC_VERBOSE
#define CHECK_ALLOC_IMPLEMENTATION
#include "../../safe_alloc/safe_alloc.h"

#define STACK_CALLOC my_calloc
#define STACK_REALLOC my_realloc
#define STACK_FREE my_free
#include "../src/stack.h"

stack_define(Mys, int);

int main(void)
{
    Mys* s = stack_new();
    stack_init(s);
    
    stack_append(s, 1);
    
    printf("%d\n", stack_peek(s));

    // printf("Values:\n");
    // da_foreach_auto(s, current) {
    //     printf("%d\n", *current);
    // }
    
    // int ma_valeur = stack_pop(s);

    
    // printf("\nma_valeur: %d\n", ma_valeur);

    // printf("\nValues:\n");
    // da_foreach_auto(s, current) {
    //     printf("%d\n", *current);
    // }
    
    stack_free(s);

    check_leaks();
    return 0;
}
