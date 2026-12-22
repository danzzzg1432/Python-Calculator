// Marking driver for q2.
//   ./check < input     exits with 3 if the student modified the tree or list
//   ./check balanced    prints CPU seconds taken on a large balanced tree and list
//   ./check skewed      prints CPU seconds taken on a long, chain-like tree and list
// Timed runs exit with 4 if the result is wrong.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "bst.h"
#include "list.h"
#include "Queue.h"

#define BALANCED_SIZE 100000
#define SKEWED_SIZE 30000

Queue contains(struct node *t, int n, struct listnode *l);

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

// Ordered list of the values 2i + offset for 0 <= i < size
static struct listnode *orderedList(int size, int offset) {
    struct listnode *head = NULL;
    for (int i = size - 1; i >= 0; i--) {
        struct listnode *n = malloc(sizeof(*n));
        if (n == NULL) exit(EXIT_FAILURE);
        n->value = 2 * i + offset;
        n->next = head;
        head = n;
    }
    return head;
}

static int timed(const char *shape) {
    int size;
    struct node *t;
    if (strcmp(shape, "balanced") == 0) {
        size = BALANCED_SIZE;
        t = balanced(0, size - 1, 0);
    } else {
        size = SKEWED_SIZE;
        t = skewed(size, 0);
    }
    struct listnode *l = orderedList(size, 1);

    clock_t start = clock();
    Queue q = contains(t, size, l);
    double seconds = (double)(clock() - start) / CLOCKS_PER_SEC;

    // no value is shared, so the answer is every value in the tree
    if (q == NULL || QueueSize(q) != size) return 4;
    for (int i = 0; i < size; i++) {
        if (QueueDequeue(q) != 2 * i) return 4;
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

    struct node *t = readTree();
    struct snapshot s = takeSnapshot(t);

    char buffer[8192];
    struct listnode *l = NULL;
    if (fgets(buffer, sizeof(buffer), stdin) != NULL) l = listRead(buffer);
    int m = 0;
    for (struct listnode *c = l; c != NULL; c = c->next) m++;
    struct listnode **addr = malloc((m + 1) * sizeof(*addr));
    struct listnode *copy = malloc((m + 1) * sizeof(*copy));
    int i = 0;
    for (struct listnode *c = l; c != NULL; c = c->next, i++) {
        addr[i] = c;
        copy[i] = *c;
    }

    Queue q = contains(t, s.size, l);
    if (q != NULL) QueueFree(q);

    int changed = finishSnapshot(s);
    for (i = 0; i < m; i++) {
        if (addr[i]->value != copy[i].value || addr[i]->next != copy[i].next) {
            changed = 1;
        }
    }
    for (i = 0; i < m; i++) free(addr[i]);
    free(addr);
    free(copy);
    return changed ? 3 : 0;
}
