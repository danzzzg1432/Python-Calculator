# Question 3 (10 marks)

UNSW is implementing a brand new fibre-optic network across campus, connecting every building for super fast collaboration! They would like to minimise the total cost of the network, which is directly proportional to the total length of cable laid, and necessitates using the existing conduits between buildings. To prepare, they've hired a COMP2521 student to find a way to connect everything together, and using their newfound knowledge, they've produced an MST, which minimises the total length of cable. Unfortunately, this has irked several staff, as having a direct connection to their rivals is of great detriment to them. They would like to know how much it would cost the university to remove the direct connection and re-route.

Your task is to implement the following function in the file `q3/q3.c`:

```c
int updateMST(Graph g, struct edge *mst, struct edge e);
```

The function takes a weighted graph, an array of weighted edges `mst`, and another weighted edge `e`. `mst` contains all the edges of a minimum spanning tree of `g`, and `e` is an edge in `mst`. The function should return the difference in total weight between `mst` and the minimum weight spanning tree which excludes the edge `e`.

## Examples

Consider the following graph:

```
A -----4----- B ---5--- C ---3--- G
| \          /         /
|   6      1          /
|     \   /          /
2       D           2
|         \        /
|           3     /
|             \  /
E ------4------ F
```

An MST for this graph contains the edges `A - B` (4), `A - E` (2), `B - D` (1), `D - F` (3), `C - F` (2) and `C - G` (3). The edges `A - D`, `B - C` and `E - F` are not included.

This MST has total weight of 15.

### Example 1

If the edge `B - D` is provided, then the spanning tree excluding `B - D` with minimal weight contains the edges `A - B` (4), `A - E` (2), `D - F` (3), **`E - F` (4)**, `C - F` (2) and `C - G` (3).

Adding the edge `E - F` increases the total weight to 18, so the function should return 3, as the total cost has increased by 3.

### Example 2

If the edge `D - F` is provided, then the spanning tree excluding `D - F` with minimal weight contains the edges `A - B` (4), `A - E` (2), `B - D` (1), **`E - F` (4)**, `C - F` (2) and `C - G` (3).

Adding the edge `E - F` increases the total weight to 16, so the function should return 1, as the total cost has increased by 1.

(In the test files, `A` to `G` are vertices 0 to 6.)

## Assumptions and Constraints

- All general assumptions and constraints at the top of this exam paper apply.
- The graph uses the adjacency matrix representation, and the graph struct is defined in `Graph.h` (and is therefore accessible from `q3.c`).
- Nodes are numbered from $0$ to $n - 1$, where $n$ is the number of nodes.
- The graph contains at least 3 vertices, and is connected.
- The edge `e` is an edge in `mst`.
- Removing edge `e` does not disconnect the graph.
- The edges in `mst` form a minimum spanning tree for `g`.
- The given graph must not be modified. Solutions that modify the graph will incur a 1 mark penalty.

## Files

| File | Description |
|------|-------------|
| `Makefile` | A Makefile to compile your code |
| `Graph.h` | Contains the definition of the graph data structure and function prototypes |
| `Graph.c` | Contains the implementation of basic graph functions |
| `Pq.h` | Contains the interface to the priority queue ADT |
| `Pq.c` | Contains the implementation of the priority queue ADT |
| `testQ3.c` | A testing program. The program reads the graph, the mst edges, and the additional edge from `stdin`, calls `updateMST` and outputs the result to `stdout`. |
| `q3.c` | Contains `updateMST`, the function you must implement. **This is the only file you should modify.** |
| `tests/` | A directory containing the inputs and expected outputs for some basic test cases<br><br>**Input format:** The first line contains two integers, which are the number of vertices ($V$) and edges ($E$) in the graph. Each of the next $E$ lines contains three integers $u$, $v$, and $w$ indicating that there is an edge between $u$ and $v$ of weight $w$. The next $V - 1$ lines contain two integers $u$ and $v$ indicating that the MST contains an edge between $u$ and $v$. The final line contains two integers, $u$ and $v$, which represents the edge to remove is between $u$ and $v$. |

## Testing

You can compile and test your function using the following commands:

```sh
make                      # compiles the program
./testQ3                  # tests with manual input, outputs to terminal
./testQ3 < input-file     # tests with input from a file, outputs to terminal
./testQ3 < tests/test1.in # for example, tests with input from tests/test1.in
                          # (then manually compare with tests/test1.exp)
./autotest                # runs all provided tests
                          # (your output is saved in tests/test1.out etc.)
```

It is possible to devise your own tests by creating your own input files. See the existing input files for examples.
