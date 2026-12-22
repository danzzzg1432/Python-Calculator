// Reference solution: O(n)

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "list.h"

void printEveryThird(struct node *list) {
    if (list == NULL || list->next == NULL || list->next->next == NULL) {
        return;
    }

    struct node *third = list->next->next;
    printf("%d ", third->value);
    printEveryThird(third->next);
}
