// Reference solution: O(n) to find the value, O(log n) to fix the heap

static void swap(int arr[], int i, int j) {
    int tmp = arr[i];
    arr[i] = arr[j];
    arr[j] = tmp;
}

static void fixUp(int arr[], int i) {
    while (i > 1 && arr[i] < arr[i / 2]) {
        swap(arr, i, i / 2);
        i = i / 2;
    }
}

static void fixDown(int arr[], int i, int size) {
    while (2 * i <= size) {
        int j = 2 * i;
        if (j < size && arr[j + 1] < arr[j]) j++;
        if (arr[i] <= arr[j]) break;
        swap(arr, i, j);
        i = j;
    }
}

void updateHeap(int arr[], int size, int oldValue, int newValue) {
    for (int i = 1; i <= size; i++) {
        if (arr[i] == oldValue) {
            arr[i] = newValue;
            fixUp(arr, i);
            fixDown(arr, i, size);
            return;
        }
    }
}
