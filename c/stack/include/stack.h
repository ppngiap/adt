/*
 * stack.h - Stack ADT: a last-in, first-out (LIFO) collection.
 *
 * Items are generic pointers (void *). The stack stores the pointers only:
 * it never copies, frees or dereferences the items. The caller owns the
 * items and must keep them valid while they are on the stack. NULL is a
 * valid item.
 *
 * The representation is hidden: callers get an opaque Stack * from
 * stack_create() and use only the functions below.
 *
 * The stack has no fixed capacity; it grows until memory runs out.
 */
#ifndef STACK_H
#define STACK_H

#include <stdbool.h>
#include <stddef.h>

/* Opaque stack type. Its definition is private to stack.c. */
typedef struct Stack Stack;

/* Result of an operation that can fail. */
typedef enum {
    STACK_OK = 0,              /* success */
    STACK_ERR_NULL,            /* a required pointer argument was NULL */
    STACK_ERR_EMPTY,           /* pop or peek on an empty stack */
    STACK_ERR_NOMEM,           /* memory allocation failed */
    STACK_ERR_NOT_IMPLEMENTED  /* returned only by unfinished stubs */
} StackStatus;

/*
 * Creates an empty stack.
 *
 * Returns: a new stack, or NULL if memory allocation fails.
 *          The caller must release it with stack_destroy().
 * Post:    stack_size(result) == 0.
 * Cost:    O(1).
 */
Stack *stack_create(void);

/*
 * Destroys a stack and frees the memory the stack itself uses.
 * The items are not freed: they belong to the caller.
 *
 * Pre:     s is NULL or was returned by stack_create() and not yet destroyed.
 *          Passing NULL does nothing.
 * Post:    s must not be used again.
 * Cost:    O(1) or O(n), depending on the representation.
 */
void stack_destroy(Stack *s);

/*
 * Pushes item onto the top of the stack.
 *
 * Returns: STACK_OK, STACK_ERR_NULL if s is NULL, or STACK_ERR_NOMEM if the
 *          stack could not grow (the stack is then unchanged).
 * Post:    on success, the size grows by 1 and item is on top.
 * Cost:    O(1) amortized.
 */
StackStatus stack_push(Stack *s, void *item);

/*
 * Removes the top item and stores it in *out.
 *
 * Returns: STACK_OK, STACK_ERR_NULL if s or out is NULL, or STACK_ERR_EMPTY
 *          if the stack is empty. On failure *out is left unchanged.
 * Post:    on success, the size shrinks by 1.
 * Cost:    O(1).
 */
StackStatus stack_pop(Stack *s, void **out);

/*
 * Stores the top item in *out without removing it.
 *
 * Returns: STACK_OK, STACK_ERR_NULL if s or out is NULL, or STACK_ERR_EMPTY
 *          if the stack is empty. On failure *out is left unchanged.
 * Post:    the stack is unchanged.
 * Cost:    O(1).
 */
StackStatus stack_peek(const Stack *s, void **out);

/*
 * Returns the number of items on the stack, or 0 if s is NULL.
 * Cost:    O(1).
 */
size_t stack_size(const Stack *s);

/*
 * Returns true if the stack holds no items. A NULL stack counts as empty.
 * Cost:    O(1).
 */
bool stack_is_empty(const Stack *s);

/*
 * Removes every item. The items are not freed. The stack stays usable.
 * Passing NULL does nothing.
 *
 * Post:    stack_size(s) == 0.
 * Cost:    O(1) or O(n), depending on the representation.
 */
void stack_clear(Stack *s);

#endif /* STACK_H */
