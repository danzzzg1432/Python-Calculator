# Morning q6 to q15: suggested answers

FOR MARKERS ONLY. These are not the official solutions. The answers to q8, q10, q12, q13, q14 and q15 were checked with a program. The rest are open-ended, so accept other well-justified answers.

## Question 6 (5 marks)

- **Recursive structures** (linked lists, BSTs) are defined in terms of smaller versions of themselves, so recursive algorithms fit naturally.
  - Advantages: grow and shrink one node at a time; inserting or deleting at a known position only changes a few pointers; BSTs give O(log n) search and insertion when balanced.
  - Limitations: no O(1) access by index; extra memory for pointers; poor cache locality; recursion uses stack space; an unbalanced BST degrades to O(n).
- **Non-recursive structures** (arrays)
  - Advantages: O(1) access by index; compact and contiguous, so good cache locality; binary search is possible when sorted.
  - Limitations: fixed size, or occasional O(n) resizing; inserting or deleting in the middle is O(n) because of shifting; may waste unused capacity.

A full answer covers advantages and limitations of both sides, and compares them.

## Question 7 (5 marks)

Yes, usually. Possible justifications:

- Abstraction: users only need to know what the service does, not how.
- The implementation can be changed or replaced later without changing the code that uses it.
- Encapsulation: users cannot depend on, or break, internal details.
- Easier testing (a fake implementation can be swapped in) and easier parallel work by a team.

A strong answer may also mention the cost (extra indirection or design effort), and that it may not be worth it for very small or throwaway code.

## Question 8 (5 marks)

```
pop():    2 3
push(1):  1 2 3
push(1):  1 1 2 3
peek():   1 1 2 3
pop():    1 2 3
```

## Question 9 (5 marks)

**(a)** Perform an in-order traversal of the tree.

**(b)** O(n log n). There are n insertions, each O(log n) because an AVL tree's height is always O(log n) (rebalancing is also at most O(log n)). The final traversal is O(n), which does not change the total.

**(c)** All three have changed. Insertion sort is stable, adaptive and in-place; the modified version is none of these.

- Not stable: equal items go left or right at random, so their original order may not be kept.
- Not adaptive: every insertion still travels down the tree, so sorted input still takes O(n log n) rather than O(n).
- Not in-place: the tree needs O(n) extra memory.

## Question 10 (5 marks)

**(a)** 15 10 5 25 18 23 27 29

**(b)** Two rotations: rotate right at 23, then rotate left at 18.

**(c)**

- i. 18, because it is the minimum value in the right subtree. (Also accept 10, because it is the maximum value in the left subtree.)
- ii. If 18 replaces 15: none, as the tree is still balanced. If 10 replaces 15: one rotation, left at 10.

The answer to (c) is the same whether or not 22 was inserted first. Part ii should match the value the student chose in part i.

## Question 11 (5 marks)

**(a)** DFS. It only needs to remember the current path (plus unexplored branches), while BFS must store its whole frontier, which can be large in an open maze. Both need a visited array. DFS does not guarantee the shortest path, but the task only asks to solve the maze.

Consider accepting BFS if well justified, for example if the shortest path is needed, or because DFS paths can be very long in a maze with long corridors.

**(b)** Adjacency list. A maze is a sparse graph, as each cell has at most 4 neighbours, so a list uses O(V + E) = O(V) memory while a matrix uses O(V^2). It also makes finding a cell's neighbours faster.

## Question 12 (5 marks)

| Vertex | A | B | C | D | E | F |
|---|---|---|---|---|---|---|
| **(a)** Distance | 0 | 4 | 7 | 2 | 5 | 6 |
| **(b)** Predecessor | - | A | B | A | B | B |

**(c)** No. The arrays only describe shortest paths from A. They show a path from D to F through A of length 2 + 6 = 8, but not whether there is a shorter path that avoids A. (The true distance is 8, but the arrays alone cannot confirm this.)

## Question 13 (5 marks)

| Index | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| insert 9 | | | DEL | | 13 | 2 | | 20 | 9 | | 5 |
| delete 20 | | | DEL | | 13 | 2 | | DEL | 9 | | 5 |
| insert 22 | 22 | | DEL | | 13 | 2 | | DEL | 9 | | 5 |
| insert 27 | 22 | 27 | DEL | | 13 | 2 | | DEL | 9 | | 5 |

## Question 14 (5 marks)

```
insert(2):   [-, 15, 13, 10, 7, 12, 5, 4, 1, 3, 11, 2]
insert(14):  [-, 15, 13, 14, 7, 12, 10, 4, 1, 3, 11, 2, 5]
delete():    [-, 14, 13, 10, 7, 12, 5, 4, 1, 3, 11, 2]
```

## Question 15 (5 marks)

**(a)** elated, elate, excite, exit, finally, final, finished, finish

**(b)** 3: the root, `e` and `x`. There is no `a` below `x`, so the search stops.

**(c)** 2 nodes: the `y` and the second `l`. The first `l` stays because it is the finishing node of "final".
