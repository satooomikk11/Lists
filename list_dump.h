#ifndef LIST_DUMP_H
#define LIST_DUMP_H

#include <stdio.h>

#include "structs.h"

ListErr_t ListDump(List_t *list, const char *filename);
ListErr_t DotGenerateHeader(List_t *list, FILE *filestream);
ListErr_t DotGenerateNode  (List_t *list, FILE *filestream);
ListErr_t DotGenerateEdge  (List_t *list, FILE *filestream);
ListErr_t MakeHTML(List_t *list, FILE *html_file, long timestamp, long microseconds);

#endif //LIST_DUMP_H