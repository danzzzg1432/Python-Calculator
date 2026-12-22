// Main program for testing printEveryThird

// !!! DO NOT MODIFY THIS FILE !!!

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

    printf("List: ");
    listShow(list);
    printf("\n");

    printf("Output: ");
    printEveryThird(list);
    printf("\n");

    listFree(list);
}
