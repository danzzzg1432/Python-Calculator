// Linked list definition and interface to utility functions

// !!! DO NOT MODIFY THIS FILE !!!

#ifndef LIST_H
#define LIST_H

#include <stdio.h>
#include <stdlib.h>

struct listnode {
    int value;
    struct listnode *next;
};

// Creates a new empty list
struct listnode *listNew(void);

// Frees all memory associated with the given list
void listFree(struct listnode *list);

// Prints a list to stdout
void listShow(struct listnode *list);

// Creates a list by reading integer values from a file
struct listnode *listRead(char *line);

#endif

