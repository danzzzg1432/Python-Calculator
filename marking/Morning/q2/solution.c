// Reference solution: O(n + m)
// Flatten both trees in order, then merge, skipping values in both.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "bst.h"
#include "Queue.h"

static void flatten(struct node *t, Queue q) {
    if (t == NULL) return;
    flatten(t->left, q);
    QueueEnqueue(q, t->value);
    flatten(t->right, q);
}

Queue symmDiff(struct node *t1, int n, struct node *t2, int m) {
    Queue q1 = QueueNew();
    Queue q2 = QueueNew();
    Queue res = QueueNew();
    flatten(t1, q1);
    flatten(t2, q2);

    while (QueueSize(q1) > 0 && QueueSize(q2) > 0) {
        int a = QueuePeek(q1);
        int b = QueuePeek(q2);
        if (a < b) {
            QueueEnqueue(res, QueueDequeue(q1));
        } else if (b < a) {
            QueueEnqueue(res, QueueDequeue(q2));
        } else {
            QueueDequeue(q1);
            QueueDequeue(q2);
        }
    }
    while (QueueSize(q1) > 0) QueueEnqueue(res, QueueDequeue(q1));
    while (QueueSize(q2) > 0) QueueEnqueue(res, QueueDequeue(q2));

    QueueFree(q1);
    QueueFree(q2);
    return res;
}
