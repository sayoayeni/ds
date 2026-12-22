#include "list.h"

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// We previously defined a value VEC_INITIAL_CAP in the 
// vec.c. This is not needed here because overflow
// checks are only needed when there is an addition or
// mulitplication before allocating memory.

typedef struct Node Node;
struct Node{
    void *data;
    struct Node *next;
};

struct List {
    struct Node *head;
    struct Node *tail;
    size_t length;
    size_t elem_size;
};

static struct Node *node_create(const void *elem, size_t elem_size);

List *list_create(size_t elem_size){
    // check if elem_size is 0
    if (elem_size == 0) {
        return NULL;
    }

    // allocate memory for the list
    List *l = malloc(sizeof *l);

    // null check for the list
    if (l == NULL) {
        return NULL;
    }

    // we need not allocate memory for head and tail becuase
    // they are pointers which means they automatically got
    // their memory when malloc(sizeof *l) happened
    
    // set head and tail to null
    l->head = NULL;
    l->tail = NULL;

    //set length and elem_size
    l->length = 0;
    l->elem_size = elem_size;

    // return the list
    return l;
}

// destroy undoes EVERY allocation the structure owns over its
// whole or potential lifetime
void list_destroy(List *l){
    // null check for the list
    if (l == NULL) {
        return;
    }

    // store the head of the list
    Node *curr = l->head;

    // loop over each potential node that could have been
    // appended or prepended
    while (curr != NULL) {
        // save the next pointer so that we don't lose
        // the list
        Node *next = curr->next;

        // free the current node's data
        free(curr->data);

        // free the current node
        free(curr);

        // move curr to the next node
        curr = next;
    }

    // after each node has been removed, free the list
    free(l);
}

int list_append(List *l, const void *elem){
    // check if there is an element
    if (elem == NULL) {
        return -1;
    }

    // check if the list is NULL
    if (l == NULL) {
        return -1;
    }

    
}

int list_prepend(List *l, const void *elem){

}

void *list_get(const List *l, size_t i){

}

size_t list_len(const List *l) {
    return l->length;
}

static struct Node *node_create(const void *elem, size_t elem_size) {
    // check if elem_size is 0 and return immediately if it is
    if (elem_size == 0) {
        return NULL;
    }

    // check if elem is NULL and return immediately if it is
    if (elem == NULL) {
        return NULL;
    }

    // create the node and dynamically allocate space in memory for it
    struct Node *n = malloc(sizeof *n);

    // check if n has nothing
    if (n == NULL) {
        return NULL;
    }

    // allocate space for the data inside the node
    n->data = malloc(elem_size);
    if (n->data == NULL) {
        free(n); // undo the initial malloc
        return NULL;
    }

    // put the data into the node
    memcpy(n->data, elem, elem_size);

    // set the pointer to the next node to null since it was just created
    n->next = NULL;

    // return the new node
    return n;
}