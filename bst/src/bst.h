/*
Binary Search Tree

left < value <= right
*/

#ifndef BST_H_
#define BST_H_

#include <stdlib.h>
#include <stdbool.h>
#define SIZE_T_MAX(a, b) (((a) > (b)) ? (a) : (b))

/*-----------------------------------------------------------------------------
        parameters & settings
-----------------------------------------------------------------------------*/

#ifndef BST_DEF
/*
   Goes before declarations and definitions of the nob functions. Useful to `#define BST_DEF static inline`
   if your source code is a single file and you want the compiler to remove unused functions.
*/
#define BST_DEF
#endif /* BST_DEF */

#ifndef BST_ASSERT
#include <assert.h>
#define BST_ASSERT assert
#endif /* BST_ASSERT */

#ifndef BST_MALLOC
#include <stdlib.h>
#define BST_MALLOC malloc
#endif /* BST_MALLOC */

#ifndef BST_FREE
#include <stdlib.h>
#define BST_FREE free
#endif /* BST_FREE */

#ifndef BST_PRINT
#include <stdio.h>
#define BST_PRINT printf
#endif /* BST_PRINT */

/*-----------------------------------------------------------------------------
        value related
-----------------------------------------------------------------------------*/

#ifndef BST_VALUE_TYPE
// Type of BST value
#define BST_VALUE_TYPE char
#endif /* BST_VALUE_TYPE */

#ifndef BST_VALUE_LT
// "Less Than" implementation for BST value (according to its type)
#define BST_VALUE_LT(a, b) a < b
#endif /* BST_VALUE_LT */

#ifndef BST_VALUE_EQ
// "Equal" implementation for BST value (according to its type)
#define BST_VALUE_EQ(a, b) a == b
#endif /* BST_VALUE_EQ */

#ifndef BST_VALUE_LE
/*
   "Less or Equal" implementation for BST value (according to its type)
   Easy way to implement it: `BST_VALUE_LT(a, b) || BST_VALUE_EQ(a, b)`*/
#define BST_VALUE_LE(a, b) a <= b
#endif /* BST_VALUE_EQ */

#ifndef BST_FREE_VALUE
// Define it if values need to be freed
#define BST_FREE_VALUE(value) ((void)0)
#endif /* BST_DO_FREE_VALUES */

#ifdef BST_IMPLEMENTATION

/*-----------------------------------------------------------------------------
        constructor
-----------------------------------------------------------------------------*/

typedef struct BST_Node_inner
{
    struct BST_Node_inner *left;
    BST_VALUE_TYPE value;
    struct BST_Node_inner *right;
} BST_Node;

BST_DEF BST_Node* bst_new(BST_VALUE_TYPE value)
{
    BST_Node *new = BST_MALLOC(sizeof(BST_Node));
    BST_ASSERT(new != NULL && "Buy more RAM lol"); // Tsoding
    new->left = NULL;
    new->value = value;
    new->right = NULL;
    return new;
}

/*-----------------------------------------------------------------------------
        editing
-----------------------------------------------------------------------------*/

BST_DEF void bst_add_left_value(BST_Node *bst, BST_VALUE_TYPE value)
{
    BST_ASSERT(bst != NULL);
    BST_ASSERT(BST_VALUE_LT(value, bst->value));
    bst->left = bst_new(value);
}

BST_DEF void bst_add_right_value(BST_Node *bst, BST_VALUE_TYPE value)
{
    BST_ASSERT(bst != NULL);
    BST_ASSERT(BST_VALUE_LE(bst->value, value));
    bst->right = bst_new(value);
}

BST_DEF void bst_add_value(BST_Node *bst, BST_VALUE_TYPE value)
{
    BST_ASSERT(bst != NULL);
    if (BST_VALUE_LT(value, bst->value)) bst_add_left_value(bst, value);
    else bst_add_right_value(bst, value);
}

BST_DEF void bst_add_left(BST_Node *bst, BST_Node *left)
{
    BST_ASSERT(bst != NULL);
    BST_ASSERT(left != NULL);
    BST_ASSERT(BST_VALUE_LT(left->value, bst->value));
    bst->left = left;
}

BST_DEF void bst_add_right(BST_Node *bst, BST_Node *right)
{
    BST_ASSERT(bst != NULL);
    BST_ASSERT(right != NULL);
    BST_ASSERT(BST_VALUE_LE(bst->value, right->value));
    bst->right = right;
}

BST_DEF void bst_add(BST_Node *bst, BST_Node *other)
{
    BST_ASSERT(bst != NULL);
    BST_ASSERT(other != NULL);
    if (BST_VALUE_LT(other->value, bst->value)) bst_add_left(bst, other);
    else bst_add_right(bst, other);
}

/*-----------------------------------------------------------------------------
        ?
-----------------------------------------------------------------------------*/

// the trunk's height is 1
BST_DEF size_t bst_height(BST_Node *bst)
{
    if (bst == NULL) return 0;
    else {
        return 1 + SIZE_T_MAX(bst_height(bst->left), bst_height(bst->right));
    }
}

// Breadth-First Search <=> Parcours en largeur
BST_DEF size_t bst_bfs(BST_Node *bst)
{
    
}

/*-----------------------------------------------------------------------------
        memory related
-----------------------------------------------------------------------------*/

BST_DEF void bst_free(BST_Node **bst)
{
    if (*bst == NULL || bst == NULL) return;
    bst_free(&(*bst)->left);
    bst_free(&(*bst)->right);
    BST_FREE_VALUE((*bst)->value);
    BST_FREE(*bst);
    *bst = NULL;
}



#endif // BST_IMPLEMENTATION

#endif // BST_H_


/*
Copyright © 2025 Elie Ruggiero

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the “Software”), to deal in
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
of the Software, and to permit persons to whom the Software is furnished to do
so, subject to the following conditions:
The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
