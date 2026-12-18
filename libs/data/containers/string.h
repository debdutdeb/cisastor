#pragma once

#include "array_list.h"
#include "macros.h"
#include <stdint.h>

typedef struct array_list_char string;

// Returns the length of the string
#define string_length(str) array_list_get_length(cast(struct array_list *, str))
// Returns the index of the character in the string
#define string_char_at(str, idx)                                               \
  *array_list_get_char_at(cast(struct array_list_char *, str), idx)
// Adds a character to the end of the string
#define string_append_char(str, c)                                             \
  array_list_append_char(cast(struct array_list_char *, str), c)

// Joins two strings.
// None of the strings are mutated, and are copied instead.
string *string_concat(const string *const str1, const string *const str2);
// Returns a substring starting idx1 till idx2 (exclusive).
string *string_substring(const string *const str, size_t idx1, size_t idx2);

// Same as strcmp from stdlib, but for string type.
int string_cmp(const string *const str1, const string *const str2);

// Creates a new string object.
string *string_create(const char *const c);
// Creates a new string object from an array_list_char.
string *string_from_array_list(struct array_list_char *al);

// Returns the cstring representation null character terminated.
char *string_to_primitive(string *str);

// Returns the exact underlying region without copy.
// Not guaranteed to be null terminated, use string_length along with this
// function or prefer string_to_primitive instead.
char *const string_to_primitive_underlying(string *str);
