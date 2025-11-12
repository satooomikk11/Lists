#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

#include "structs.h"
#include "list_functions.h"
#include "list_dump.h"

const char *file = "graf.dot";

// инициализация списка
ListErr_t ListInit(List_t *list, size_t list_size)
{
    assert(list);

    // выделение памяти под массивы
    list->data = (double *)calloc(list_size, sizeof(double));
    list->next =    (int *)calloc(list_size, sizeof(int));
    list->prev =    (int *)calloc(list_size, sizeof(int));

    if (list->data == NULL || list->next == NULL || list->prev == NULL)
    {
        printf("Calloc не сработал :( \n");
        return LIST_ERR_MEMORY;
    }

    // инициализация нулевых ячеек (фиктивных)
    list->next[0] = 0;
    list->prev[0] = 0;
    list->data[0] = POIZON;

    for (size_t i = 1; i < list_size; i++)
    {
        list->next[i] = (int)i + 1;
        list->prev[i] = -1;
        list->data[i] = POIZON;
    }

    list->next[list_size - 1] = 0;

    // первая свободная ячейка первая
    list->free = 1;
    list->capacity = list_size;

    ListErr_t err = ListVerify(list);
    if (err != LIST_OK)
    {
        return err;
    }
    return LIST_OK;
}

// увеличение размера списка
ListErr_t ListSizeIncrease(List_t *list)
{
    assert(list);

    // увеличиваем в 2 раза
    size_t  new_capacity = list->capacity * 2;
    double *new_data = (double *)realloc(list->data, new_capacity * sizeof(double));
    int    *new_next =    (int *)realloc(list->next, new_capacity * sizeof(int));
    int    *new_prev =    (int *)realloc(list->prev, new_capacity * sizeof(int));
    if (new_data == NULL || new_next == NULL || new_prev == NULL)
    {
        printf("Не сработал realloc\n");
        return LIST_ERR_MEMORY;
    }
    list->data = new_data;
    list->next = new_next;
    list->prev = new_prev;

    int last_free = list->free;

    // находим последнюю свободную ячейку
    while (list->next[last_free] != 0)
    {
        last_free = list->next[last_free];
    }
    for (size_t i = list->capacity; i < new_capacity - 1; ++i)
    {
        list->next[i] = (int)i + 1;
        list->prev[i] = -1;
    }
    list->next[new_capacity - 1] = 0;
    list->prev[new_capacity - 1] = -1;
    list->next[last_free] = (int)list->capacity;

    list->capacity = new_capacity;
    return LIST_OK;
}

// добавление элемента после того, у которого индекс index
int ListAdd(List_t *list, int index, double value)
{
    assert(list != NULL);

    ListDump(list, file);
    ListErr_t err = ListVerify(list);
    if (err != LIST_OK)
    {
        return -1;
    }

    // если нет пустых ячеек -> увеличиваем размер списка
    if (list->free == 0)
    {
        printf("Нет свободного места для вставки\n");
        ListSizeIncrease(list);
    }

    // первая пустая ячейка
    int new_ind = list->free;
    // ячейка, которая была после якорной
    int old_ind = list->next[index];

    // обновление пустой ячейки
    list->free = list->next[new_ind];
    // запись значения
    list->data[new_ind] = value;

    list->next[index]   = new_ind;
    list->next[new_ind] = old_ind;

    list->prev[new_ind] = index;
    list->prev[old_ind] = new_ind;

    err = ListVerify(list);
    if (err != LIST_OK)
    {
        return -1;
    }

    ListDump(list, file);
    return new_ind; // индекс добавленного элемента
}

// удаление элемента
ListErr_t ListDelete(List_t *list, int index)
{
    assert(list);

    ListDump(list, file);
    ListErr_t err = ListVerify(list);
    if (err != LIST_OK)
    {
        return err;
    }

    list->data[index] = POIZON;
    int next_ind = list->next[index];
    int prev_ind = list->prev[index];

    list->next[prev_ind] = next_ind;
    list->prev[next_ind] = prev_ind;

    list->next[index] = list->free;
    list->prev[index] = -1; // типа пустая

    // ячейка из которой удалили теперь ближайшая пустая
    list->free = index;

    err = ListVerify(list);
    if (err != LIST_OK)
    {
        return err;
    }
    ListDump(list, file);

    return LIST_OK;
}

ListErr_t ListVerify(List_t *list)
{
    if (list == NULL)
    {
        return LIST_ERR_PTR;
    }
    if (list->data == NULL || list->next == NULL || list->prev == NULL)
    {
        return LIST_ERR_MEMORY;
    }

    // проверка головы и хвоста
    if (list->next[0] != 0)
    {
        if (list->next[0] >= (int)list->capacity || list->prev[list->next[0]] != 0)
        {
            return LIST_ERR_HEAD;
        }
        if (list->prev[0] >= (int)list->capacity || list->next[list->prev[0]] != 0)
        {
            return LIST_ERR_TAIL;
        }
    }
    else
    {
        if (list->prev[0] != 0)
        {
            return LIST_ERR_TAIL;
        }
    }

    if (list->next[0] != 0)
    {
        int current_ind = list->next[0];
        int cnt = 0;

        while(current_ind != 0 && cnt < (int)list->capacity)
        {
            if (list->next[current_ind] >= (int)list->capacity)
            {
                return LIST_ERR_NEXT;
            }

            if (list->next[current_ind] != 0 && list->prev[list->next[current_ind]] != current_ind)
            {
                return LIST_ERR_COMMUNICATION;
            }
            
            current_ind = list->next[current_ind];
            cnt++;
        }
    }

    return LIST_OK;
}

ListErr_t ListDestroy(List_t *list)
{
    assert(list);

    ListErr_t err = ListVerify(list);
    if (err != LIST_OK)
    {
        return err;
    }
    free(list->data);
    free(list->next);
    free(list->prev);

    list->data = NULL;
    list->next = NULL;
    list->prev = NULL;

    list->free = 0;
    list->capacity = 0;

    return LIST_OK;
}