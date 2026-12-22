// Reference solution: O(V^2)
// Removing e splits the MST into two parts, so reconnect them with the
// lightest other edge between the parts.

#include <stdbool.h>
#include <stdlib.h>

#include "Graph.h"
#include "Pq.h"

// Marks everything reachable from v using MST edges other than e
static void mark(struct edge *mst, int numEdges, struct edge e, Vertex v, bool *seen) {
    seen[v] = true;
    for (int i = 0; i < numEdges; i++) {
        Vertex a = mst[i].v;
        Vertex b = mst[i].w;
        if ((a == e.v && b == e.w) || (a == e.w && b == e.v)) continue;
        if (a == v && !seen[b]) mark(mst, numEdges, e, b, seen);
        if (b == v && !seen[a]) mark(mst, numEdges, e, a, seen);
    }
}

int updateMST(Graph g, struct edge *mst, struct edge e) {
    bool *seen = calloc(g->nV, sizeof(bool));
    mark(mst, g->nV - 1, e, e.v, seen);

    int best = 0;
    for (int v = 0; v < g->nV; v++) {
        for (int w = 0; w < g->nV; w++) {
            if (!seen[v] || seen[w] || g->edges[v][w] == 0) continue;
            if (v == e.v && w == e.w) continue;
            if (best == 0 || g->edges[v][w] < best) best = g->edges[v][w];
        }
    }

    free(seen);
    return best - e.weight;
}
