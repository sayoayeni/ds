#ifndef VEC_H
#define VEC_H
#include <stddef.h>

typedef struct Vec Vec;

Vec *vec_create(size_t elem_size);
void vec_destroy(Vec *v);
int vec_append(Vec *v, const void *elem);
void *vec_get(const Vec *v, size_t i);
size_t vec_len(const Vec *v);

#endif
