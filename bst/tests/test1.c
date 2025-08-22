#include <stdio.h>
#include <Windows.h>
#include <stdlib.h>

#define CHECK_ALLOC_IMPLEMENTATION
#include "../../safe_alloc/safe_alloc.h"

#define BST_IMPLEMENTATION
#define BST_FREE my_free
#define BST_MALLOC my_malloc
#include "../src/bst.h"

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);

    BST_Node* abr = bst_new('M');
    bst_add_left_value(abr, 'M');

    bst_free(&abr);

    check_leaks();
    
    return 0;
}