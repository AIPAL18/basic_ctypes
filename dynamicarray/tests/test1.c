#include "../src/da.h"

#include <assert.h>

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
    da_display(int, "%d", digits);

    // da_get_last
    assert(da_get_last(digits) == 9);

    // da_get
    for (int i = 0; i < 10; ++i) {
        assert(da_get(digits, i) == i);
    }

    // pop
    int v = da_pop(digits);
    assert(digits->count == 9);
    assert(v == 9);
    da_display(int, "%d", digits);

    // da_remove
    da_remove(digits, 1);
    assert(digits->count == 8);
    da_display(int, "%d", digits);

    // da_pop_index
    v = da_pop_index(digits, 1);
    assert(digits->count == 7);
    assert(v == 2);
    da_display(int, "%d", digits);

    da_free(digits);
    
    return 0;
}
