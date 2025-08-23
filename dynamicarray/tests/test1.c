#include <stdio.h>
#include <assert.h>


// #define CHECK_ALLOC_VERBOSE
#define CHECK_ALLOC_IMPLEMENTATION
#include "../../safe_alloc/safe_alloc.h"

#define DA_CALLOC my_calloc
#define DA_REALLOC my_realloc
#define DA_FREE my_free
#include "../src/da.h"

da_define(Numbers, int);

// https://github.com/tsoding/nob.h/blob/v1.23.0/nob.h#L395

int main(void)
{
    Numbers* digits = da_new();
    da_init(digits);

    // da_append
    for (int i = 0; i < 10; ++i) {
        da_append(digits, i);
    }
    da_display(digits, int, "%d");

    // da_last
    assert(da_last(digits) == 9);

    // da_get
    for (int i = 0; i < 10; ++i) {
        assert(da_get(digits, i) == i);
    }

    // pop
    int v = da_pop(digits);
    assert(digits->count == 9);
    assert(v == 9);
    da_display(digits, int, "%d");

    // da_remove
    da_remove(digits, 1);
    assert(digits->count == 8);
    da_display(digits, int, "%d");

    // da_pop_index
    v = da_pop_index(digits, 1);
    assert(digits->count == 7);
    assert(v == 2);
    da_display(digits, int, "%d");

    da_free(digits);
    
    check_leaks();
    return 0;
}
