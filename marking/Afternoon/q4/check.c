// Marking driver for q4. The array is meant to change, so this only runs
// the function, which lets mark.py look for memory leaks.

#include <stdio.h>
#include <stdlib.h>

void updateHeap(int arr[], int size, int oldValue, int newValue);

int main(void) {
    int size, oldValue, newValue;
    if (scanf("%d X", &size) != 1) exit(EXIT_FAILURE);

    int *arr = malloc((size + 1) * sizeof(int));
    arr[0] = -1;
    for (int i = 1; i <= size; i++) {
        if (scanf("%d", &arr[i]) != 1) exit(EXIT_FAILURE);
    }
    if (scanf("%d %d", &oldValue, &newValue) != 2) exit(EXIT_FAILURE);

    updateHeap(arr, size, oldValue, newValue);
    free(arr);
    return 0;
}
