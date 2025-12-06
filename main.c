#include <stdio.h>
#include <stdlib.h>

#include "stack.h"

int main(void) {
    stack_t *stack = stack_new(10);

    int *val = malloc(sizeof(int));
    *val = 1;

    int *val2 = malloc(sizeof(int));
    *val2 = 2;

    int *val3 = malloc(sizeof(int));
    *val3 = 3;

    stack_push(stack, val);
    stack_push(stack, val2);
    stack_push(stack, val3);

    printf("%d\n", *((int *)stack_peek(stack)));

    while (!stack_is_empty(stack)) {
        int *value = stack_pop(stack);
        printf("%d\n", *value);
        free(value);
    }

    return 0;
}