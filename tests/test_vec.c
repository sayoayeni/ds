#include "vec.h"

#include <assert.h>
#include <stdio.h>

static void test_create_returns_vec(void) {
    Vec *v = vec_create(sizeof(int));
    assert(v != NULL);
    vec_destroy(v);
}

static void test_create_rejects_zero_size(void) {
    Vec *v = vec_create(0);
    assert(v == NULL);
}

static void test_destroy_null_is_safe(void) {
    vec_destroy(NULL);
}

static void test_vec_length_is_zero(void) {
    Vec *v = vec_create(4);
    assert(vec_len(v) == 0);
    vec_destroy(v);
}

static void test_vec_append(void) {
    Vec *v = vec_create(4);
    int x = 42;
    vec_append(v, &x);
    assert(vec_len(v) == 1);
    vec_destroy(v);
}

static void test_vec_append_grows(void) {
    Vec *v = vec_create(sizeof(int));
    assert(v != NULL);

    for (int i = 0; i < 100; i++) {
        int count = vec_append(v, &i);
        assert(count == 0);
    }

    assert(vec_len(v) == 100);
    vec_destroy(v);
}
int main(void) {
    test_create_returns_vec();
    test_create_rejects_zero_size();
    test_destroy_null_is_safe();
    test_vec_length_is_zero();
    test_vec_append();
    test_vec_append_grows();

    printf("test_vec: all tests passed!\n");
    return 0;
}
