// Marking driver for q1. Exits with 3 if the student modified the list.

#include <stdio.h>
#include <stdlib.h>

#include "list.h"

void printEveryThird(struct node *list);

int main(void) {
    char buffer[8192] = "";
    struct node *list = NULL;
    if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        list = listRead(buffer);
    }

    int n = 0;
    for (struct node *c = list; c != NULL; c = c->next) n++;

    // copy of every node, alongside its address
    struct node **addr = malloc((n + 1) * sizeof(*addr));
    struct node *copy = malloc((n + 1) * sizeof(*copy));
    int i = 0;
    for (struct node *c = list; c != NULL; c = c->next, i++) {
        addr[i] = c;
        copy[i] = *c;
    }

    printEveryThird(list);
    fflush(stdout);

    int modified = 0;
    for (i = 0; i < n; i++) {
        if (addr[i]->value != copy[i].value || addr[i]->next != copy[i].next) {
            modified = 1;
        }
    }

    for (i = 0; i < n; i++) free(addr[i]);
    free(addr);
    free(copy);
    return modified ? 3 : 0;
}
