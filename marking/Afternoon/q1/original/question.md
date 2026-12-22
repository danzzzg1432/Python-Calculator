# Question 1 (10 marks)

Your task is to implement the following function in the file `q1/q1.c`:

```c
int LSD2Num(struct node *list);
```

This function takes a linked list as input, and returns the number represented by it, where each element is a digit (0-9), and the list starts with the least significant digit.

## Examples

- If the list is `[1, 2, 5, 2]`, the function should return `2521`.
- If the list is `[1]`, the function should return `1`.
- If the list is `[1, 0, 0]`, the function should return `1`.
- If the list is `[]`, the function should return `0`.

## Assumptions and Constraints

- All general assumptions and constraints at the top of this exam paper apply.
- The given list must not be modified. Solutions that modify the list will incur a 1 mark penalty.
- The expected return value of the function will always fit within an `int`.
- The elements of `list` will always have values between 0 and 9.
- **Arrays are strictly forbidden. Solutions that use arrays will not receive any marks.**
- **While loops, for loops, do loops and goto statements are strictly forbidden. Solutions that use any of these will not receive any marks.**

## Files

| File | Description |
|------|-------------|
| `Makefile` | A Makefile to compile your code |
| `list.h` | Contains the definition of the linked list data structure and function prototypes |
| `list.c` | Contains the implementation of basic linked list functions |
| `testQ1.c` | A testing program. The program reads a list from `stdin`, calls `LSD2Num`, and prints the result to `stdout`. |
| `q1.c` | Contains `LSD2Num`, the function you must implement. **This is the only file you should modify.** |
| `tests/` | A directory containing the inputs and expected outputs for some basic test cases<br><br>**Input format:** The first (and only) line contains a list of integers, which are the values in the linked list. |

## Testing

You can compile and test your function using the following commands:

```sh
make                      # compiles the program
./testQ1                  # tests with manual input, outputs to terminal
./testQ1 < input-file     # tests with input from a file, outputs to terminal
./testQ1 < tests/test1.in # for example, tests with input from tests/test1.in
                          # (then manually compare with tests/test1.exp)
./autotest                # runs all provided tests
                          # (your output is saved in tests/test1.out etc.)
```
