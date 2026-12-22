#include "list.h"

#include <assert.h>
#include <stdio.h>

static void test_list_create_returns_list(void) {
    List *l = list_create(sizeof(int)); // create the list
    assert(l != NULL); // ensure that the vector is there
    list_destroy(l); // destroy the vector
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

static void test_list_destroy_on_non_empty(void) {

}

static void test_list_len(void) {
    
}

int main(void) {
    test_list_create_returns_list();
    test_list_create_rejects_zero_size();
    test_list_destroy_null_is_safe();
    test_list_destroy_on_non_empty();

    printf("All tests passed!");
    return 0;
}