#pragma once
#include <stddef.h>
#include <stdbool.h>

typedef struct Stack {
    size_t count;
    size_t capacity;
    void **data;
} stack_t;

stack_t *stack_new(size_t capacity);
void stack_push(stack_t *stack, void *obj);
void *stack_pop(stack_t *stack);
void *stack_peek(const stack_t *stack);
void stack_free(stack_t *stack);
bool stack_is_empty(const stack_t *stack);
