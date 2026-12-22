# Question 5 (10 marks)

Your task is to implement the following function in the file `q5/q5.c`:

```c
void countSubtrees(struct node *tree, HashTable ht);
```

The function takes a BST `tree` and an empty hash table `ht`, and for each node in `tree`, adds a key-value pair to `ht` where the key is the node's value, and the value is the size of the subtree rooted at that node.

Your solution must have an expected time complexity of $O(n)$, where $n$ is the number of nodes in `tree`.

## Examples

### Example 1

Consider the following BST:

```
    6
   / \
  5   8
       \
        9
```

After the function is called on this tree, the hash table passed in should contain the following key-value pairs:

- Key 5 should contain value 1, as the subtree rooted at node 5 only contains node 5.
- Key 6 should contain value 4, as the subtree rooted at node 6 contains node 5, 6, 8, and 9.
- Key 8 should contain value 2, as the subtree rooted at node 8 contains node 8 and 9.
- Key 9 should contain value 1, as the subtree rooted at node 9 only contains node 9.

No other keys should have a value in the hash table.

### Example 2

Consider the following BST:

```
       20
      /  \
    10    30
   /  \
  5    15
      /
    12
```

After the function is called on this tree, the hash table passed in should contain the following key-value pairs:

- Key 5 should contain value 1, as the subtree rooted at node 5 only contains node 5.
- Key 10 should contain value 4, as the subtree rooted at node 10 contains node 5, 10, 12, and 15.
- Key 12 should contain value 1, as the subtree rooted at node 12 only contains node 12.
- Key 15 should contain value 2, as the subtree rooted at node 15 contains node 12 and 15.
- Key 20 should contain value 6, as the subtree rooted at node 20 contains every node.
- Key 30 should contain value 1, as the subtree rooted at node 30 only contains node 30.

### Example 3

Consider the following BST:

```
        50
      /    \
    30      70
   /  \    /  \
  20  40  60  80
```

After the function is called on this tree, keys 20, 40, 60 and 80 should contain value 1, keys 30 and 70 should contain value 3, and key 50 should contain value 7.

## Assumptions and Constraints

- All general assumptions and constraints at the top of this exam paper apply.
- To receive marks for this question, your function must have a time complexity of $O(n)$ on average. Functions that are slower than $O(n)$ on average will receive 0 marks.
- The given tree must not be modified. Solutions that modify the tree will incur a 1 mark penalty.

## Files

| File | Description |
|------|-------------|
| `Makefile` | A Makefile to compile your code |
| `bst.h` | Contains the definition of the binary search tree data structure and function prototypes |
| `bst.c` | Contains the implementation of basic binary search tree functions |
| `HashTable.h` | Contains the interface to the hash table ADT |
| `HashTable.c` | Contains the implementation of the hash table ADT |
| `testQ5.c` | A testing program. The program reads a binary search tree from `stdin`, calls `countSubtrees`, and outputs the resulting hash table elements to `stdout`. |
| `q5.c` | Contains `countSubtrees`, the function you must implement. **This is the only file you should modify.** |
| `tests/` | A directory containing the inputs and expected outputs for some basic test cases<br><br>**Input format:** The first (and only) line contains a list of integers, which is the pre-order traversal of the tree. |

## Testing

You can compile and test your function using the following commands:

```sh
make                      # compiles the program
./testQ5                  # tests with manual input, outputs to terminal
./testQ5 < input-file     # tests with input from a file, outputs to terminal
./testQ5 < tests/test1.in # for example, tests with input from tests/test1.in
                          # (then manually compare with tests/test1.exp)
./autotest                # runs all provided tests
                          # (your output is saved in tests/test1.out etc.)
```

It is possible to devise your own tests by creating your own input files. See the existing input files for examples.
