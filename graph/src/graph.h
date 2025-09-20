/*
Graph.
*/

#ifndef GRAPH_H_
#define GRAPH_H_

#ifndef __GNUC__
#error "GRAPH need GCC to work properly"
#endif

/*-----------------------------------------------------------------------------
        parameters & settings
-----------------------------------------------------------------------------*/

#ifndef GRAPH_ASSERT
#include <assert.h>
#define GRAPH_ASSERT assert
#endif /* GRAPH_ASSERT */

#ifndef GRAPH_MALLOC
#include <stdlib.h>
#define GRAPH_MALLOC malloc
#endif /* GRAPH_MALLOC */

#ifndef GRAPH_FREE
#include <stdlib.h>
#define GRAPH_FREE free
#endif /* GRAPH_FREE */

#ifndef GRAPH_PRINT
#include <stdio.h>
#define GRAPH_PRINT printf
#endif /* GRAPH_PRINT */

/*-----------------------------------------------------------------------------
        constructor
-----------------------------------------------------------------------------*/

#endif // GRAPH_H_
