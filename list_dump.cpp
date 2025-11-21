#include <stdio.h>
#include <assert.h>
#include <time.h>
#include <sys/time.h>

#include "structs.h"
#include "list_dump.h"

// это всё одна большая генерация визуализации

ListErr_t ListDump(List_t *list, const char *filename)
{
    assert(list);

    FILE *file = fopen(filename, "w");
    if (!file)
    {
        return LIST_ERR_FILE;
    }

    DotGenerateHeader(list, file);
    fprintf(file, "\n");
    DotGenerateNode(list, file);
    fprintf(file, "\n");
    DotGenerateEdge(list, file);
    fprintf(file, "}");

    fclose(file);

    char *buffer = (char *)calloc(1024, sizeof(char));
    if (!buffer)
    {
        printf("Calloc не сработал :( \n");
        return LIST_ERR_MEMORY;
    }

    // приходится уточнять до микросекунд, потому что иначе идёт перезапись картинки
    // struct timeval {
    //     time_t      tv_sec;   // секунды (с 1 января 1970 года)
    //     suseconds_t tv_usec;  // микросекунды (0 - 999999)
    // };
    struct timeval tv = {0};
    gettimeofday(&tv, NULL);
    long timestamp    = tv.tv_sec;
    long microseconds = tv.tv_usec;
    
    // сначала записываем в buffer форматированную строку
    sprintf(buffer, "dot -Tpng %s -o png/test%ld_%ld.png", filename, timestamp, microseconds);

    // запуск как бы из терминала, создание файла, преобразование текста в картинку
    // системный вызов
    int status = system(buffer);
    if (status != 0)
    {
        free(buffer);
        return LIST_ERR_FILE;
    }
    
    free(buffer);

    FILE *html_file = fopen("dump.html", "a");
    if (html_file)
    {
        MakeHTML(list, html_file, timestamp, microseconds); 
        fclose(html_file);
    }

    return LIST_OK;
}

// пишем в .dot файл заголовок
ListErr_t DotGenerateHeader(List_t *list, FILE *file)
{
    assert(list);
    assert(file);

    fprintf(file, "digraph List\n{\n");
    fprintf(file, "\trankdir=LR\n");

    return LIST_OK;
}

// рисуем ячейки списка
ListErr_t DotGenerateNode(List_t *list, FILE *file)
{
    assert(list);
    assert(file);

    // сначала отдельно заполняем 0, затем все остальные
    fprintf(file, "\tnode0 [shape=Mrecord, style=\"rounded, filled\", label=\"0 | %g | next=%d | prev=%d\", fillcolor=\"grey\"];\n", list->data[0], list->next[0], list->prev[0]);
    for (size_t i = 1; i < list->capacity; i++) 
    {
        if (list->prev[i] == -1) // пустые  - голубые
        {
            fprintf(file, "\tnode%zu [shape=Mrecord, style=\"rounded, filled\", label=\"%zu | %g | next=%d | prev=%d\", fillcolor=\"blue\"];\n", i, i, list->data[i], list->next[i], list->prev[i]);
        }
        else                     // занятые - розовые
        {
            fprintf(file, "\tnode%zu [shape=Mrecord, style=\"rounded, filled\", label=\"%zu | %g | next=%d | prev=%d\", fillcolor=\"pink\"];\n", i, i, list->data[i], list->next[i], list->prev[i]);
        }
    }

    return LIST_OK;
}

// рисуем стрелочки
ListErr_t DotGenerateEdge(List_t *list, FILE *file)
{
    assert(list);
    assert(file);

    //связи next - красные
    fprintf(file, "\tedge[color=red];\n  ");
    
    fprintf(file, "\tnode0 -> node%d\n  ", list->next[0]);
    for (int i = list->next[0]; i != 0; i = list->next[i])
    { 
        fprintf(file, "\tnode%d -> node%d\n", i, list->next[i]);
        
    }

    // связи prev - серые
    fprintf(file, "\n\tedge[color=gray]\n");

    fprintf(file, "\tnode0 -> node%d\n  ", list->prev[0]);
    for (int i = list->prev[0]; i != 0; i = list->prev[i])
    { 
        fprintf(file, "\tnode%d -> node%d\n", i, list->prev[i]);
    }
    
    // синие - цепочка свободных ячеек
    fprintf(file, "\n\tedge[color=blue]\n");

    if (list->free != 0)
    {
        fprintf(file, "\tnode%d\n", list->free);
        fprintf(file, "\tnode%d [fillcolor=\"lightblue\"]\n", list->free);
        
        // рисуем стрелочки между свободными узлами
        for (int i = list->free; list->next[i] != 0; i = list->next[i])
        {
            fprintf(file, "\tnode%d [fillcolor=\"lightblue\"]\n", list->next[i]);
            fprintf(file, "\tnode%d -> node%d\n", i, list->next[i]);
        }
        
        // последняя свободная ячейка
        int last_free = list->free;
        while (list->next[last_free] != 0)
        {
            last_free = list->next[last_free];
        }
        fprintf(file, "\tnode%d -> node%d\n", last_free, list->next[last_free]);
    }

    return LIST_OK;
}

// запись dump-а в html-файл
ListErr_t MakeHTML(List_t *list, FILE *html_file, long timestamp, long microseconds)
{
    assert(list);
    assert(html_file);
    
    // получаем дату и время из timestamp
    struct tm *timeinfo;
    char time_buffer[80];
    timeinfo = localtime(&timestamp);

    // это красивый вывод времени
    // time_buffer - буфер (массив char), куда запишется результат
    // sizeof(time_buffer) - размер буфера (чтобы не выйти за границы)
    // timeinfo - указатель на структуру tm с временем
    strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
    
    
    fprintf(html_file, "LIST DUMP - %s.%06ld (timestamp: %ld)\n", time_buffer, microseconds, timestamp);
    fprintf(html_file, "<pre>\n<hr>\n    <font size=\"10\"> ");

    fprintf(html_file, "    data : ");
    for (size_t i = 0; i < list->capacity; i++)
    {
        if (i != list->capacity - 1)
        {
            fprintf(html_file, "%g, ", list->data[i]);
        }
        else
        {
            fprintf(html_file, "%g", list->data[i]);
        }
    }
    fprintf(html_file, "\n");
    fprintf(html_file, "    next : ");
    for (size_t i = 0; i < list->capacity; i++)
    {
        if (i != list->capacity - 1)
        {
            fprintf(html_file, "%d, ", list->next[i]);
        }
        else
        {
            fprintf(html_file, "%d", list->next[i]);
        }
    }
    fprintf(html_file, "\n");
    fprintf(html_file, "    prev : ");
    for (size_t i = 0; i < list->capacity; i++)
    {
        if (i != list->capacity - 1)
        {
            fprintf(html_file, "%d, ", list->prev[i]);
        }
        else
        {
            fprintf(html_file, "%d", list->prev[i]);
        }
    }
    fprintf(html_file, "\n");

    fprintf(html_file, "<img src=\"png/test%ld_%ld.png\" width=\"800\">\n\n", timestamp, microseconds);

    return LIST_OK;
}