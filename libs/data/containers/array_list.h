#pragma once

#include <stddef.h>
#include <stdint.h>

#include "iterator.h"
#include "macros.h"

// array_list is a dynamic list like slices are in golang
// accessing elements should be o(1)
// stores untyped data.
struct array_list {
  byte *region;

  size_t capacity;
  size_t length;

  size_t element_size;
  size_t capacity_growth;
};

// array_list_init is to provide type safe functions derived for array_list
// operations. E.g. array_list_init(int); // will provide access to
// array_list_create_int, array_list_get_int_at, etc so no need to cast manually
// and pass sizeofs everywhere; For structs, use typedef like struct foo {
//   int num;
// };
// typedef struct foo foo;
// array_list_init(foo);
//  // now use the expanded functions as so -
// struct array_list *al2 = array_list_create_foo();
// assert(null != al2);
// struct foo f = {.num = 1};
// array_list_append_foo(al2, f);
// f.num = 2;
// array_list_append_foo(al2, f);
// printf("at 1 %d\n", array_list_get_foo_at(al2, 1).num);
// Read examples/array_list.c for more.
#define array_list_init(type)                                                  \
  typedef struct array_list array_list_##type;                                 \
  static inline struct array_list_##type *array_list_##type##_create() {       \
    return cast(struct array_list_##type *, array_list_create(sizeof(type)));  \
  }                                                                            \
                                                                               \
  static inline struct array_list_##type *                                     \
  array_list_##type##_create_with_capacity(size_t capacity) {                  \
    return cast(struct array_list_##type *,                                    \
                array_list_create_with_capacity(sizeof(type), capacity));      \
  }                                                                            \
                                                                               \
  static inline type *array_list_get_##type##_at(struct array_list_##type *al, \
                                                 size_t index) {               \
    return cast(type *, array_list_get_element_at(                             \
                            cast(struct array_list *, al), index));            \
  }                                                                            \
                                                                               \
  static inline type *array_list_append_##type##_ptr(                          \
      struct array_list_##type *al, const type *data) {                        \
    return cast(type *,                                                        \
                array_list_append(cast(struct array_list *, al), data));       \
  }                                                                            \
  static inline type *array_list_append_##type(struct array_list_##type *al,   \
                                               const type data) {              \
    return cast(type *,                                                        \
                array_list_append(cast(struct array_list *, al), &data));      \
  }                                                                            \
  static inline size_t array_list_##type##_get_length(                         \
      struct array_list_##type *al) {                                          \
    return array_list_get_length(cast(struct array_list *, al));               \
  }                                                                            \
  static inline size_t array_list_##type##_get_capacity(                       \
      struct array_list_##type *al) {                                          \
    return array_list_get_capacity(cast(struct array_list *, al));             \
  }                                                                            \
  static inline void array_list_##type##_destroy(                               \
      struct array_list_##type *al) {                                          \
    array_list_destroy(cast(struct array_list *, al));                         \
  }

// Create an array list with size specified, returns NULL if fails
// This is the same as calling array_list_create_with_capacity with capacity set
// to default_capacity_growth
struct array_list *array_list_create(size_t size);
// Create an array list with size and capacity specified, returns NULL if fails.
// A capacity of 0 means default_capacity_growth. Whenever the list is full it
// grows by the initial capacity.
struct array_list *array_list_create_with_capacity(size_t size,
                                                   size_t capacity);
// Destroy the array list and the region in memory it holds. NULL is a no-op.
// The caller's pointer is left dangling; set it to NULL yourself.
void array_list_destroy(struct array_list *al);
// Get an element from array list by index. returns NULL when index is out of
// bounds. An array list may contain NULL as an element, use
// array_list_get_length to validate out of bounds vs NULL as an existing
// element.
byte *array_list_get_element_at(struct array_list *al, size_t index);
// Appends data to array list. Data is not mutated. Data is copied.
// data may point to an element of the same list.
// Returns the address of the new location, or NULL if growing the list fails
// (the list is left unchanged).
// The location of this is not guaranteed to be the same as
// array_list_get_element_at due to resizing behavior.
byte *array_list_append(struct array_list *al, const void *data);
// Returns the current length of the array list
size_t array_list_get_length(struct array_list *al);
// Returns the current capacity of the array list
size_t array_list_get_capacity(struct array_list *al);

array_list_init(int);
array_list_init(char);
