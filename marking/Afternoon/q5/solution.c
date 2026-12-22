// Reference solution: O(n) expected

#include <stdlib.h>

#include "bst.h"
#include "HashTable.h"

static int height(struct node *t, HashTable ht) {
    if (t == NULL) return -1;
    int left = height(t->left, ht);
    int right = height(t->right, ht);
    int res = 1 + (left > right ? left : right);
    HashTableInsert(ht, t->value, res);
    return res;
}

void getHeights(struct node *tree, HashTable ht) {
    height(tree, ht);
}
