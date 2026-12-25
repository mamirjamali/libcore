
#include "libcore/array.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* Internal Structure */

struct LC_Array
{
    void *data;

    size_t size;
    size_t capacity;
    size_t element_size;
};

/*
 * Returns:
 *   0  -> input is external
 *   1  -> input is fully inside valid array data
 *  -1  -> invalid or partially overlapping input
 */
static int lc_array_classify_input(
    const LC_Array *array,
    const void *element)
{
    uintptr_t base = (uintptr_t)array->data;
    uintptr_t input = (uintptr_t)element;

    size_t capacity_bytes =
        array->capacity * array->element_size;

    size_t used_bytes =
        array->size * array->element_size;

    if (array->data == NULL)
        return 0;

    if (input >= base)
    {
        uintptr_t offset = input - base;

        if (offset >= capacity_bytes)
            return 0;

        if (offset > used_bytes)
            return -1;

        if (array->element_size > used_bytes - offset)
            return -1;

        return 1;
    }

    uintptr_t distance = base - input;

    if (distance >= array->element_size)
        return 0;

    return -1;
}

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
    {
        return LC_ERROR_INVALID_ARGUMENT;
    }

    if (min_capacity <= array->capacity)
    {
        return LC_OK;
    }

    /* Check allocation size overflow */
    if (min_capacity > SIZE_MAX / array->element_size)
    {
        return LC_ERROR_OVERFLOW;
    }

    size_t new_capacity = array->capacity;

    if (new_capacity == 0)
    {
        new_capacity = 4;
    }

    /* Grow capacity geometrically */
    while (new_capacity < min_capacity)
    {

        if (new_capacity > SIZE_MAX / 2)
        {
            new_capacity = min_capacity;
            break;
        }

        new_capacity *= 2;
    }

    /* Check the final allocation size */
    if (new_capacity > SIZE_MAX / array->element_size)
    {
        new_capacity = min_capacity;
    }

    size_t new_size = new_capacity * array->element_size;

    void *temp = realloc(array->data, new_size);

    if (temp == NULL)
    {
        return LC_ERROR_OUT_OF_MEMORY;
    }

    array->data = temp;
    array->capacity = new_capacity;

    return LC_OK;
}

/* Element Operations */

LC_Status lc_array_push(LC_Array *array, const void *element)
{
    if (array == NULL || element == NULL)
        return LC_ERROR_INVALID_ARGUMENT;

    if (array->size == SIZE_MAX)
        return LC_ERROR_OVERFLOW;

    int input_type = lc_array_classify_input(array, element);

    if (input_type < 0)
        return LC_ERROR_INVALID_ARGUMENT;

    void *temp = NULL;

    int needs_growth = (array->size == array->capacity);

    /*
     * If input is internal and realloc may occur,
     * preserve the source before growing the array.
     */
    if (input_type == 1 && needs_growth)
    {
        temp = malloc(array->element_size);

        if (temp == NULL)
            return LC_ERROR_OUT_OF_MEMORY;

        memcpy(temp, element, array->element_size);
        element = temp;
    }

    if (needs_growth)
    {
        size_t new_capacity;

        if (array->capacity == 0)
        {
            new_capacity = 4;
        }
        else
        {
            if (array->capacity > SIZE_MAX / 2)
            {
                free(temp);
                return LC_ERROR_OVERFLOW;
            }

            new_capacity = array->capacity * 2;
        }

        LC_Status status =
            lc_array_reserve(array, new_capacity);

        if (status != LC_OK)
        {
            free(temp);
            return status;
        }
    }

    unsigned char *destination =
        (unsigned char *)array->data + array->size * array->element_size;

    if (input_type == 1 && temp == NULL)
    {
        memmove(destination, element, array->element_size);
    }
    else
    {
        memcpy(destination, element, array->element_size);
    }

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
