// Main program for testing updateHeap

// !!! DO NOT MODIFY THIS FILE !!!

#include <stdio.h>
#include <stdlib.h>

void updateHeap(int arr[], int size, int oldValue, int newValue);

static void showHeap(int arr[], int size);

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

    int oldValue, newValue;
    if (scanf("%d %d", &oldValue, &newValue) != 2) {
        fprintf(stderr, "error: failed to read oldValue and newValue\n");
        exit(EXIT_FAILURE);
    }

    printf("Original heap: ");
    showHeap(arr, size);
    printf("Replace %d with %d\n", oldValue, newValue);

    updateHeap(arr, size, oldValue, newValue);

    printf("Updated heap: ");
    showHeap(arr, size);
    free(arr);
}

static void showHeap(int arr[], int size) {
    printf("[X");
    for (int i = 1; i <= size; i++) {
        printf(", %d", arr[i]);
    }
    printf("]\n");
}
