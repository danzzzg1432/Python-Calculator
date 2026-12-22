// Main program for testing symmDiff

// !!! DO NOT MODIFY THIS FILE !!!

#include <stdio.h>
#include <stdlib.h>

#include "bst.h"
#include "Queue.h"

Queue symmDiff(struct node *t1, int n, struct node *t2, int m);

static struct node *readTree(void);
static int treeSize(struct node *t);
static void showQueue(Queue q);

int main(void) {
    struct node *t1 = readTree();
    struct node *t2 = readTree();

    printf("Tree 1:\n\n");
    bstShow(t1);
    printf("\nTree 2:\n\n");
    bstShow(t2);

    Queue q = symmDiff(t1, treeSize(t1), t2, treeSize(t2));

    printf("\nSymmetric difference: ");
    if (q == NULL) {
        printf("symmDiff returned NULL\n");
    } else {
        showQueue(q);
        QueueFree(q);
    }

    bstFree(t1);
    bstFree(t2);
}

static struct node *readTree(void) {
    char buffer[8192];
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return bstNew();
    }
    return bstRead(buffer);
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
