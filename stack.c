#include "stack.h"
#include <stdlib.h>

void *stack_peek(const stack_t *stack) {
    if (stack->count == 0) return NULL;

    return stack->data[stack->count-1];
}

bool stack_is_empty(const stack_t *stack) {
    return stack->count == 0;
}

void stack_free(stack_t *stack) {
    if (!stack) return;

    if (stack->data) {
        free(stack->data);
    }

    free(stack);
}

void *stack_pop(stack_t *stack) {
    if (stack->count == 0) return NULL;

    stack->count--;
    return stack->data[stack->count];
}

void stack_push(stack_t *stack, void *obj) {
    if (stack->count == stack->capacity) {
        stack->capacity *= 2;
        void** new_data = realloc(stack->data, stack->capacity * sizeof(void *));

        if (!new_data) {
            stack->capacity /= 2;
            exit(1);
        }

        stack->data = new_data;
    }

    stack->data[stack->count] = obj;
    stack->count++;
}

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