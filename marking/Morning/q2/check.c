// Marking driver for q2.
//   ./check < input     exits with 3 if the student modified either tree
//   ./check balanced    prints CPU seconds taken on two large balanced trees
//   ./check skewed      prints CPU seconds taken on two long, chain-like trees
// Timed runs exit with 4 if the result is wrong.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "bst.h"
#include "Queue.h"

#define BALANCED_SIZE 100000
#define SKEWED_SIZE 30000

Queue symmDiff(struct node *t1, int n, struct node *t2, int m);

struct snapshot {
    struct node **addr;
    struct node *copy;
    int size;
};

static struct node *newTreeNode(int value) {
    struct node *n = malloc(sizeof(*n));
    if (n == NULL) exit(EXIT_FAILURE);
    *n = (struct node){.value = value};
    return n;
}

// Balanced tree of the values 2i + offset for lo <= i <= hi
static struct node *balanced(int lo, int hi, int offset) {
    if (lo > hi) return NULL;
    int mid = lo + (hi - lo) / 2;
    struct node *n = newTreeNode(2 * mid + offset);
    n->left = balanced(lo, mid - 1, offset);
    n->right = balanced(mid + 1, hi, offset);
    return n;
}

// Right-leaning chain of the values 2i + offset for 0 <= i < size
static struct node *skewed(int size, int offset) {
    struct node *root = NULL;
    for (int i = size - 1; i >= 0; i--) {
        struct node *n = newTreeNode(2 * i + offset);
        n->right = root;
        root = n;
    }
    return root;
}

static int timed(const char *shape) {
    int size;
    struct node *t1, *t2;
    if (strcmp(shape, "balanced") == 0) {
        size = BALANCED_SIZE;
        t1 = balanced(0, size - 1, 0);
        t2 = balanced(0, size - 1, 1);
    } else {
        size = SKEWED_SIZE;
        t1 = skewed(size, 0);
        t2 = skewed(size, 1);
    }

    clock_t start = clock();
    Queue q = symmDiff(t1, size, t2, size);
    double seconds = (double)(clock() - start) / CLOCKS_PER_SEC;

    // no value is shared, so the answer is 0, 1, 2, ..., 2 * size - 1
    if (q == NULL || QueueSize(q) != 2 * size) return 4;
    for (int i = 0; i < 2 * size; i++) {
        if (QueueDequeue(q) != i) return 4;
    }
    printf("\n%f\n", seconds);
    return 0;
}

static int treeSize(struct node *t) {
    return t == NULL ? 0 : 1 + treeSize(t->left) + treeSize(t->right);
}

static void record(struct node *t, struct snapshot *s) {
    if (t == NULL) return;
    s->addr[s->size] = t;
    s->copy[s->size] = *t;
    s->size++;
    record(t->left, s);
    record(t->right, s);
}

static struct snapshot takeSnapshot(struct node *t) {
    int n = treeSize(t);
    struct snapshot s = {
        malloc((n + 1) * sizeof(struct node *)),
        malloc((n + 1) * sizeof(struct node)),
        0,
    };
    record(t, &s);
    return s;
}

// Returns 1 if the tree changed. Frees the tree and the snapshot.
static int finishSnapshot(struct snapshot s) {
    int changed = 0;
    for (int i = 0; i < s.size; i++) {
        struct node *now = s.addr[i];
        struct node *old = &s.copy[i];
        if (now->value != old->value || now->left != old->left ||
            now->right != old->right) {
            changed = 1;
        }
    }
    for (int i = 0; i < s.size; i++) free(s.addr[i]);
    free(s.addr);
    free(s.copy);
    return changed;
}

static struct node *readTree(void) {
    char buffer[8192];
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) return NULL;
    return bstRead(buffer);
}

int main(int argc, char *argv[]) {
    if (argc > 1) return timed(argv[1]);

    struct node *t1 = readTree();
    struct node *t2 = readTree();
    struct snapshot s1 = takeSnapshot(t1);
    struct snapshot s2 = takeSnapshot(t2);

    Queue q = symmDiff(t1, s1.size, t2, s2.size);
    if (q != NULL) QueueFree(q);

    int changed1 = finishSnapshot(s1);
    int changed2 = finishSnapshot(s2);
    return changed1 || changed2 ? 3 : 0;
}
