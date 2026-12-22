// Main program for testing countSubtrees

// !!! DO NOT MODIFY THIS FILE !!!

#include <stdio.h>
#include <stdlib.h>

#include "bst.h"
#include "HashTable.h"

void countSubtrees(struct node *tree, HashTable ht);

static void showCounts(struct node *t, HashTable ht);

int main(void) {
    char buffer[8192];
    struct node *tree = bstNew();
    if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        tree = bstRead(buffer);
    }

    printf("Tree:\n\n");
    bstShow(tree);

    HashTable ht = HashTableNew();
    countSubtrees(tree, ht);

    printf("\nNumber of keys in hash table: %d\n", HashTableSize(ht));
    showCounts(tree, ht);

    HashTableFree(ht);
    bstFree(tree);
}

// Prints the value stored for each node of the tree, in key order
static void showCounts(struct node *t, HashTable ht) {
    if (t == NULL) return;

    showCounts(t->left, ht);
    if (HashTableContains(ht, t->value)) {
        printf("Key %d: %d\n", t->value, HashTableGet(ht, t->value));
    } else {
        printf("Key %d: missing\n", t->value);
    }
    showCounts(t->right, ht);
}
