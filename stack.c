#include "stack.h"
#include <stdlib.h>

stack_t *stack_new(const size_t capacity) {
    stack_t *stack = malloc(sizeof(stack_t));

    if (!stack) return NULL;

    stack->count = 0;
    stack->capacity = capacity;

    stack->data = malloc(sizeof(void *) * capacity);

    if (!stack->data) {
        free(stack);
        return NULL;
    }

    return stack;
}