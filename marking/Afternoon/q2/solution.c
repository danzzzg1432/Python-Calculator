// Reference solution: O(n + m)
// Walk the tree in order while moving forward through the list.

#include <stdlib.h>

#include "bst.h"
#include "list.h"
#include "Queue.h"

// Returns the part of the list that has not been passed yet
static struct listnode *walk(struct node *t, struct listnode *l, Queue q) {
    if (t == NULL) return l;

    l = walk(t->left, l, q);
    while (l != NULL && l->value < t->value) {
        l = l->next;
    }
    if (l == NULL || l->value != t->value) {
        QueueEnqueue(q, t->value);
    }
    return walk(t->right, l, q);
}

Queue contains(struct node *t, int n, struct listnode *l) {
    Queue q = QueueNew();
    walk(t, l, q);
    return q;
}
