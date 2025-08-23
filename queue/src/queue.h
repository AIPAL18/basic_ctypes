/*
Dynamic queue.
*/

#ifndef QUEUE_H_
#define QUEUE_H_

/*-----------------------------------------------------------------------------
        parameters & settings
-----------------------------------------------------------------------------*/

#ifndef QUEUE_ASSERT
#include <assert.h>
#define QUEUE_ASSERT assert
#endif /* QUEUE_ASSERT */

#ifndef QUEUE_MALLOC
#include <stdlib.h>
#define QUEUE_MALLOC malloc
#endif /* QUEUE_MALLOC */

#ifndef QUEUE_FREE
#include <stdlib.h>
#define QUEUE_FREE free
#endif /* QUEUE_FREE */

#ifndef QUEUE_PRINT
#include <stdio.h>
#define QUEUE_PRINT printf
#endif /* QUEUE_PRINT */

#ifndef QUEUE_PRINT_VALUE
#define QUEUE_PRINT_VALUE(value) \
    _Generic((value), \
        int: QUEUE_PRINT("%d", (value)), \
        float: QUEUE_PRINT("%ff", (value)), \
        char: QUEUE_PRINT("'%c'", (value)), \
        char*: QUEUE_PRINT("\"%s\"", (value)), \
        default: QUEUE_PRINT("NaN") \
    )
#endif /* QUEUE_PRINT_VALUE */

#ifndef QUEUE_FREE_VALUE
// Define it if values need to be freed
#define QUEUE_FREE_VALUE(value) ((void)0)
#endif /* QUEUE_FREE_VALUE */

#define DLL_ASSERT QUEUE_ASSERT
#define DLL_MALLOC QUEUE_MALLOC
#define DLL_FREE QUEUE_FREE
#define DLL_PRINT QUEUE_PRINT
#define DLL_PRINT_VALUE(value) QUEUE_PRINT_VALUE(value)
#define DLL_FREE_VALUE(value) QUEUE_FREE_VALUE(value)
#include "../../linkedlist/src/dll.h"

/*-----------------------------------------------------------------------------
        constructor
-----------------------------------------------------------------------------*/

#define queue_define(name, item_type) \
    dll_define(name##_inner_dll, item_type); \
    typedef struct name##_queue { \
        name##_inner_dll *head; \
        name##_inner_dll *tail; \
    } name

#define queue_new() \
    {0}
    
#define queue_init(queue) \
    do { \
        QUEUE_ASSERT((queue) == NULL); \
        (queue) = QUEUE_MALLOC(sizeof(typeof(*(queue)))); \
        QUEUE_ASSERT((queue) != NULL && "Buy more RAM lol"); /* Tsoding */ \
        (queue)->tail = NULL; \
        (queue)->head = NULL; \
    } while (0)

/*-----------------------------------------------------------------------------
        memory related
-----------------------------------------------------------------------------*/

#define queue_free(queue) \
    do { \
        if ((queue) == NULL) break; \
        dll_free((queue)->tail); \
        (queue)->head = NULL; \
        QUEUE_FREE((queue)); \
        /*(queue) = NULL;*/ \
    } while (0)

/*-----------------------------------------------------------------------------
        access
-----------------------------------------------------------------------------*/

#define queue_empty(queue) \
    /* Pour des questions de sécurité on fait un AND. Normalement, une seul 
    condition suffit*/ \
    ((queue)->tail == NULL && (queue->head) == NULL)

/*-----------------------------------------------------------------------------
        editing
-----------------------------------------------------------------------------*/

// Append a value
#define queue_append(queue, value_) \
    do { \
        typeof((queue)->tail) new_tail = dll_get_new(typeof(*((queue)->tail)), value_); \
        if ((queue)->tail == NULL) { \
            (queue)->tail = new_tail; \
            (queue)->head = new_tail; \
            break; \
        } \
        (queue)->tail->prev = new_tail; \
        new_tail->next = (queue)->tail; \
        (queue)->tail = new_tail; \
    } while (0)

#define queue_pop(queue) \
    ({ \
        QUEUE_ASSERT((queue)->head != NULL); \
        typeof((queue)->head) new_head = (queue)->head->prev; \
        typeof(*((queue)->head->value)) value_ = *((queue)->head->value); \
        dll_disjoin((queue)->head); \
        (queue)->head = new_head; \
        if ((queue)->head == NULL) (queue)->tail = NULL; \
        value_; \
    })

/*-----------------------------------------------------------------------------
        loop
-----------------------------------------------------------------------------*/

#define queue_foreach(queue, item_name) \
    dll_foreach_next((queue)->tail, item_name)

/*-----------------------------------------------------------------------------
        display
-----------------------------------------------------------------------------*/

#define queue_display(queue) \
    do { \
        if (queue_empty(queue)) { \
            QUEUE_PRINT("[>\n"); \
            break; \
        } \
        QUEUE_PRINT("["); \
        queue_foreach(queue, current) { \
            QUEUE_PRINT_VALUE(*(current->value)); \
            QUEUE_PRINT(", "); \
        } \
        QUEUE_PRINT("\b\b>\n"); \
    } while(0)

#endif // QUEUE_H_

/*
TODO: to add to the API
    - peek
*/
