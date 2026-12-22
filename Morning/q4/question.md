# Question 4 (10 marks)

Your task is to implement the following function in the file `q4/q4.c`:

```c
int isHeap(int arr[], int size);
```

The function takes a 1-indexed array `arr` and its size, and checks whether `arr` is an array representation of a binary heap. The function should return:

- `1` if `arr` represents a min-heap but not a max-heap
- `2` if `arr` represents a max-heap but not a min-heap
- `3` if `arr` represents both a min-heap and a max-heap
- `0` if `arr` represents neither a min-heap nor a max-heap

## Examples

Note that since `arr` is 1-indexed, index 0 should be ignored.

- If the array is `[X, 1, 5, 3, 8, 6, 4, 5]`, the function should return `1`, because the array represents a min-heap but not a max-heap.
- If the array is `[X, 9, 8, 4, 5, 7, 2, 3, 5]`, the function should return `2`, because the array represents a max-heap but not a min-heap.
- If the array is `[X, 42]`, the function should return `3`, because the array represents both a min-heap and a max-heap.
- If the array is `[X, 3, 6, 4, 5, 9, 8]`, the function should return `0`, because the array represents neither a min-heap nor a max-heap.

## Assumptions and Constraints

- All general assumptions and constraints at the top of this exam paper apply.
- The given array size is the number of values in the array starting from index 1.
  - For example, in the first example above, `size` would be `7`.
- The array must not be modified. Solutions that modify the array will incur a 1 mark penalty.

## Files

| File | Description |
|------|-------------|
| `Makefile` | A Makefile to compile your code |
| `testQ4.c` | A testing program. The program reads an array from `stdin`, calls `isHeap` and outputs the result to `stdout`. |
| `q4.c` | Contains `isHeap`, the function you must implement. **This is the only file you should modify.** |
| `tests/` | A directory containing the inputs and expected outputs for some basic test cases<br><br>**Input format:** The first line contains one integer $n$, which is the size of the 1-indexed array. The second line contains an `X` (representing index 0 which is ignored), followed by $n$ integers which are the values in the array. |

## Testing

You can compile and test your function using the following commands:

```sh
make                      # compiles the program
./testQ4                  # tests with manual input, outputs to terminal
./testQ4 < input-file     # tests with input from a file, outputs to terminal
./testQ4 < tests/test1.in # for example, tests with input from tests/test1.in
                          # (then manually compare with tests/test1.exp)
./autotest                # runs all provided tests
                          # (your output is saved in tests/test1.out etc.)
```

It is possible to devise your own tests by creating your own input files. See the existing input files for examples.
