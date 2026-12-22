// Main program for testing LSD2Num

// !!! DO NOT MODIFY THIS FILE !!!

#include <stdio.h>
#include <stdlib.h>

#include "list.h"

int LSD2Num(struct node *list);

int main(void) {
    char buffer[8192] = "";

    struct node *list = NULL;
    if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        list = listRead(buffer);
    }

    printf("List: ");
    listShow(list);
    printf("\n");

    printf("LSD2Num returned: %d\n", LSD2Num(list));

    listFree(list);
}
