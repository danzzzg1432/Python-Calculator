// Linked list utility functions

// !!! DO NOT MODIFY THIS FILE !!!

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"

static struct listnode *newNode(int value);

// Creates a new empty list
struct listnode *listNew(void) {
    return NULL;
}

// Frees all memory associated with the given list
void listFree(struct listnode *list) {
    struct listnode *curr = list;
    while (curr != NULL) {
        struct listnode *temp = curr;
        curr = curr->next;
        free(temp);
    }
}

// Prints a list to stdout
void listShow(struct listnode *list) {
    printf("[");
    for (struct listnode *curr = list; curr != NULL; curr = curr->next) {
        printf("%d", curr->value);
        if (curr->next != NULL) {
            printf(", ");
        }
    }
    printf("]");
}

// Creates a list by reading integer values from a line 
struct listnode *listRead(char *line) {
    char delim[] = ", ";
    int value;

    struct listnode *head = NULL;
    struct listnode *curr = NULL;

    char *tkn = strtok(line, delim);

    while (tkn != NULL) {
        int count = sscanf(tkn, "%d", &value);
        if (count == 1) {
            if (head == NULL) {
                head = newNode(value);
                curr = head;
            } else {
                curr->next = newNode(value);
                curr = curr->next;
            }
        }
        tkn = strtok(NULL, delim);
    }

    return head;
}

// Creates a new list node
static struct listnode *newNode(int value) {
    struct listnode *n = malloc(sizeof(*n));
    if (n == NULL) {
        fprintf(stderr, "error: out of memory\n");
        exit(EXIT_FAILURE);
    }

    n->value = value;
    n->next = NULL;
    return n;
}

