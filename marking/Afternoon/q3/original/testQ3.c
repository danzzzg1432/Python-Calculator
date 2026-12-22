// Main program for testing updateMST

// !!! DO NOT MODIFY THIS FILE !!!

#include <stdio.h>
#include <stdlib.h>

#include "Graph.h"

int updateMST(Graph g, struct edge *mst, struct edge e);

static int readInt(void);

int main(void) {
    int nV = readInt();
    int nE = readInt();

    Graph g = GraphNew(nV);
    for (int i = 0; i < nE; i++) {
        struct edge e;
        e.v = readInt();
        e.w = readInt();
        e.weight = readInt();
        GraphInsertEdge(g, e);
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

    GraphShow(g);
    printf("\nMST edges:\n");
    for (int i = 0; i < nV - 1; i++) {
        printf("Edge %d - %d: %d\n", mst[i].v, mst[i].w, mst[i].weight);
    }
    printf("\nEdge to remove:\nEdge %d - %d: %d\n", e.v, e.w, e.weight);

    int result = updateMST(g, mst, e);
    printf("\nDifference: %d\n", result);

    free(mst);
    GraphFree(g);
}

static int readInt(void) {
    int value;
    if (scanf("%d", &value) != 1) {
        fprintf(stderr, "error: failed to read integer\n");
        exit(EXIT_FAILURE);
    }
    return value;
}
