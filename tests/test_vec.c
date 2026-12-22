#include "vec.h"

#include <assert.h>
#include <stdio.h>

static void test_create_returns_vec(void) {
    Vec *v = vec_create(sizeof(int)); // create vec with elem_size sizeof(int) which is usually 4
    assert(v != NULL); // ensure that the vector is there
    vec_destroy(v); // delete the vector
}

static void test_create_rejects_zero_size(void) {
    Vec *v = vec_create(0); // create the vector with elem_size 0
    assert(v == NULL); // ensure that the vector isn't created because vec_create refused to make one
    vec_destroy(v); // delete the vector
}

static void test_destroy_null_is_safe(void) {
    vec_destroy(NULL); // as long as this runs we're good
}

static void test_vec_len_is_zero(void) {
    Vec *v = vec_create(sizeof(int)); // create a vector
    assert(v != NULL); // null
    assert(vec_len(v) == 0); // ensure that the legnth is zero because there are no elements yet
    vec_destroy(v); // delete the vector
}

static void test_vec_append(void) {
    Vec *v = vec_create(sizeof(int)); // create a vector
    assert(v != NULL); // NULL check for v
    int x = 42; // initialize some value
    int rc = vec_append(v, &x); // append the value to the vector

    assert(rc == 0); // check that the return value is correct (check that append works)
    assert(vec_len(v) == 1); // ensure that length is 1

    assert(vec_append(NULL, &x) == -1); // ensure append doesn't work if there is no vector
    assert(vec_append(v, NULL) == -1); // ensure append doesn't work is there is no value to append
    vec_destroy(v); // delete the vector
}

static void test_vec_append_grows(void) {
    Vec *v = vec_create(sizeof(int)); // create a vector
    assert(v != NULL);  // null check for the vector

    for (int i = 0; i < 100; i++) {
        int rc = vec_append(v, &i); // 100 values appended to the vector values 0-99
        assert(rc == 0); // 0 means it worked so check with every value
    }

    assert(vec_len(v) == 100); // ensure that the length is 100
    vec_destroy(v); // delete the vector
}

static void test_vec_get(void) {
    Vec *v = vec_create(sizeof(int)); // create the vector
    assert(v != NULL); // null check for v

    for (int i = 0; i < 100; i++) {
        assert(vec_append(v, &i) == 0); // append and ensure they work
    }

    for (int i = 0; i < 100; i++) {
        int *p = vec_get(v, i); // store the pointer of each get
        assert(p != NULL); // ensure that the get is not NULL
        assert(*p == i); // ensure that the value stored at index i is i
    }

    assert(vec_get(v, 100) == NULL); // ensure get doesn't reference anything outside the length
    assert(vec_get(v, 1000) == NULL); // same check as above, just bigger
    assert(vec_get(NULL, 0) == NULL); // ensure get doesn't work with no v

    vec_destroy(v); // delete the vector
}
int main(void) {
    test_create_returns_vec();
    test_create_rejects_zero_size();
    test_destroy_null_is_safe();
    test_vec_len_is_zero();
    test_vec_append();
    test_vec_append_grows();
    test_vec_get();

    printf("test_vec: all tests passed!\n");
    return 0;
}
