#ifndef LIBCORE_ARRAY_INTERNAL_H
#define LIBCORE_ARRAY_INTERNAL_H

#include <stddef.h>

struct LC_Array
{
    void *data;
    size_t size;
    size_t capacity;
    size_t element_size;
};

#endif