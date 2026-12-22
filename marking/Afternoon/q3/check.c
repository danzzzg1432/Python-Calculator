// Marking driver for q3. Exits with 3 if the student modified the graph.

#include <stdio.h>
#include <stdlib.h>

#include "Graph.h"

int updateMST(Graph g, struct edge *mst, struct edge e);

static int readInt(void) {
    int value;
    if (scanf("%d", &value) != 1) exit(EXIT_FAILURE);
    return value;
}

int main(void) {
    int nV = readInt();
    int nE = readInt();
    Graph g = GraphNew(nV);
    Graph copy = GraphNew(nV);
    for (int i = 0; i < nE; i++) {
        struct edge e;
        e.v = readInt();
        e.w = readInt();
        e.weight = readInt();
        GraphInsertEdge(g, e);
        GraphInsertEdge(copy, e);
    }

    struct edge *mst = malloc((nV - 1) * sizeof(*mst));
    for (int i = 0; i < nV - 1; i++) {
        mst[i].v = readInt();
        mst[i].w = readInt();
        mst[i].weight = GraphIsAdjacent(g, mst[i].v, mst[i].w);
    }
    struct edge e;
    e.v = readInt();
    e.w = readInt();
    e.weight = GraphIsAdjacent(g, e.v, e.w);

    updateMST(g, mst, e);

    int modified = g->nV != copy->nV || g->nE != copy->nE;
    for (int v = 0; v < nV; v++) {
        for (int w = 0; w < nV; w++) {
            if (g->edges[v][w] != copy->edges[v][w]) modified = 1;
        }
    }

    g->nV = nV;
    free(mst);
    GraphFree(g);
    GraphFree(copy);
    return modified ? 3 : 0;
}
