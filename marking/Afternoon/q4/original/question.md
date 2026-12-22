# Question 4 (10 marks)

Your task is to implement the following function in the file `q4/q4.c`:

```c
void updateHeap(int arr[], int size, int oldValue, int newValue);
```

The function takes a 1-indexed array representation of a binary min-heap and its size, and two values `oldValue` and `newValue`. The function should replace `oldValue` (if it exists) with `newValue` and rearrange the values in the heap using established heap operations such that the heap remains valid.

## Examples

Note that since the array representation is 1-indexed, index 0 should be ignored.

- If the heap is `[X, 2, 5, 3, 8, 6, 4, 5]`, `oldValue` is `6` and `newValue` is `1`, the function should update the heap so that it is now `[X, 1, 2, 3, 8, 5, 4, 5]`.
- If the heap is `[X, 1, 2, 6, 4, 5, 9, 7, 8]`, `oldValue` is `1` and `newValue` is `9`, the function should update the heap so that it is now `[X, 2, 4, 6, 8, 5, 9, 7, 9]`.
- If the heap is `[X, 2, 5, 3, 7, 8, 6, 10, 9, 7, 11]`, `oldValue` is `11` and `newValue` is `4`, the function should update the heap so that it is now `[X, 2, 4, 3, 7, 5, 6, 10, 9, 7, 8]`.

## Assumptions and Constraints

- All general assumptions and constraints at the top of this exam paper apply.
- `arr` is a valid 1-indexed array representation of a binary min-heap.
- `size` is the number of values in the heap, which does not include index 0 of the array.
  - For example, in the first example above, `size` would be `7`.
- `oldValue` occurs at most once in the heap.

## Files

| File | Description |
|------|-------------|
| `Makefile` | A Makefile to compile your code |
| `testQ4.c` | A testing program. The program reads a heap and the values of `oldValue` and `newValue` from `stdin`, calls `updateHeap` and outputs the result to `stdout`. |
| `q4.c` | Contains `updateHeap`, the function you must implement. **This is the only file you should modify.** |
| `tests/` | A directory containing the inputs and expected outputs for some basic test cases<br><br>**Input format:** The first line contains one integer $n$, which is the size of the heap. The second line contains an `X` (representing index 0 which is ignored), followed by $n$ integers which are the values in the heap. The third line contains two integers which are the values of `oldValue` and `newValue`. |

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
