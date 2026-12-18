#include "testing.h"

#include "array_list.h"

#include <string.h>

IT(should_behave_like_normal_array) {
  struct array_list_int *al = array_list_create_int();
  cassert(al != NULL, "failed to create array_list of size 10");
  for (int i = 0; i < 10000; i++) {
    array_list_append_int(al, i);
  }
  int *j;
  for (int i = 0; i < 10000; i++) {
    j = array_list_get_int_at(al, i);
    cassertf(j != NULL, "expected %d got NULL\n", i);
    cassertf(*j == i, "expected %d got %d\n", i, *j);
  }
}

typedef struct foo {
  int prop1;
  long long prop3;
} foo;
array_list_init(foo);

IT(should_behave_like_a_normal_array_for_custom_struct) {
  struct array_list_foo *alf = array_list_create_foo();
  cassert(alf != NULL, "failed to create array_list for foo");
  for (int i = 0; i < 10000; i++) {
    foo f = {.prop1 = i, .prop3 = i};
    array_list_append_foo(alf, f);
  }
  for (int i = 0; i < 10000; i++) {
    foo *f = array_list_get_foo_at(alf, i);
    if (f == NULL || f->prop1 != i || f->prop3 != i) {
      failf("invalid value at index %d for foo array list\n", i);
    }
  }
}

IT(should_be_created_with_custom_capacity) {
  struct array_list_int *al = array_list_create_int_with_capacity(10);
  cassert(al != NULL, "failed to create array_list with capacity 10");
  cassert(array_list_get_capacity((struct array_list *)al) == 10,
          "expected capacity 10");
  cassert(array_list_get_length((struct array_list *)al) == 0,
          "expected length 0");
}

IT(should_return_null_for_out_of_bounds_index) {
  struct array_list_int *al = array_list_create_int();
  cassert(array_list_get_int_at(al, 0) == NULL,
          "expected NULL for empty list index 0");
  cassert(array_list_get_int_at(al, -1) == NULL,
          "expected NULL for negative index");

  array_list_append_int(al, 42);
  cassert(array_list_get_int_at(al, 0) != NULL,
          "expected non-NULL for valid index 0");
  cassert(array_list_get_int_at(al, 1) == NULL,
          "expected NULL for index 1 (length 1)");
}

IT(should_reallocate_correctly) {
  size_t initial_capacity = 2;
  struct array_list_int *al =
      array_list_create_int_with_capacity(initial_capacity);
  cassert(array_list_get_capacity((struct array_list *)al) == initial_capacity,
          "initial capacity mismatch");

  array_list_append_int(al, 1);
  array_list_append_int(al, 2);
  cassert(array_list_get_length((struct array_list *)al) == 2,
          "length should be 2");
  cassert(array_list_get_capacity((struct array_list *)al) == 2,
          "capacity should still be 2");

  // This should trigger reallocation
  array_list_append_int(al, 3);
  cassert(array_list_get_length((struct array_list *)al) == 3,
          "length should be 3");
  // capacity growth happens with what is passed
  cassert(array_list_get_capacity((struct array_list *)al) == 4,
          "capacity should be 4 after realloc");

  for (int i = 0; i < 3; i++) {
    int *v = array_list_get_int_at(al, i);
    cassertf(v != NULL && *v == i + 1, "element %d mismatch\n", i);
  }
}

IT(should_handle_empty_list_operations) {
  struct array_list_int *al = array_list_create_int_with_capacity(0);
  cassert(al != NULL, "failed to create array_list with capacity 0");
  cassert(array_list_get_length((struct array_list *)al) == 0,
          "length should be 0");

  extern const size_t default_capacity_growth;
  size_t current_capacity = array_list_get_capacity((struct array_list *)al);
  cassertf(current_capacity == default_capacity_growth,
           "expected capacity to default %zu, but got %zu\n",
           default_capacity_growth, current_capacity);
}

IT(should_handle_many_reallocations) {
  struct array_list_int *al = array_list_create_int_with_capacity(1);
  int num_elements = 1000;
  for (int i = 0; i < num_elements; i++) {
    array_list_append_int(al, i);
  }
  cassert(array_list_get_length((struct array_list *)al) ==
              (uint32_t)num_elements,
          "length mismatch after many reallocs");
  for (int i = 0; i < num_elements; i++) {
    int *v = array_list_get_int_at(al, i);
    cassertf(v != NULL && *v == i, "data corruption at index %d", i);
  }
}

typedef struct large_struct {
  char data[1024];
  int id;
} large_struct;
array_list_init(large_struct);

IT(should_handle_large_elements) {
  struct array_list_large_struct *al = array_list_create_large_struct();
  int num_elements = 100;
  for (int i = 0; i < num_elements; i++) {
    large_struct ls = {.id = i};
    memset(ls.data, i % 256, sizeof(ls.data));
    array_list_append_large_struct(al, ls);
  }

  cassert(array_list_get_length((struct array_list *)al) ==
              (uint32_t)num_elements,
          "length mismatch for large elements");
  for (int i = 0; i < num_elements; i++) {
    large_struct *ls = array_list_get_large_struct_at(al, i);
    cassertf(ls != NULL && ls->id == i, "id mismatch at index %d", i);
    for (size_t j = 0; j < sizeof(ls->data); j++) {
      if (ls->data[j] != (char)(i % 256)) {
        failf("data corruption at index %d, byte %zu", i, j);
      }
    }
  }
}

IT(should_return_pointer_to_appended_element) {
  struct array_list_int *al = array_list_create_int();
  int val = 42;
  int *appended = array_list_append_int(al, val);
  cassert(appended != NULL, "append should return non-null pointer");
  cassert(*appended == val, "appended value mismatch");

  int *retrieved = array_list_get_int_at(al, 0);
  cassert(appended == retrieved,
          "pointer returned by append should match pointer from get");
}

IT(should_handle_maximum_capacity_growth) {
  // This is more of a stress test for realloc logic with small increments
  struct array_list_int *al = array_list_create_int_with_capacity(0);
  // NOTE
  // changing test after a refactor of code, so not changing how I create the
  // array_list to begin with
  extern const size_t default_capacity_growth;
  for (int i = 0; i < 50; i++) {
    array_list_append_int(al, i);
    // Capacity should grow by 5 each time it's full
    // 5 -> 10 -> 15 ...
    size_t expected_cap =
        ((i / default_capacity_growth) + 1) * default_capacity_growth;
    size_t current_cap = array_list_get_capacity((struct array_list *)al);
    cassertf(current_cap == expected_cap,
             "unexpected capacity at index %d, expected %zu got %zu\n", i,
             expected_cap, current_cap);
  }
}

IT(should_append_to_list_created_with_zero_capacity) {
  struct array_list_int *al = array_list_create_int_with_capacity(0);
  cassert(al != NULL, "failed to create array_list with capacity 0");
  cassert(array_list_append_int(al, 100) != NULL, "append failed");
  int *v = array_list_get_int_at(al, 0);
  cassert(v != NULL && *v == 100, "element 0 mismatch");
  array_list_destroy((struct array_list *)al);
}

IT(should_append_own_element_while_growing) {
  // capacity 1: the second append reallocates while data points into the list
  struct array_list_int *al = array_list_create_int_with_capacity(1);
  cassert(al != NULL, "failed to create array_list with capacity 1");
  array_list_append_int(al, 7);
  for (int i = 1; i < 100; i++) {
    int *first = array_list_get_int_at(al, 0);
    cassert(array_list_append_int_ptr(al, first) != NULL, "append failed");
  }
  for (int i = 0; i < 100; i++) {
    int *v = array_list_get_int_at(al, i);
    cassertf(v != NULL && *v == 7, "element %d mismatch\n", i);
  }
  array_list_destroy((struct array_list *)al);
}

IT(should_destroy_list_and_accept_null) {
  struct array_list_int *al = array_list_create_int();
  cassert(al != NULL, "failed to create array_list");
  array_list_append_int(al, 1);
  array_list_destroy((struct array_list *)al);
  array_list_destroy(NULL);
}
