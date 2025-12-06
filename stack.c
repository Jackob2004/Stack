#include "stack.h"

#include <assert.h>
#include <stdlib.h>

/**
 *
 * @param stack stack this function operates on
 * @return void pointer, null when stack length is 0
 */
void *stack_peek(const stack_t *stack) {
    assert(stack != NULL);
    if (stack->count == 0) return NULL;

    return stack->data[stack->count-1];
}

bool stack_is_empty(const stack_t *stack) {
    assert(stack != NULL);
    return stack->count == 0;
}

/**
 *
 * Function expects caller to free individual objects the pointers point to
 * @param stack stack this function operates on
 */
void stack_free(stack_t *stack) {
    if (!stack) return;

    if (stack->data) {
        free(stack->data);
    }

    free(stack);
}

/**
 *
 * @param stack stack this function operates on
 * @return void pointer, null when stack length is 0
 */
void *stack_pop(stack_t *stack) {
    assert(stack != NULL);
    if (stack->count == 0) return NULL;

    stack->count--;
    return stack->data[stack->count];
}

/**
 *
 * @param stack stack this function operates on
 * @param obj void pointer to push onto the stack
 * @return true on success, false on failure
 */
bool stack_push(stack_t *stack, void *obj) {
    assert(stack != NULL);
    if (stack->count == stack->capacity) {
        stack->capacity *= 2;
        void** new_data = realloc(stack->data, stack->capacity * sizeof(void *));

        if (!new_data) {
            stack->capacity /= 2;
            return false;
        }

        stack->data = new_data;
    }

    stack->data[stack->count] = obj;
    stack->count++;
    return true;
}

/**
 *
 * @param capacity initial capacity
 * @return newly created stack struct, null on failure or setting capacity to 0
 */
stack_t *stack_new(const size_t capacity) {
    if (capacity == 0) return NULL;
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