#include "vec.h"

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define VEC_INTITIAL_CAP 8

struct Vec {
    unsigned char *data;
    size_t length;
    size_t capacity;
    size_t elem_size;
};

// grow function is used to increase the capactiy of the array 
// when it's getting full. This is called dynamic allocation.
// It's O(1) amortized which means the time complexity is
// basically constant over time.

// static int vec_grow(Vec *v); // This is plainly for understanding
static int vec_grow_with_realloc(Vec *v); // This is actually used

Vec *vec_create(size_t elem_size) {
    // Doesn't make sense to make a vector with element size of 0
    if (elem_size == 0) {
        return NULL;
    }
    //If element size was greater it would cause an overflow
    if (elem_size > SIZE_MAX / VEC_INTITIAL_CAP) {
        return NULL;
    }

    //memory allocate the struct itself
    Vec *v = malloc(sizeof *v);
    //basic check if v has nothing
    if (v == NULL) {
        return NULL;
    }
    // memory allocating the element buffer
    v->data = malloc(VEC_INTITIAL_CAP * elem_size);
    if (v->data == NULL) {
        free(v);        // undo the initial malloc
        return NULL;
    }

    v->length = 0;                      // nothing in the vector yet so length is 0
    v->capacity = VEC_INTITIAL_CAP;     // set max amount of elements to the initial cap
    v->elem_size = elem_size;           // set the size of the element

    return v;
}

void vec_destroy(Vec *v) {
    if (v == NULL) {
        return;
    }
    free(v->data);
    free(v);
}

size_t vec_len(const Vec *v) {
    return v->length;
}

// static int vec_grow(Vec *v) {
//     // check if the current capacity could overflow
//     if (v->capacity > SIZE_MAX / 2) {
//         return -1;
//     }

//     // new capacity is usually double the old one
//     size_t new_capacity = v->capacity * 2; // save value of new capacity

//     // check if the new capacity could overflow
//     if (new_capacity > SIZE_MAX / v->elem_size) {
//         return -1;
//     }

//     // allocate the new buffer
//     unsigned char *new_buffer = malloc(new_capacity * v->elem_size);

//     // check if new buffer is NULL
//     if (new_buffer == NULL) {
//         return -1;
//     }

//     // copy all the elements from the old buffer to the new buffer and the size
//     // which is the total number of bytes (length of v * element size of each 
//     // element in v)
//     memcpy(new_buffer, v->data, v->length * v->elem_size);

//     //free the old buffer, for no leaks.
//     free(v->data);
    
//     // new_buffer becomes v's data and the capacity updates as well
//     v->data = new_buffer;
//     v->capacity = new_capacity;

//     return 0;
// }

static int vec_grow_with_realloc(Vec *v) {
    //overflow check for capacity
    if (v->capacity > SIZE_MAX / 2) {
        return -1;
    }

    // make new capacity
    size_t new_capacity = v->capacity * 2;

    // overflow check for the new capacity
    if (new_capacity > SIZE_MAX / v->elem_size) {
        return -1;
    }
    // this realloc combines the malloc of the new buffer, the NULL check for
    // the new buffer, the memcpy, and the free of the old buffer.
    unsigned char* new_buffer = realloc(v->data, new_capacity * v->elem_size);
    if (v->data == NULL) {
        return -1;
    }
    
    // update the old buffer and old capacity.
    v->data = new_buffer;
    v->capacity = new_capacity;

    return 0;
}

int vec_append(Vec *v, const void *elem) {
    // NULL check in case there is no element
    if (elem == NULL) {
        return -1;
    }

    // NULL check in case there is no vector
    if (v == NULL) {
        return -1;
    }

    // dynamically allocate space in case the vector is full
    if (v->length == v->capacity) {
        if (vec_grow_with_realloc(v) != 0) {
            return -1;
        }
    }

    // This is the place at which the element is going to go into
    // v->data + (v->length * v->elem_size);

    // copy the data(elem) into where it's supposed to be (the place in
    // the array) and give the size (the size of any element in the array)
    memcpy(&v->data[v->length * v->elem_size], elem, v->elem_size);

    v->length++;
    return 0;
}

void *vec_get(const Vec *v, size_t i) {
    // NULL check for v
    if (v == NULL) {
        return NULL;
    }

    // check if the index is valid
    if (i >= v->length) {
        return NULL;
    }

    // base + i * sizeof(elem) - CS112!!!
    return v->data + (i * v->elem_size);
}
