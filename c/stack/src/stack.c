/*
 * stack.c - Stack ADT implementation (STUB).
 *
 * Every function below compiles but does no real work, so the test harness
 * builds and then fails. Replace each stub body with a real implementation
 * until `make test` passes.
 *
 * Choose a representation and define struct Stack here, for example:
 *   - a dynamic array of void * that doubles its capacity when full, or
 *   - a singly linked list whose head is the top of the stack.
 * Callers never see this definition, so you can change it later without
 * changing stack.h or the tests.
 */
#include "stack.h"

#include <stdlib.h>

/* TODO: define the representation.
 *
 * struct Stack {
 *     ...
 * };
 */

Stack *stack_create(void)
{
    /* TODO: allocate and initialize an empty stack. */
    return NULL;
}

void stack_destroy(Stack *s)
{
    /* TODO: free everything the stack allocated (not the items). */
    (void)s;
}

StackStatus stack_push(Stack *s, void *item)
{
    /* TODO */
    (void)s;
    (void)item;
    return STACK_ERR_NOT_IMPLEMENTED;
}

StackStatus stack_pop(Stack *s, void **out)
{
    /* TODO */
    (void)s;
    (void)out;
    return STACK_ERR_NOT_IMPLEMENTED;
}

StackStatus stack_peek(const Stack *s, void **out)
{
    /* TODO */
    (void)s;
    (void)out;
    return STACK_ERR_NOT_IMPLEMENTED;
}

size_t stack_size(const Stack *s)
{
    /* TODO */
    (void)s;
    return 0;
}

bool stack_is_empty(const Stack *s)
{
    /* TODO */
    (void)s;
    return false;
}

void stack_clear(Stack *s)
{
    /* TODO */
    (void)s;
}
