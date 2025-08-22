#include <assert.h>
#include <stdio.h>
#include <stdbool.h>

// #define CHECK_ALLOC_VERBOSE
#define CHECK_ALLOC_IMPLEMENTATION
// #define CHECK_ALLOC_VERBOSE
#include "../../safe_alloc/safe_alloc.h"

#define DLL_MALLOC my_malloc
#define DLL_CALLOC my_calloc
#define DLL_FREE my_free
#include "../src/dll.h"

dll_define(Mydll, int);

bool swap_to_prev() {
    return true;
}

int main(void)
{
    Mydll *dll = dll_new(); 
    dll_init(dll);

    dll_adjoin_value(dll, -1);
    dll_adjoin_value(dll, 0);
    dll = dll->next;

    dll_append_value(dll, 1);
    dll_append_value(dll, 2);

    printf("Prev:\n");
    dll_foreach_prev(dll, current) {
        printf("%d\n", *(current->value));
    }

    printf("\nNext:\n");
    dll_foreach_next(dll, current) {
        printf("%d\n", *(current->value));
    }
    
    printf("\nAll:\n");
    dll_foreach_all(dll, current) {
        printf("%d\n", *(current->value));
    }

    dll_free(dll);

    check_leaks();
    return 0;
}
