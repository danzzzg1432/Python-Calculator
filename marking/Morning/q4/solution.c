// Reference solution: O(n)

#include <stdbool.h>

int isHeap(int arr[], int size) {
    bool min = true;
    bool max = true;
    for (int i = 2; i <= size; i++) {
        if (arr[i] < arr[i / 2]) min = false;
        if (arr[i] > arr[i / 2]) max = false;
    }
    return (min ? 1 : 0) + (max ? 2 : 0);
}
