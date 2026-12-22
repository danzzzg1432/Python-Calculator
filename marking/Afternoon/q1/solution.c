// Reference solution: O(n)

#include <stdlib.h>

#include "list.h"

int LSD2Num(struct node *list) {
    if (list == NULL) return 0;
    return list->value + 10 * LSD2Num(list->next);
}
