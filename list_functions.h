#ifndef LIST_FUNC_H
#define LIST_FUNC_H

#include "structs.h"

ListErr_t ListVerify (List_t *list);
ListErr_t ListInit   (List_t *list, size_t list_size);
int       ListAdd    (List_t *list, int index, double value);
ListErr_t ListDelete (List_t *list, int index);
ListErr_t ListDestroy(List_t *list);
ListErr_t ListSizeIncrease(List_t *list);

#endif // LIST_FUNC_H