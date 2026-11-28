#ifndef LIBCORE_ARRAY_H
#define LIBCORE_ARRAY_H

#include <stddef.h>
#include "libcore.h"

#ifdef __cplusplus
extern "C"
{
#endif

    typedef struct LC_Array LC_Array;

    /* Lifecycle */
    LC_Status lc_array_create(
        LC_Array **out_array,
        size_t element_size);

    void lc_array_destroy(LC_Array *array);

    /* Information */
    size_t lc_array_size(const LC_Array *array);
    size_t lc_array_capacity(const LC_Array *array);

    /* Memory management */
    LC_Status lc_array_reserve(
        LC_Array *array,
        size_t min_capacity);

    /* Element operations */
    LC_Status lc_array_push(
        LC_Array *array,
        const void *element);

    LC_Status lc_array_get(
        const LC_Array *array,
        size_t index,
        void *out_element);

    LC_Status lc_array_set(
        LC_Array *array,
        size_t index,
        const void *element);

    LC_Status lc_array_pop(
        LC_Array *array,
        void *out_element);

    void lc_array_clear(LC_Array *array);

#ifdef __cplusplus
}
#endif

#endif