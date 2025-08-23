/*
Double Linked List.


NOTE: Fonctionnalités clés pour comprendre le code suivant
    1. Fonctionnement d'une boucle for:
        ```
        for (<initialisation>; <état de la boucle>; <mise-à-jour>;) {
            <corps>
        }
        ```
        <=>
        ```
        <initialisation>
        while (<état de la boucle>) {
            <corps>
            <mise-à-jour>
        }
        ```
    2. Conditional (ternary) operator:
        ```
        valeur = <condition> ? <valeur si true> : <valeur si false>
        ```
        <=>
        ```
        if (<condition>) valeur = <valeur si true>
        else valeur = <valeur si false>
        ```
    3. [Comma operator](https://en.wikipedia.org/wiki/Comma_operator)
*/

#ifndef DLL_H_
#define DLL_H_

/*-----------------------------------------------------------------------------
        parameters & settings
-----------------------------------------------------------------------------*/

#include <stdio.h>

#ifndef __GNUC__
#error "DLL need GCC to work properly"
#endif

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

#ifndef DLL_PRINT_VALUE
#define DLL_PRINT_VALUE(value) \
    _Generic((value), \
        int: printf("%d", (value)), \
        float: printf("%ff", (value)), \
        char: printf("'%c'", (value)), \
        char*: printf("\"%s\"", (value)), \
        default: printf("%p", (void*)(value)) \
    )
#endif /* DLL_PRINT_VALUE */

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

#define dll_get_new(dll_type, value_) \
    ({ \
        dll_type* new_dll = DLL_CALLOC(1, sizeof(dll_type)); \
        DLL_ASSERT(new_dll != NULL && "Buy more RAM lol"); /* Tsoding */ \
        new_dll->next = NULL; \
        new_dll->prev = NULL; \
        new_dll->value = DLL_MALLOC(sizeof(typeof(*(new_dll->value)))); \
        DLL_ASSERT(new_dll->value != NULL && "Buy more RAM lol"); /* Tsoding */ \
        *(new_dll->value) = value_; \
        new_dll; \
    })

/*-----------------------------------------------------------------------------
        memory related
-----------------------------------------------------------------------------*/

#define dll_free_single(dll) \
    do { \
        if ((dll) == NULL) break; \
        if ((dll)->value != NULL) { \
            DLL_FREE_VALUE(*((dll)->value)); \
            DLL_FREE((dll)->value); \
        } \
        DLL_FREE(dll); \
        (dll) = NULL; \
    } while (0)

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
        access
-----------------------------------------------------------------------------*/

#define dll_last_obj(dll) \
    ({ \
        DLL_ASSERT((dll) != NULL); \
        typeof(*(dll)) *current = (dll); \
        while (current->next != NULL) { \
            current = current->next; \
            if (current == (dll)) { \
                DLL_PRINT("%s:%d:\n\tYou cannot access a value from a double " \
                    "linked list if it's a cycle : it has no end.", \
                    __FILE__, __LINE__); \
                exit(1); \
            } \
        }; \
        current; \
    })

#define dll_last(dll) \
    *(dll_last_obj(dll)->value)

/*-----------------------------------------------------------------------------
        editing
-----------------------------------------------------------------------------*/

#define dll_adjoin(dll, _value) \
    do { \
        DLL_ASSERT((dll) != NULL); \
        DLL_ASSERT((dll)->next == NULL); \
        if (dll->value == NULL) { \
            dll->value = DLL_MALLOC(sizeof(typeof(*(dll->value)))); \
            DLL_ASSERT(dll->value != NULL && "Buy more RAM lol"); /* Tsoding */ \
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

#define dll_append(dll, _value) \
    do { \
        DLL_ASSERT((dll) != NULL); \
        typeof(*(dll)) *last = dll_last_obj((dll)); \
        dll_adjoin(last, _value); \
    } while (0)

#define dll_disjoin(dll) \
    do { \
        DLL_ASSERT((dll) != NULL); \
        if ((dll)->next != NULL) (dll)->next->prev = NULL; \
        if ((dll)->prev != NULL) (dll)->prev->next = NULL; \
        dll_free_single(dll); \
    } while (0)

#define dll_pop(dll) \
    ({ \
        DLL_ASSERT((dll) != NULL); \
        typeof(*(dll)) *last = dll_last_obj((dll)); \
        typeof(*(dll)->value) last_value = *last->value; \
        dll_disjoin(last); \
        last_value; \
    });

#define dll_remove(dll) \
    do { \
        DLL_ASSERT((dll) != NULL); \
        if ((dll)->next != NULL) (dll)->next->prev = (dll)->prev; \
        if ((dll)->prev != NULL) (dll)->prev->next = (dll)->next; \
        dll_free_single(dll); \
    } while (0)

/*-----------------------------------------------------------------------------
        loop
-----------------------------------------------------------------------------*/

#define dll_foreach_next(dll, item_name) \
    for (typeof(*(dll)) *item_name = (dll); item_name != NULL; item_name = item_name->next)

#define dll_foreach_prev(dll, item_name) \
    for (typeof(*(dll)) *item_name = (dll); item_name != NULL; item_name = item_name->prev)

bool _dll_foreach_is_prev = true;
    
/* "Unordered" foreach for previous and next values around dll.
    It iterates through prev (in reverse order), then gives dll, then iterates through next.*/
#define dll_foreach_unordered(dll, item_name) \
    _dll_foreach_is_prev = true; \
    for ( \
        typeof(*(dll)) *item_name = (dll)->prev; \
        /* Alors Chat-GPT, on peut pas faire ça, hein ? "L'IA c'est l'avenir !" Non, c'est structurellement toujours le passé. */ \
        ((item_name == NULL) ? (_dll_foreach_is_prev ? (_dll_foreach_is_prev = false, item_name = (dll), item_name != NULL) : false) : true); \
        item_name = (_dll_foreach_is_prev ? item_name->prev : item_name->next) \
    )

#define dll_foreach(dll, item_name) \

#endif // DLL_H_

/*

TODO: To add to the API: 
    - dll_display

TODO: when given a cycle, make dll_foreach_*() stop after iterating through every value.

TODO: make the header compatible with C11, by asking for a type instead of using typeof().

    Example:
    ```C
    // C23 and greater
    #if __STDC_VERSION__ >= 202311L 
    #   define dll_init(dll) dll_init_(typeof(*(dll)), dll)
    #else
    #   define dll_init(dll_type, dll) dll_init_(dll_type, dll)
    #endif 
    ```

TODO: make the header compatible with other compiler, by replacing ({}) structures 
    with something else.

NOTE: indexes are relatives: 
    dll => 0
    dll->prev => -1
    dll->next => 1

NOTE: Ideas for the API: 
    - dll_insert(dll, index_, value_)
    - dll_remove_by_index(dll, index_)
    - dll_remove_by_value(dll, value_)
    - dll_get(dll, index_)
*/
