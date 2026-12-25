#include "../src/array_internal.h"
#include "libcore/array.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

    ASSERT(lc_array_create(&array, sizeof(int)) == LC_OK);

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
    return EXIT_SUCCESS;
}
