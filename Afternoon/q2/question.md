# Question 2 (10 marks)

Ash and Penny have been collecting Pokémon. Since each Pokémon has a unique number assigned to it, Ash has been keeping track of his collection in a binary search tree, whilst Penny has kept track of hers in an ordered linked list. Penny believes she may have missed some Pokémon that Ash caught, and wants to know which, if any.

Your task is to implement the following function in the file `q2/q2.c`:

```c
Queue contains(struct node *t, int n, struct listnode *l);
```

The function takes a binary search tree `t`, its size `n`, and an ordered linked list `l`, and returns a queue containing every value that appears in `t` but not `l`. The queue's elements must be in ascending order.

To receive full marks for this question, your solution should have a worst-case time complexity of $O(n + m)$, where $n$ and $m$ are the number of nodes in `t` and number of elements in `l` respectively.

## Example

Consider the following binary search tree, and ordered linked list:

```
      25
    /    \
  4        88
   \      /  \
    5   64    89
```

```
1, 4, 17, 25, 64, 89, 133
```

After calling the function, the resulting queue should contain the following values, in this order:

```
5, 88
```

## Assumptions and Constraints

- All general assumptions and constraints at the top of this exam paper apply.
- The given tree and linked list must not be modified. Solutions that modify either will incur a 1 mark penalty.
- The queue returned by your function should be sorted in ascending order.
- To get full marks for this question, your solution must have a worst-case time complexity of $O(n + m)$, where $n$ and $m$ are the number of nodes in `t` and number of elements in `l` respectively. Solutions with a worst-case time complexity of $O(n \log m + m)$ can receive up to 8 marks (out of 10). **Less efficient solutions will receive no marks.**

## Files

| File | Description |
|------|-------------|
| `Makefile` | A Makefile to compile your code |
| `bst.h` | Contains the definition of the binary search tree data structure and function prototypes |
| `bst.c` | Contains the implementation of basic binary search tree functions |
| `list.h` | Contains the definition of the linked list data structure and function prototypes |
| `list.c` | Contains the implementation of basic linked list functions |
| `Queue.h` | Contains the interface to the queue ADT |
| `Queue.c` | Contains the implementation of the queue ADT |
| `testQ2.c` | A testing program. The program reads a binary search tree and ordered linked list from `stdin`, calls `contains` and outputs the result to `stdout`. |
| `q2.c` | Contains `contains`, the function you must implement. **This is the only file you should modify.** |
| `tests/` | A directory containing the inputs and expected outputs for some basic test cases<br><br>**Input format:** The first line contains a list of integers, which is the pre-order traversal of the tree. The second line contains another list of integers, which is the elements of the ordered linked list. The second line must be ordered. |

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
