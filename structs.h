#ifndef LIST_H
#define LIST_H

#include <math.h>

#define POIZON -12345

struct List_t
{
    double *data;     // массив значений
    int    *next;     // массив индексов след элементов
    int    *prev;     // массив индексов пред элементов
    int     free;     // первая свободная ячейка
    size_t  capacity; // размер списка
};

enum ListErr_t
{
    LIST_OK = 0,
    LIST_ERR_INSERT,
    LIST_ERR_DELETE,
    LIST_ERR_MEMORY,
    LIST_ERR_PTR,
    LIST_ERR_HEAD,
    LIST_ERR_TAIL,
    LIST_ERR_NEXT,
    LIST_ERR_COMMUNICATION,
    LIST_ERR_FILE,
    LIST_INVALID_PTR
};

#endif //LIST_H