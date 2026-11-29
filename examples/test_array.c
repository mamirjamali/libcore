
#include <stdio.h>
#include <stdlib.h>

#include "libcore/array.h"

int main(void)
{
    LC_Array *numbers = NULL;

    /* Create */

    LC_Status status = lc_array_create(
        &numbers,
        sizeof(int));

    if (status != LC_OK)
    {
        printf("Create failed: %s\n", lc_status_string(status));
        return EXIT_FAILURE;
    }

    /* Push */

    for (int i = 1; i <= 3; i++)
    {

        int value = i * 10;

        status = lc_array_push(numbers, &value);

        if (status != LC_OK)
        {
            printf("Push failed: %s\n", lc_status_string(status));
            lc_array_destroy(numbers);
            return EXIT_FAILURE;
        }
    }

    /* Information */

    printf("Size: %zu\n", lc_array_size(numbers));
    printf("Capacity: %zu\n", lc_array_capacity(numbers));

    /* Get */

    int value = 0;

    status = lc_array_get(numbers, 1, &value);

    if (status == LC_OK)
    {
        printf("Element at index 1: %d\n", value);
    }

    /* Set */

    int new_value = 99;

    status = lc_array_set(numbers, 1, &new_value);

    if (status == LC_OK)
    {
        printf("Element at index 1 updated.\n");
    }

    /* Pop */

    int removed_value = 0;

    status = lc_array_pop(numbers, &removed_value);

    if (status == LC_OK)
    {
        printf("Popped value: %d\n", removed_value);
    }

    /* Clear */

    lc_array_clear(numbers);

    printf("Size after clear: %zu\n", lc_array_size(numbers));

    printf("Capacity after clear: %zu\n", lc_array_capacity(numbers));

    /* Destroy */

    lc_array_destroy(numbers);
    numbers = NULL;

    return EXIT_SUCCESS;
}
