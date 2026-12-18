#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "array_list.h"
#include "macros.h"

const size_t default_capacity_growth = 5;

struct array_list *array_list_create(size_t size) {
  return array_list_create_with_capacity(size, default_capacity_growth);
}

struct array_list *array_list_create_with_capacity(size_t size,
                                                   size_t capacity) {
  size_t valid_capacity = capacity ? capacity : default_capacity_growth;
  if (0 != size && valid_capacity > SIZE_MAX / size) {
    return null;
  }
  struct array_list *al = malloc(sizeof(struct array_list));
  if (null == al) {
    return null;
  }
  al->region = malloc(size * valid_capacity);
  if (null == al->region) {
    free(al);
    return null;
  }
  al->length = 0;
  al->element_size = size;
  al->capacity = valid_capacity;
  al->capacity_growth = valid_capacity;
  return al;
}

byte *array_list_get_element_at(struct array_list *al, size_t index) {
  if (al->length <= index) {
    return null;
  }
  return al->region + (index * al->element_size);
}

byte *array_list_append(struct array_list *al, const void *data) {
  size_t current_size = al->element_size * al->length;
  if (al->length == al->capacity) {
    if (al->capacity_growth > SIZE_MAX - al->capacity ||
        (0 != al->element_size &&
         al->capacity + al->capacity_growth > SIZE_MAX / al->element_size)) {
      return null;
    }
    size_t new_size = al->element_size * (al->capacity + al->capacity_growth);

    // data may point inside the current region (e.g. appending an existing
    // element); realloc may move or free it, so remember its offset.
    uintptr_t src = (uintptr_t)data;
    uintptr_t start = (uintptr_t)al->region;
    int aliases = src >= start && src < start + current_size;
    size_t offset = aliases ? (size_t)(src - start) : 0;

    byte *region = realloc(al->region, new_size);
    if (null == region) {
      return null;
    }
    al->region = region;
    al->capacity += al->capacity_growth;
    if (aliases) {
      data = al->region + offset;
    }
  }
  byte *dst = memcpy(al->region + current_size, data, al->element_size);
  ++al->length;
  return dst;
}

size_t array_list_get_length(struct array_list *al) { return al->length; }

size_t array_list_get_capacity(struct array_list *al) { return al->capacity; }

void array_list_destroy(struct array_list *al) {
  if (null == al) {
    return;
  }
  free(al->region);
  free(al);
}
