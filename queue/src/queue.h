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

#ifndef QUEUE_FREE_VALUE
// Define it if values need to be freed
#define QUEUE_FREE_VALUE(value) ((void)0)
#endif /* QUEUE_FREE_VALUE */


#define DLL_ASSERT QUEUE_ASSERT
#define DLL_MALLOC QUEUE_MALLOC
#define DLL_FREE QUEUE_FREE
#define DLL_PRINT QUEUE_PRINT
#define DLL_FREE_VALUE(value) QUEUE_FREE_VALUE(value)
#include "../../linkedlist/src/dll.h"

/*-----------------------------------------------------------------------------
        constructor
-----------------------------------------------------------------------------*/

#define queue_define(name, item_type) \
    dll_define(name##_inner_dll, item_type); \
    typedef struct name##_queue { \
        name##_inner_dll *item_list; \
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
        (queue)->item_list = NULL; \
        dll_init((queue)->item_list); \
    } while (0)

/*-----------------------------------------------------------------------------
        memory related
-----------------------------------------------------------------------------*/

#define queue_free(queue) \
    do { \
        if ((queue) == NULL) break; \
        dll_free((queue)->item_list); \
        QUEUE_FREE((queue)); \
        /*(queue) = NULL;*/ \
    } while (0)

/*-----------------------------------------------------------------------------
        editing
-----------------------------------------------------------------------------*/

// Append an item to a dynamic array
#define queue_append(queue, item) \
    do { \
        dll_append((queue)->item_list, item); \
    } while (0)

#define queue_pop(queue) \


#endif // QUEUE_H_
