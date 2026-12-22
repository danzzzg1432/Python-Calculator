// Implementation of the undirected weighted graph ADT
// Uses an adjacency matrix

// !!! DO NOT MODIFY THIS FILE !!!

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "Graph.h"

static bool validVertex(Graph g, Vertex v);
static void *checkAlloc(void *ptr);

Graph GraphNew(int nV) {
    assert(nV > 0);

    Graph g = checkAlloc(malloc(sizeof(*g)));
    g->nV = nV;
    g->nE = 0;
    g->edges = checkAlloc(malloc(nV * sizeof(int *)));
    for (int i = 0; i < nV; i++) {
        g->edges[i] = checkAlloc(calloc(nV, sizeof(int)));
    }
    return g;
}

void GraphFree(Graph g) {
    for (int i = 0; i < g->nV; i++) {
        free(g->edges[i]);
    }
    free(g->edges);
    free(g);
}

int GraphNumVertices(Graph g) {
    return g->nV;
}

bool GraphInsertEdge(Graph g, struct edge e) {
    assert(validVertex(g, e.v));
    assert(validVertex(g, e.w));
    assert(e.v != e.w);
    assert(e.weight > 0);

    if (g->edges[e.v][e.w] != 0) {
        return false;
    }

    g->edges[e.v][e.w] = e.weight;
    g->edges[e.w][e.v] = e.weight;
    g->nE++;
    return true;
}

bool GraphRemoveEdge(Graph g, Vertex v, Vertex w) {
    assert(validVertex(g, v));
    assert(validVertex(g, w));

    if (g->edges[v][w] == 0) {
        return false;
    }

    g->edges[v][w] = 0;
    g->edges[w][v] = 0;
    g->nE--;
    return true;
}

int GraphIsAdjacent(Graph g, Vertex v, Vertex w) {
    assert(validVertex(g, v));
    assert(validVertex(g, w));

    return g->edges[v][w];
}

void GraphShow(Graph g) {
    printf("Number of vertices: %d\n", g->nV);
    printf("Number of edges: %d\n", g->nE);
    for (int v = 0; v < g->nV; v++) {
        for (int w = v + 1; w < g->nV; w++) {
            if (g->edges[v][w] != 0) {
                printf("Edge %d - %d: %d\n", v, w, g->edges[v][w]);
            }
        }
    }
}

static bool validVertex(Graph g, Vertex v) {
    return v >= 0 && v < g->nV;
}

static void *checkAlloc(void *ptr) {
    if (ptr == NULL) {
        fprintf(stderr, "error: out of memory\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}
