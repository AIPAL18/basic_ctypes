/*
Dynamic stack.
*/

#ifndef STACK_H_
#define STACK_H_

/*-----------------------------------------------------------------------------
        parameters & settings
-----------------------------------------------------------------------------*/

#ifndef STACK_ASSERT
#include <assert.h>
#define STACK_ASSERT assert
#endif /* STACK_ASSERT */

#ifndef STACK_CALLOC
#include <stdlib.h>
#define STACK_CALLOC calloc
#endif /* STACK_CALLOC */

#ifndef STACK_REALLOC
#include <stdlib.h>
#define STACK_REALLOC realloc
#endif /* STACK_REALLOC */

#ifndef STACK_FREE
#include <stdlib.h>
#define STACK_FREE free
#endif /* STACK_FREE */

#ifndef STACK_PRINT
#include <stdio.h>
#define STACK_PRINT printf
#endif /* STACK_PRINT */

#ifndef STACK_PRINT_VALUE
#define STACK_PRINT_VALUE(value) \
    _Generic((value), \
        int: STACK_PRINT("%d", (value)), \
        float: STACK_PRINT("%ff", (value)), \
        char: STACK_PRINT("'%c'", (value)), \
        char*: STACK_PRINT("\"%s\"", (value)), \
        default: STACK_PRINT("NaN") \
    )
#endif /* STACK_PRINT_VALUE */

#ifndef STACK_FREE_VALUE
// Define it if values need to be freed
#define STACK_FREE_VALUE(value) ((void)0)
#endif /* STACK_FREE_VALUE */

#define DA_ASSERT STACK_ASSERT
#define DA_CALLOC STACK_CALLOC
#define DA_REALLOC STACK_REALLOC
#define DA_FREE STACK_FREE
#define DA_PRINT STACK_PRINT
#include "../../dynamicarray/src/da.h"

/*-----------------------------------------------------------------------------
        constructor
-----------------------------------------------------------------------------*/

#define stack_define(name, item_type) \
    da_define(name, item_type)

#define stack_new() \
    da_new()

#define stack_init(stack) \
    da_init(stack)

/*-----------------------------------------------------------------------------
        memory related
-----------------------------------------------------------------------------*/

#define stack_free(stack) \
    da_free(stack)

/*-----------------------------------------------------------------------------
        access
-----------------------------------------------------------------------------*/

#define stack_peek(stack) \
    da_last(stack)

#define stack_empty(stack) \
    da_empty(stack)

/*-----------------------------------------------------------------------------
        editing
-----------------------------------------------------------------------------*/

#define stack_append(stack, item) \
    da_append(stack, item)

#define stack_pop(stack) \
    da_pop(stack)

/*-----------------------------------------------------------------------------
        loop
-----------------------------------------------------------------------------*/

#define stack_foreach(stack, item_name) \
    da_foreach_auto(stack, item_name)

/*-----------------------------------------------------------------------------
        display
-----------------------------------------------------------------------------*/

#define stack_display(queue) \
    do { \
        if (stack_empty(queue)) { \
            STACK_PRINT("[>\n"); \
            break; \
        } \
        STACK_PRINT("["); \
        stack_foreach(queue, current) { \
            STACK_PRINT_VALUE(*(current->value)); \
            STACK_PRINT(", "); \
        } \
        STACK_PRINT("\b\b>\n"); \
    } while(0)

#endif // STACK_H_
