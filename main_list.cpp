#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <math.h>

#include "structs.h"
#include "list_dump.h"
#include "list_functions.h"

int main()
{
    List_t list;

    ListInit(&list, 10);
    
    ListAdd(&list, 0, 10);
    ListAdd(&list, 1, 20);
    ListAdd(&list, 1, 30);

    ListDestroy(&list);

    return 0;
}