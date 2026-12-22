// Marking driver for q5.
//   ./check < input   exits with 3 if the student modified the tree
//   ./check skewed    prints CPU seconds taken on a long, chain-like tree
// Timed runs exit with 4 if the result is wrong.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "bst.h"
#include "HashTable.h"

#define SKEWED_SIZE 30000

void countSubtrees(struct node *tree, HashTable ht);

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

// Right-leaning chain of the values 0 to size - 1
static struct node *skewed(int size) {
    struct node *root = NULL;
    for (int i = size - 1; i >= 0; i--) {
        struct node *n = newTreeNode(i);
        n->right = root;
        root = n;
    }
    return root;
}

static int timed(void) {
    struct node *t = skewed(SKEWED_SIZE);
    HashTable ht = HashTableNew();

    clock_t start = clock();
    countSubtrees(t, ht);
    double seconds = (double)(clock() - start) / CLOCKS_PER_SEC;

    if (HashTableSize(ht) != SKEWED_SIZE) return 4;
    for (int i = 0; i < SKEWED_SIZE; i++) {
        if (!HashTableContains(ht, i)) return 4;
        if (HashTableGet(ht, i) != SKEWED_SIZE - i) return 4;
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

int main(int argc, char *argv[]) {
    if (argc > 1) return timed();

    char buffer[8192];
    struct node *t = NULL;
    if (fgets(buffer, sizeof(buffer), stdin) != NULL) t = bstRead(buffer);
    struct snapshot s = takeSnapshot(t);

    HashTable ht = HashTableNew();
    countSubtrees(t, ht);
    HashTableFree(ht);

    return finishSnapshot(s) ? 3 : 0;
}
