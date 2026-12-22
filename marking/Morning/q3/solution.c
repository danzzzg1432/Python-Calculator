// Reference solution: O(V^2)
// Adding e to the MST creates one cycle, so remove the heaviest MST edge
// on the path between e's endpoints.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "Graph.h"
#include "Pq.h"

// Returns the heaviest edge on the path from curr to dest, or -1 if
// dest is not reachable without going back through prev
static int heaviest(struct edge *mst, int numEdges, int curr, int prev, int dest) {
    if (curr == dest) return 0;

    for (int i = 0; i < numEdges; i++) {
        int next;
        if (mst[i].v == curr) {
            next = mst[i].w;
        } else if (mst[i].w == curr) {
            next = mst[i].v;
        } else {
            continue;
        }
        if (next == prev) continue;

        int max = heaviest(mst, numEdges, next, curr, dest);
        if (max != -1) {
            return max > mst[i].weight ? max : mst[i].weight;
        }
    }
    return -1;
}

int updateMST(Graph g, struct edge *mst, struct edge e) {
    return e.weight - heaviest(mst, g->nV - 1, e.v, -1, e.w);
}
