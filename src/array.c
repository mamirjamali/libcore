
#include "libcore/array.h"
#include "array_internal.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* Forward declarations */

static LC_Status lc_array_next_capacity(
    size_t current_capacity,
    size_t element_size,
    size_t *out_capacity);

/* Lifecycle */

LC_Status lc_array_create(
    LC_Array **out_array,
    size_t element_size)
{
    if (out_array == NULL)
    {
        return LC_ERROR_INVALID_ARGUMENT;
    }

    *out_array = NULL;

    if (element_size == 0)
    {
        return LC_ERROR_INVALID_ARGUMENT;
    }

    LC_Array *array = malloc(sizeof *array);

    if (array == NULL)
    {
        return LC_ERROR_OUT_OF_MEMORY;
    }

    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
    array->element_size = element_size;

    *out_array = array;

    return LC_OK;
}

void lc_array_destroy(LC_Array *array)
{
    if (array == NULL)
    {
        return;
    }

    free(array->data);
    free(array);
}

/* Information */

size_t lc_array_size(const LC_Array *array)
{
    if (array == NULL)
    {
        return 0;
    }

    return array->size;
}

size_t lc_array_capacity(const LC_Array *array)
{
    if (array == NULL)
    {
        return 0;
    }

    return array->capacity;
}

/* Memory Management */

LC_Status lc_array_reserve(
    LC_Array *array,
    size_t min_capacity)
{
    if (array == NULL)
        return LC_ERROR_INVALID_ARGUMENT;

    if (min_capacity <= array->capacity)
        return LC_OK;

    size_t max_capacity =
        SIZE_MAX / array->element_size;

    if (min_capacity > max_capacity)
        return LC_ERROR_OVERFLOW;

    size_t new_capacity = array->capacity;

    while (new_capacity < min_capacity)
    {
        size_t next_capacity;

        LC_Status status = lc_array_next_capacity(
            new_capacity,
            array->element_size,
            &next_capacity);

        if (status != LC_OK)
            return status;

        new_capacity = next_capacity;
    }

    size_t new_size =
        new_capacity * array->element_size;

    void *temp = realloc(array->data, new_size);

    if (temp == NULL)
        return LC_ERROR_OUT_OF_MEMORY;

    array->data = temp;
    array->capacity = new_capacity;

    return LC_OK;
}

/* Element Operations */
static LC_Status lc_array_next_capacity(
    size_t current_capacity,
    size_t element_size,
    size_t *out_capacity)
{
    if (element_size == 0 || out_capacity == NULL)
        return LC_ERROR_INVALID_ARGUMENT;

    size_t max_capacity = SIZE_MAX / element_size;

    if (current_capacity >= max_capacity)
        return LC_ERROR_OVERFLOW;

    size_t new_capacity;

    if (current_capacity == 0)
    {
        new_capacity = max_capacity < 4
                           ? max_capacity
                           : 4;
    }
    else if (current_capacity > max_capacity / 2)
    {
        new_capacity = max_capacity;
    }
    else
    {
        new_capacity = current_capacity * 2;
    }

    if (new_capacity <= current_capacity)
        return LC_ERROR_OVERFLOW;

    *out_capacity = new_capacity;

    return LC_OK;
}

LC_Status lc_array_push(LC_Array *array, const void *element)
{
    if (array == NULL || element == NULL)
        return LC_ERROR_INVALID_ARGUMENT;

    int needs_growth = (array->size == array->capacity);

    void *temp = NULL;

    if (needs_growth)
    {
        temp = malloc(array->element_size);

        if (temp == NULL)
            return LC_ERROR_OUT_OF_MEMORY;

        memmove(temp, element, array->element_size);

        size_t new_capacity;

        LC_Status status = lc_array_next_capacity(
            array->capacity,
            array->element_size,
            &new_capacity);

        if (status != LC_OK)
        {
            free(temp);
            return status;
        }

        status = lc_array_reserve(array, new_capacity);

        if (status != LC_OK)
        {
            free(temp);
            return status;
        }

        element = temp;
    }

    unsigned char *destination =
        (unsigned char *)array->data + array->size * array->element_size;

    memmove(destination, element, array->element_size);

    array->size++;

    free(temp);

    return LC_OK;
}

LC_Status lc_array_get(
    const LC_Array *array,
    size_t index,
    void *out_element)
{
    if (array == NULL || out_element == NULL)
    {
        return LC_ERROR_INVALID_ARGUMENT;
    }

    if (index >= array->size)
    {
        return LC_ERROR_OUT_OF_BOUNDS;
    }

    const unsigned char *source =
        (const unsigned char *)array->data + index * array->element_size;

    memcpy(
        out_element,
        source,
        array->element_size);

    return LC_OK;
}

LC_Status lc_array_set(
    LC_Array *array,
    size_t index,
    const void *element)
{
    if (array == NULL || element == NULL)
    {
        return LC_ERROR_INVALID_ARGUMENT;
    }

    if (index >= array->size)
    {
        return LC_ERROR_OUT_OF_BOUNDS;
    }

    unsigned char *destination =
        (unsigned char *)array->data + index * array->element_size;

    memmove(
        destination,
        element,
        array->element_size);

    return LC_OK;
}

LC_Status lc_array_pop(
    LC_Array *array,
    void *out_element)
{
    if (array == NULL)
    {
        return LC_ERROR_INVALID_ARGUMENT;
    }

    if (array->size == 0)
    {
        return LC_ERROR_OUT_OF_BOUNDS;
    }

    array->size--;

    if (out_element != NULL)
    {

        const unsigned char *source =
            (const unsigned char *)array->data + array->size * array->element_size;

        memcpy(
            out_element,
            source,
            array->element_size);
    }

    return LC_OK;
}

void lc_array_clear(LC_Array *array)
{
    if (array == NULL)
    {
        return;
    }

    array->size = 0;
}
