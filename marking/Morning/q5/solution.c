// Reference solution: O(n) expected

#include <stdlib.h>

#include "bst.h"
#include "HashTable.h"

static int count(struct node *t, HashTable ht) {
    if (t == NULL) return 0;
    int size = 1 + count(t->left, ht) + count(t->right, ht);
    HashTableInsert(ht, t->value, size);
    return size;
}

void countSubtrees(struct node *tree, HashTable ht) {
    count(tree, ht);
}
