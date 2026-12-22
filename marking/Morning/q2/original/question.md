# Question 2 (10 marks)

Ash and Penny have been collecting Pokémon. Since each Pokémon has a unique number assigned to it, they have been keeping track of their collections using binary search trees. Now, they want to compare their collections to find out which Pokémon each has that the other doesn't, and help each other catch them.

Your task is to implement the following function in the file `q2/q2.c`:

```c
Queue symmDiff(struct node *t1, int n, struct node *t2, int m);
```

The function takes two binary search trees, `t1` and `t2` and their sizes `n` and `m`, and returns a queue containing every value that appears in either `t1` or `t2`, but not both. The queue's elements must be in ascending order.

To receive full marks for this question, your solution should have a worst-case time complexity of $O(n + m)$, where $n$ and $m$ are the number of nodes in `t1` and `t2` respectively.

## Example

Consider the following pair of binary search trees:

```
          t1                             t2

          25                             64
        /    \                         /    \
      4        88                    4        89
       \      /  \                  / \         \
        5   64    89               1   25        133
                                      /
                                    17
```

After calling the function, the resulting queue should contain the following values, in this order:

```
1, 5, 17, 88, 133
```

## Assumptions and Constraints

- All general assumptions and constraints at the top of this exam paper apply.
- The given trees must not be modified. Solutions that modify the tree will incur a 1 mark penalty.
- The queue returned by your function should be sorted in ascending order.
- To get full marks for this question, your solution must have a worst-case time complexity of $O(n + m)$, where $n$ and $m$ are the number of nodes in `t1` and `t2` respectively. Solutions with a worst-case time complexity of $O(nh_m + mh_n)$ where $h_n$ and $h_m$ represent the heights of `t1` and `t2` respectively can receive up to 8 marks (out of 10). **Less efficient solutions will receive no marks.**

## Files

| File | Description |
|------|-------------|
| `Makefile` | A Makefile to compile your code |
| `bst.h` | Contains the definition of the binary search tree data structure and function prototypes |
| `bst.c` | Contains the implementation of basic binary search tree functions |
| `Queue.h` | Contains the interface to the queue ADT |
| `Queue.c` | Contains the implementation of the queue ADT |
| `testQ2.c` | A testing program. The program reads two binary search trees from `stdin`, calls `symmDiff` and outputs the result to `stdout`. |
| `q2.c` | Contains `symmDiff`, the function you must implement. **This is the only file you should modify.** |
| `tests/` | A directory containing the inputs and expected outputs for some basic test cases<br><br>**Input format:** The first and second lines contain a list of integers, which is the pre-order traversal of each tree. |

## Testing

You can compile and test your function using the following commands:

```sh
make                      # compiles the program
./testQ2                  # tests with manual input, outputs to terminal
./testQ2 < input-file     # tests with input from a file, outputs to terminal
./testQ2 < tests/test1.in # for example, tests with input from tests/test1.in
                          # (then manually compare with tests/test1.exp)
./autotest                # runs all provided tests
                          # (your output is saved in tests/test1.out etc.)
```
