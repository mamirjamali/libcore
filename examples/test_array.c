#include "../src/array_internal.h"
#include "libcore/array.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define ASSERT(condition)                    \
    do                                       \
    {                                        \
        if (!(condition))                    \
        {                                    \
            printf("FAILED: %s (line %d)\n", \
                   #condition, __LINE__);    \
            return 0;                        \
        }                                    \
    } while (0)

static int test_push_first_element(void)
{
    LC_Array *array = NULL;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    int value = 42;

    ASSERT(lc_array_push(array, &value) == LC_OK);
    ASSERT(lc_array_size(array) == 1);
    ASSERT(lc_array_capacity(array) == 4);

    int result = 0;

    ASSERT(lc_array_get(array, 0, &result) == LC_OK);
    ASSERT(result == 42);

    lc_array_destroy(array);
    return 1;
}

static int test_push_multiple_elements(void)
{
    LC_Array *array = NULL;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    for (int i = 1; i <= 4; i++)
    {
        int value = i * 10;

        ASSERT(lc_array_push(array, &value) == LC_OK);
    }

    ASSERT(lc_array_size(array) == 4);
    ASSERT(lc_array_capacity(array) == 4);

    for (size_t i = 0; i < 4; i++)
    {
        int result = 0;

        ASSERT(lc_array_get(array, i, &result) == LC_OK);
        ASSERT(result == (int)((i + 1) * 10));
    }

    lc_array_destroy(array);
    return 1;
}

static int test_push_duplicate_values(void)
{
    LC_Array *array = NULL;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    int value = 50;

    ASSERT(lc_array_push(array, &value) == LC_OK);
    ASSERT(lc_array_push(array, &value) == LC_OK);
    ASSERT(lc_array_push(array, &value) == LC_OK);

    ASSERT(lc_array_size(array) == 3);

    for (size_t i = 0; i < 3; i++)
    {
        int result = 0;

        ASSERT(lc_array_get(array, i, &result) == LC_OK);
        ASSERT(result == 50);
    }

    lc_array_destroy(array);
    return 1;
}

static int test_push_growth(void)
{
    LC_Array *array = NULL;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    for (int i = 1; i <= 5; i++)
    {
        int value = i;

        ASSERT(lc_array_push(array, &value) == LC_OK);
    }

    ASSERT(lc_array_size(array) == 5);
    ASSERT(lc_array_capacity(array) == 8);

    lc_array_destroy(array);
    return 1;
}

static int test_push_preserves_data(void)
{
    LC_Array *array = NULL;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    for (int i = 1; i <= 5; i++)
    {
        int value = i * 100;

        ASSERT(lc_array_push(array, &value) == LC_OK);
    }

    for (size_t i = 0; i < 5; i++)
    {
        int result = 0;

        ASSERT(lc_array_get(array, i, &result) == LC_OK);
        ASSERT(result == (int)((i + 1) * 100));
    }

    lc_array_destroy(array);
    return 1;
}

static int test_push_null_array(void)
{
    int value = 10;

    ASSERT(
        lc_array_push(NULL, &value) ==
        LC_ERROR_INVALID_ARGUMENT);

    return 1;
}

static int test_push_null_element(void)
{
    LC_Array *array = NULL;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    ASSERT(
        lc_array_push(array, NULL) ==
        LC_ERROR_INVALID_ARGUMENT);

    ASSERT(lc_array_size(array) == 0);

    lc_array_destroy(array);
    return 1;
}

static void run_test(const char *name, int (*test_function)(void))
{
    printf("Running: %s ... ", name);

    if (test_function())
    {
        printf("PASS\n");
    }
    else
    {
        printf("FAIL\n");
    }
}
static int test_reserve_empty_array(void)
{
    LC_Array *array = NULL;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);
    ASSERT(lc_array_size(array) == 0);
    ASSERT(lc_array_capacity(array) == 0);

    ASSERT(lc_array_reserve(array, 10) == LC_OK);

    ASSERT(lc_array_size(array) == 0);
    ASSERT(lc_array_capacity(array) >= 10);

    lc_array_destroy(array);
    return 1;
}

static int test_reserve_smaller_capacity(void)
{
    LC_Array *array = NULL;
    int value = 42;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);
    ASSERT(lc_array_push(array, &value) == LC_OK);

    size_t old_capacity = lc_array_capacity(array);

    ASSERT(lc_array_reserve(array, 2) == LC_OK);
    ASSERT(lc_array_capacity(array) == old_capacity);
    ASSERT(lc_array_size(array) == 1);

    lc_array_destroy(array);
    return 1;
}

static int test_reserve_preserves_data(void)
{
    LC_Array *array = NULL;
    int values[] = {10, 20, 30};

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    for (size_t i = 0; i < 3; i++)
        ASSERT(lc_array_push(array, &values[i]) == LC_OK);

    ASSERT(lc_array_reserve(array, 20) == LC_OK);

    for (size_t i = 0; i < 3; i++)
    {
        int result = 0;

        ASSERT(lc_array_get(array, i, &result) == LC_OK);
        ASSERT(result == values[i]);
    }

    ASSERT(lc_array_size(array) == 3);
    ASSERT(lc_array_capacity(array) >= 20);

    lc_array_destroy(array);
    return 1;
}

static int test_reserve_zero(void)
{
    LC_Array *array = NULL;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    ASSERT(lc_array_reserve(array, 0) == LC_OK);
    ASSERT(lc_array_size(array) == 0);
    ASSERT(lc_array_capacity(array) == 0);

    lc_array_destroy(array);
    return 1;
}

static int test_reserve_null_array(void)
{
    ASSERT(lc_array_reserve(NULL, 10) == LC_ERROR_INVALID_ARGUMENT);
    return 1;
}

static int test_get_first_element(void)
{
    LC_Array *array = NULL;
    int value = 42;
    int result = 0;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);
    ASSERT(lc_array_push(array, &value) == LC_OK);

    ASSERT(lc_array_get(array, 0, &result) == LC_OK);
    ASSERT(result == 42);

    lc_array_destroy(array);
    return 1;
}

static int test_get_middle_element(void)
{
    LC_Array *array = NULL;
    int values[] = {10, 20, 30, 40};
    int result = 0;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    for (size_t i = 0; i < 4; i++)
        ASSERT(lc_array_push(array, &values[i]) == LC_OK);

    ASSERT(lc_array_get(array, 2, &result) == LC_OK);
    ASSERT(result == 30);

    lc_array_destroy(array);
    return 1;
}

static int test_get_last_element(void)
{
    LC_Array *array = NULL;
    int values[] = {10, 20, 30};
    int result = 0;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    for (size_t i = 0; i < 3; i++)
        ASSERT(lc_array_push(array, &values[i]) == LC_OK);

    ASSERT(lc_array_get(array, 2, &result) == LC_OK);
    ASSERT(result == 30);

    lc_array_destroy(array);
    return 1;
}

static int test_get_out_of_bounds(void)
{
    LC_Array *array = NULL;
    int value = 42;
    int result = 0;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);
    ASSERT(lc_array_push(array, &value) == LC_OK);

    ASSERT(lc_array_get(array, 1, &result) == LC_ERROR_OUT_OF_BOUNDS);

    lc_array_destroy(array);
    return 1;
}

static int test_get_empty_array(void)
{
    LC_Array *array = NULL;
    int result = 0;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    ASSERT(lc_array_get(array, 0, &result) == LC_ERROR_OUT_OF_BOUNDS);

    lc_array_destroy(array);
    return 1;
}

static int test_get_null_arguments(void)
{
    LC_Array *array = NULL;
    int result = 0;

    ASSERT(lc_array_get(NULL, 0, &result) == LC_ERROR_INVALID_ARGUMENT);

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    ASSERT(lc_array_get(array, 0, NULL) == LC_ERROR_INVALID_ARGUMENT);

    lc_array_destroy(array);
    return 1;
}

static int test_set_first_element(void)
{
    LC_Array *array = NULL;
    int value = 10;
    int new_value = 99;
    int result = 0;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);
    ASSERT(lc_array_push(array, &value) == LC_OK);

    ASSERT(lc_array_set(array, 0, &new_value) == LC_OK);
    ASSERT(lc_array_get(array, 0, &result) == LC_OK);
    ASSERT(result == 99);

    lc_array_destroy(array);
    return 1;
}

static int test_set_middle_element(void)
{
    LC_Array *array = NULL;
    int values[] = {10, 20, 30, 40};
    int new_value = 99;
    int result = 0;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    for (size_t i = 0; i < 4; i++)
        ASSERT(lc_array_push(array, &values[i]) == LC_OK);

    ASSERT(lc_array_set(array, 2, &new_value) == LC_OK);
    ASSERT(lc_array_get(array, 2, &result) == LC_OK);
    ASSERT(result == 99);

    ASSERT(lc_array_size(array) == 4);

    lc_array_destroy(array);
    return 1;
}

static int test_set_last_element(void)
{
    LC_Array *array = NULL;
    int values[] = {10, 20, 30};
    int new_value = 77;
    int result = 0;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    for (size_t i = 0; i < 3; i++)
        ASSERT(lc_array_push(array, &values[i]) == LC_OK);

    ASSERT(lc_array_set(array, 2, &new_value) == LC_OK);
    ASSERT(lc_array_get(array, 2, &result) == LC_OK);
    ASSERT(result == 77);

    lc_array_destroy(array);
    return 1;
}

static int test_set_out_of_bounds(void)
{
    LC_Array *array = NULL;
    int value = 10;
    int new_value = 99;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);
    ASSERT(lc_array_push(array, &value) == LC_OK);

    ASSERT(lc_array_set(array, 1, &new_value) == LC_ERROR_OUT_OF_BOUNDS);

    ASSERT(lc_array_size(array) == 1);

    lc_array_destroy(array);
    return 1;
}

static int test_set_empty_array(void)
{
    LC_Array *array = NULL;
    int value = 99;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    ASSERT(lc_array_set(array, 0, &value) == LC_ERROR_OUT_OF_BOUNDS);

    lc_array_destroy(array);
    return 1;
}

static int test_set_null_arguments(void)
{
    LC_Array *array = NULL;
    int value = 99;

    ASSERT(lc_array_set(NULL, 0, &value) == LC_ERROR_INVALID_ARGUMENT);

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    ASSERT(lc_array_set(array, 0, NULL) == LC_ERROR_INVALID_ARGUMENT);

    lc_array_destroy(array);
    return 1;
}

static int test_set_preserves_metadata(void)
{
    LC_Array *array = NULL;
    int values[] = {10, 20, 30};
    int new_value = 100;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    for (size_t i = 0; i < 3; i++)
        ASSERT(lc_array_push(array, &values[i]) == LC_OK);

    size_t old_size = lc_array_size(array);
    size_t old_capacity = lc_array_capacity(array);

    ASSERT(lc_array_set(array, 1, &new_value) == LC_OK);

    ASSERT(lc_array_size(array) == old_size);
    ASSERT(lc_array_capacity(array) == old_capacity);

    lc_array_destroy(array);
    return 1;
}

static int test_pop_last_element(void)
{
    LC_Array *array = NULL;
    int values[] = {10, 20, 30};
    int result = 0;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    for (size_t i = 0; i < 3; i++)
        ASSERT(lc_array_push(array, &values[i]) == LC_OK);

    ASSERT(lc_array_pop(array, &result) == LC_OK);

    ASSERT(result == 30);
    ASSERT(lc_array_size(array) == 2);

    lc_array_destroy(array);
    return 1;
}

static int test_pop_multiple_elements(void)
{
    LC_Array *array = NULL;
    int values[] = {10, 20, 30};
    int result = 0;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    for (size_t i = 0; i < 3; i++)
        ASSERT(lc_array_push(array, &values[i]) == LC_OK);

    ASSERT(lc_array_pop(array, &result) == LC_OK);
    ASSERT(result == 30);

    ASSERT(lc_array_pop(array, &result) == LC_OK);
    ASSERT(result == 20);

    ASSERT(lc_array_pop(array, &result) == LC_OK);
    ASSERT(result == 10);

    ASSERT(lc_array_size(array) == 0);

    lc_array_destroy(array);
    return 1;
}

static int test_pop_without_output(void)
{
    LC_Array *array = NULL;
    int value = 42;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);
    ASSERT(lc_array_push(array, &value) == LC_OK);

    ASSERT(lc_array_pop(array, NULL) == LC_OK);
    ASSERT(lc_array_size(array) == 0);

    lc_array_destroy(array);
    return 1;
}

static int test_pop_empty_array(void)
{
    LC_Array *array = NULL;
    int result = 0;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    ASSERT(lc_array_pop(array, &result) == LC_ERROR_OUT_OF_BOUNDS);

    ASSERT(lc_array_size(array) == 0);

    lc_array_destroy(array);
    return 1;
}

static int test_pop_null_array(void)
{
    int result = 0;

    ASSERT(lc_array_pop(NULL, &result) == LC_ERROR_INVALID_ARGUMENT);

    return 1;
}

static int test_pop_preserves_capacity(void)
{
    LC_Array *array = NULL;
    int values[] = {10, 20, 30};
    int result = 0;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    for (size_t i = 0; i < 3; i++)
        ASSERT(lc_array_push(array, &values[i]) == LC_OK);

    size_t old_capacity = lc_array_capacity(array);

    ASSERT(lc_array_pop(array, &result) == LC_OK);

    ASSERT(lc_array_capacity(array) == old_capacity);
    ASSERT(lc_array_size(array) == 2);

    lc_array_destroy(array);
    return 1;
}

static int test_pop_preserves_remaining_elements(void)
{
    LC_Array *array = NULL;
    int values[] = {10, 20, 30};
    int result = 0;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    for (size_t i = 0; i < 3; i++)
        ASSERT(lc_array_push(array, &values[i]) == LC_OK);

    ASSERT(lc_array_pop(array, &result) == LC_OK);

    ASSERT(lc_array_get(array, 0, &result) == LC_OK);
    ASSERT(result == 10);

    ASSERT(lc_array_get(array, 1, &result) == LC_OK);
    ASSERT(result == 20);

    lc_array_destroy(array);
    return 1;
}

static int test_clear_array(void)
{
    LC_Array *array = NULL;
    int values[] = {10, 20, 30};

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    for (size_t i = 0; i < 3; i++)
        ASSERT(lc_array_push(array, &values[i]) == LC_OK);

    size_t old_capacity = lc_array_capacity(array);

    lc_array_clear(array);

    ASSERT(lc_array_size(array) == 0);
    ASSERT(lc_array_capacity(array) == old_capacity);

    lc_array_destroy(array);
    return 1;
}

static int test_clear_empty_array(void)
{
    LC_Array *array = NULL;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    lc_array_clear(array);

    ASSERT(lc_array_size(array) == 0);
    ASSERT(lc_array_capacity(array) == 0);

    lc_array_destroy(array);
    return 1;
}

static int test_clear_null_array(void)
{
    lc_array_clear(NULL);
    return 1;
}

static int test_clear_and_reuse(void)
{
    LC_Array *array = NULL;
    int first = 10;
    int second = 99;
    int result = 0;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);
    ASSERT(lc_array_push(array, &first) == LC_OK);

    size_t old_capacity = lc_array_capacity(array);

    lc_array_clear(array);

    ASSERT(lc_array_push(array, &second) == LC_OK);

    ASSERT(lc_array_get(array, 0, &result) == LC_OK);
    ASSERT(result == 99);

    ASSERT(lc_array_size(array) == 1);
    ASSERT(lc_array_capacity(array) == old_capacity);

    lc_array_destroy(array);
    return 1;
}

static int test_create_zero_element_size(void)
{
    LC_Array *array = NULL;

    ASSERT(lc_array_create(&array, 0) == LC_ERROR_INVALID_ARGUMENT);
    ASSERT(array == NULL);

    return 1;
}

static int test_create_null_output(void)
{
    ASSERT(lc_array_create(NULL, sizeof(int)) == LC_ERROR_INVALID_ARGUMENT);
    return 1;
}

static int test_create_initializes_output(void)
{
    LC_Array *array = (LC_Array *)1;

    ASSERT(lc_array_create(&array, 0) == LC_ERROR_INVALID_ARGUMENT);
    ASSERT(array == NULL);

    return 1;
}

static int test_reserve_overflow(void)
{
    LC_Array *array = NULL;

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    ASSERT(lc_array_reserve(array, SIZE_MAX) == LC_ERROR_OVERFLOW);

    ASSERT(lc_array_size(array) == 0);
    ASSERT(lc_array_capacity(array) == 0);

    lc_array_destroy(array);
    return 1;
}

static int test_array_null_queries(void)
{
    ASSERT(lc_array_size(NULL) == 0);
    ASSERT(lc_array_capacity(NULL) == 0);

    lc_array_clear(NULL);
    lc_array_destroy(NULL);

    return 1;
}

static int test_push_internal_alias_without_growth(void)
{
    LC_Array *array = NULL;

    int values[] = {10, 20, 30};

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    ASSERT(lc_array_reserve(array, 4) == LC_OK);

    for (size_t i = 0; i < 3; i++)
        ASSERT(lc_array_push(array, &values[i]) == LC_OK);

    int *second_element =
        (int *)array->data + 1;

    ASSERT(lc_array_push(array, second_element) == LC_OK);

    int result = 0;

    ASSERT(lc_array_get(array, 3, &result) == LC_OK);
    ASSERT(result == 20);

    ASSERT(lc_array_size(array) == 4);
    ASSERT(lc_array_capacity(array) == 4);

    lc_array_destroy(array);
    return 1;
}

static int test_push_internal_alias_with_growth(void)
{
    LC_Array *array = NULL;

    int values[] = {10, 20, 30, 40};

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

    for (size_t i = 0; i < 4; i++)
        ASSERT(lc_array_push(array, &values[i]) == LC_OK);

    ASSERT(array->size == array->capacity);

    int *second_element =
        (int *)array->data + 1;

    ASSERT(lc_array_push(array, second_element) == LC_OK);

    ASSERT(array->size == 5);
    ASSERT(array->capacity >= 5);

    int expected[] = {10, 20, 30, 40, 20};

    for (size_t i = 0; i < 5; i++)
    {
        int result = 0;

        ASSERT(lc_array_get(array, i, &result) == LC_OK);
        ASSERT(result == expected[i]);
    }

    lc_array_destroy(array);
    return 1;
}

int main(void)
{
    run_test("push_first_element", test_push_first_element);
    run_test("push_multiple_elements", test_push_multiple_elements);
    run_test("push_duplicate_values", test_push_duplicate_values);
    run_test("push_growth", test_push_growth);
    run_test("push_preserves_data", test_push_preserves_data);
    run_test("push_null_array", test_push_null_array);
    run_test("push_null_element", test_push_null_element);
    run_test("reserve_empty_array", test_reserve_empty_array);
    run_test("reserve_smaller_capacity", test_reserve_smaller_capacity);
    run_test("reserve_preserves_data", test_reserve_preserves_data);
    run_test("reserve_zero", test_reserve_zero);
    run_test("reserve_null_array", test_reserve_null_array);
    run_test("get_first_element", test_get_first_element);
    run_test("get_middle_element", test_get_middle_element);
    run_test("get_last_element", test_get_last_element);
    run_test("get_out_of_bounds", test_get_out_of_bounds);
    run_test("get_empty_array", test_get_empty_array);
    run_test("get_null_arguments", test_get_null_arguments);
    run_test("set_first_element", test_set_first_element);
    run_test("set_middle_element", test_set_middle_element);
    run_test("set_last_element", test_set_last_element);
    run_test("set_out_of_bounds", test_set_out_of_bounds);
    run_test("set_empty_array", test_set_empty_array);
    run_test("set_null_arguments", test_set_null_arguments);
    run_test("set_preserves_metadata", test_set_preserves_metadata);
    run_test("pop_last_element", test_pop_last_element);
    run_test("pop_multiple_elements", test_pop_multiple_elements);
    run_test("pop_without_output", test_pop_without_output);
    run_test("pop_empty_array", test_pop_empty_array);
    run_test("pop_null_array", test_pop_null_array);
    run_test("pop_preserves_capacity", test_pop_preserves_capacity);
    run_test("pop_preserves_remaining_elements", test_pop_preserves_remaining_elements);
    run_test("clear_array", test_clear_array);
    run_test("clear_empty_array", test_clear_empty_array);
    run_test("clear_null_array", test_clear_null_array);
    run_test("clear_and_reuse", test_clear_and_reuse);
    run_test("create_zero_element_size", test_create_zero_element_size);
    run_test("create_null_output", test_create_null_output);
    run_test("create_initializes_output", test_create_initializes_output);
    run_test("reserve_overflow", test_reserve_overflow);
    run_test("array_null_queries", test_array_null_queries);
    run_test("push_internal_alias_without_growth", test_push_internal_alias_without_growth);
    run_test("push_internal_alias_with_growth", test_push_internal_alias_with_growth);

    return EXIT_SUCCESS;
}
