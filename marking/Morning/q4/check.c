// Marking driver for q4. Exits with 3 if the student modified the array.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int isHeap(int arr[], int size);

int main(void) {
    int size;
    if (scanf("%d X", &size) != 1) exit(EXIT_FAILURE);

    size_t bytes = (size + 1) * sizeof(int);
    int *arr = malloc(bytes);
    int *copy = malloc(bytes);
    arr[0] = -1;
    for (int i = 1; i <= size; i++) {
        if (scanf("%d", &arr[i]) != 1) exit(EXIT_FAILURE);
    }
    memcpy(copy, arr, bytes);

    isHeap(arr, size);

    int modified = memcmp(arr, copy, bytes) != 0;
    free(arr);
    free(copy);
    return modified ? 3 : 0;
}
