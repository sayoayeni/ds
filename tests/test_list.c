#include "list.h"

#include <assert.h>
#include <stdio.h>

// DON'T USE PRIVATE VARIABLES!!! you can't anyway

static void test_list_create_returns_list(void) {
    List *l = list_create(sizeof(int)); // create the list
    assert(l != NULL); // ensure that the list is there
    list_destroy(l); // destroy the list
}

static void test_list_create_rejects_zero_size(void) {
    List *l = list_create(0); // create the list
    assert(l == NULL); // ensure that list_create doesn't make a list
    list_destroy(l); // destroy the list
}

static void test_list_destroy_null_is_safe(void) {
    list_destroy(NULL); // if this runs we are good
}

// I added a test_list_destroy_on_empty() but I removed it because
// it's the same stuff in test_list_create_returns_list()

static void test_list_append(void) {
    List *l = list_create(sizeof(int)); // create the list
    assert(l != NULL); // ensure the list is there

    for (int i = 0; i < 100; i++) {
        int rc = list_append(l, &i); // append i 100 times
        assert(rc == 0); // ensure each i works
    }
    assert(list_len(l) == 100); // ensure the length of the list is 100
    list_destroy(l); // destroy the list
}

// I added a test_list_destroy_on_non_empty() but I removed it
// because it is the same test for append

static void tes_list_prepend(void) {
    List *l = list_create(sizeof(int)); // create the list
    assert(l != NULL); // ensure that the list is there

    for (int i = 0; i < 100; i++) {
        int rc = list_prepend(l, &i); // prepend i 100 times
        assert(rc == 0); // ensure each i works
    }

    assert(list_len(l) == 100); // ensure that the length is 100
    list_destroy(l); // destroy the list
}

static void test_list_len_is_zero(void) {
    List *l = list_create(sizeof(int)); // create the list
    assert(l != NULL); // ensure that the list is there

    assert(list_len(l) == 0); // make sure that length is zero
    list_destroy(l); // destroy the list
}

static void test_append_with_prepend(void) {
    List *l = list_create(sizeof(int)); // create the list
    assert(l != NULL); // ensure that the list is there

    int x = 0;
    list_append(l, &x); // append 0
    assert(list_len(l) == 1); // check if the list length is 1

    for (int i = 1; i < 100; i++) {
        int n = -i;
        assert(list_append(l, &i) == 0);
        assert(list_prepend(l, &n) == 0);
    }

    assert(list_len(l) == 199);
    list_destroy(l);
}


int main(void) {
    test_list_create_returns_list();
    test_list_create_rejects_zero_size();
    test_list_destroy_null_is_safe();
    test_list_append();
    tes_list_prepend();
    test_list_len_is_zero();
    test_append_with_prepend();

    printf("All tests passed!");
    return 0;
}