// Main program for testing isHeap

// !!! DO NOT MODIFY THIS FILE !!!

#include <stdio.h>
#include <stdlib.h>

int isHeap(int arr[], int size);

int main(void) {
    int size;
    if (scanf("%d X", &size) != 1) {
        fprintf(stderr, "error: failed to read size\n");
        exit(EXIT_FAILURE);
    }

    int *arr = malloc((size + 1) * sizeof(int));
    arr[0] = -1; // ignored
    for (int i = 1; i <= size; i++) {
        if (scanf("%d", &arr[i]) != 1) {
            fprintf(stderr, "error: failed to read value %d\n", i);
            exit(EXIT_FAILURE);
        }
    }

    printf("Array: [X");
    for (int i = 1; i <= size; i++) {
        printf(", %d", arr[i]);
    }
    printf("]\n");

    printf("isHeap returned: %d\n", isHeap(arr, size));
    free(arr);
}
