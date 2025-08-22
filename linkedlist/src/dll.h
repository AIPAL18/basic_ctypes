/*
Double Linked List.
*/

#ifndef DLL_H_
#define DLL_H_

/*-----------------------------------------------------------------------------
        parameters & settings
-----------------------------------------------------------------------------*/

#ifndef DLL_ASSERT
#include <assert.h>
#define DLL_ASSERT assert
#endif /* DLL_ASSERT */

#ifndef DLL_MALLOC
#include <stdlib.h>
#define DLL_MALLOC malloc
#endif /* DLL_MALLOC */

#ifndef DLL_CALLOC
#include <stdlib.h>
#define DLL_CALLOC calloc
#endif /* DLL_CALLOC */

#ifndef DLL_FREE
#include <stdlib.h>
#define DLL_FREE free
#endif /* DLL_FREE */

#ifndef DLL_PRINT
#include <stdio.h>
#define DLL_PRINT printf
#endif /* DLL_PRINT */

#ifndef DLL_FREE_VALUE
// Define it if values need to be freed
#define DLL_FREE_VALUE(value) ((void)0)
#endif /* DLL_DO_FREE_VALUES */

/*-----------------------------------------------------------------------------
        constructor
-----------------------------------------------------------------------------*/

#define dll_define(name, item_type) \
    typedef struct name##_dll { \
        /* We need value to be NULL, to know if it has been initalized. 
        Therefore it is a pointer. */ \
        item_type *value; \
        struct name##_dll *next; \
        struct name##_dll *prev; \
    } name \

#define dll_new() \
    {0}

#define dll_init(dll) \
    do { \
        if ((dll) != NULL) break; \
        (dll) = DLL_CALLOC(1, sizeof(typeof(*(dll)))); \
        DLL_ASSERT((dll) != NULL && "Buy more RAM lol"); /* Tsoding */ \
        (dll)->next = NULL; \
        (dll)->prev = NULL; \
        (dll)->value = NULL; \
    } while (0)

/*-----------------------------------------------------------------------------
        memory related
-----------------------------------------------------------------------------*/

#define dll_free(dll) \
    do { \
        if ((dll) == NULL) break; \
        typeof((dll)) current = (dll)->prev; \
        typeof((dll)) tmp; \
        /*free previous values*/ \
        while (current != NULL) { \
            tmp = current->prev; \
            if (current->value != NULL) { \
                DLL_FREE_VALUE(*(current->value)); \
                DLL_FREE(current->value); \
            } \
            DLL_FREE(current); \
            current = tmp; \
        } \
        current = (dll)->next; \
        /*free next values*/ \
        while (current != NULL) { \
            tmp = current->next; \
            if (current->value != NULL) { \
                DLL_FREE_VALUE(*(current->value)); \
                DLL_FREE(current->value); \
            } \
            DLL_FREE(current); \
            current = tmp; \
        } \
        /*free dll*/ \
        if ((dll)->value != NULL) { \
            DLL_FREE_VALUE(*((dll)->value)); \
            DLL_FREE((dll)->value); \
        } \
        DLL_FREE(dll); \
        (dll) = NULL; \
    } while (0)

/*-----------------------------------------------------------------------------
        editing
-----------------------------------------------------------------------------*/

#define dll_adjoin_value(dll, _value) \
    do { \
        DLL_ASSERT((dll) != NULL); \
        DLL_ASSERT((dll)->next == NULL); \
        if (dll->value == NULL) { \
            dll->value = DLL_MALLOC(sizeof(typeof(*(dll->value)))); \
            *(dll->value) = _value; \
            break; \
        } \
        typeof(*(dll)) *new_dll = DLL_MALLOC(sizeof(typeof(*(dll)))); \
        DLL_ASSERT(new_dll != NULL && "Buy more RAM lol"); /* Tsoding */ \
        new_dll->value = DLL_MALLOC(sizeof(typeof(*(new_dll->value)))); \
        *(new_dll->value) = _value; \
        new_dll->next = NULL; \
        new_dll->prev = (dll); \
        (dll)->next = new_dll; \
        /*(dll) = new_dll;*/ \
    } while (0)

#define dll_append_value(dll, _value) \
    do { \
        DLL_ASSERT((dll) != NULL); \
        typeof(*(dll)) *current = (dll); \
        while (current->next != NULL) { \
            current = current->next; \
            if (current == (dll)) { \
                DLL_PRINT("%s:%d:\n\tYou cannot append a value to a double linked list if it's a cycle, it has no end.", __FILE__, __LINE__); \
                exit(1); \
            } \
        } \
        dll_adjoin_value(current, _value); \
    } while (0)

/*-----------------------------------------------------------------------------
        iteration
-----------------------------------------------------------------------------*/

#define dll_foreach_next(dll, item_name) \
    for (typeof(*(dll)) *item_name = (dll); item_name != NULL; item_name = item_name->next)

#define dll_foreach_prev(dll, item_name) \
    for (typeof(*(dll)) *item_name = (dll); item_name != NULL; item_name = item_name->prev)

// iterate through next, then through prev
#define dll_foreach_all(dll, item_name) \
    typeof(*(dll)) *item_name; \
    bool next; \
    for ( \
        item_name = (dll), next = true; \
        ((item_name == NULL) ? (next ? (next = false, item_name = (dll)->prev, item_name != NULL) : false) : true); \
        item_name = (next ? item_name->next : item_name->prev) \
    )
    
#endif // DLL_H_

/*
TODO: when given a cycle, make dll_foreach_*() stop after iterating through every value.

TODO: make the interface compatible with C11, by asking for a type instead of using typeof()

    Example:
    ```C
    // C23 and greater
    #if __STDC_VERSION__ >= 202311L 
    #   define dll_init(dll) dll_init_(typeof(*(dll)), dll)
    #else
    #   define dll_init(dll_type, dll) dll_init_(dll_type, dll)
    #endif 
    ```
*/
