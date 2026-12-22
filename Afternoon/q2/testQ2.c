// Main program for testing contains

// !!! DO NOT MODIFY THIS FILE !!!

#include <stdio.h>
#include <stdlib.h>

#include "bst.h"
#include "list.h"
#include "Queue.h"

Queue contains(struct node *t, int n, struct listnode *l);

static struct node *readTree(void);
static struct listnode *readList(void);
static int treeSize(struct node *t);
static void showQueue(Queue q);

int main(void) {
    struct node *t = readTree();
    struct listnode *l = readList();

    printf("Tree:\n\n");
    bstShow(t);
    printf("\nList: ");
    listShow(l);
    printf("\n");

    Queue q = contains(t, treeSize(t), l);

    printf("\nIn tree but not list: ");
    if (q == NULL) {
        printf("contains returned NULL\n");
    } else {
        showQueue(q);
        QueueFree(q);
    }

    bstFree(t);
    listFree(l);
}

static struct node *readTree(void) {
    char buffer[8192];
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return bstNew();
    }
    return bstRead(buffer);
}

static struct listnode *readList(void) {
    char buffer[8192];
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return listNew();
    }
    return listRead(buffer);
}

static int treeSize(struct node *t) {
    return t == NULL ? 0 : 1 + treeSize(t->left) + treeSize(t->right);
}

// Prints and empties the queue
static void showQueue(Queue q) {
    while (QueueSize(q) > 0) {
        printf("%d", QueueDequeue(q));
        if (QueueSize(q) > 0) {
            printf(", ");
        }
    }
    printf("\n");
}
