#ifndef LIST_H
#define LIST_H

#include <stddef.h>

typedef struct List List;

List *list_create(size_t elem_size);
void list_destroy(List *l);
int list_append(List *l, const void *elem);
int list_prepend(List *l, const void *elem);
void *list_get(const List *l, size_t i);
size_t list_len(const List *l);
#endif