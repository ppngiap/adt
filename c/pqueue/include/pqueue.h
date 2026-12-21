/*
 * pqueue.h - PQueue ADT: a priority queue.
 *
 * A collection where the item that comes out next is always the one with
 * the highest priority, whatever order the items went in. Priority is set
 * by a compare function given at creation: the item that orders first
 * (the smallest, by cmp) comes out first. For a max-priority queue, pass a
 * compare function that orders the other way round.
 *
 * Items with equal priority come out in an unspecified order: a priority
 * queue is not stable, so don't rely on first-in, first-out among ties.
 *
 * Items are generic pointers (void *). The queue stores the pointers only:
 * it never copies or frees the items, and reads them only through the
 * compare function. The caller owns the items, must keep them valid, and
 * must not change how they compare while they are in the queue.
 *
 * The representation is hidden: callers get an opaque PQueue * and use
 * only the functions below. The costs below are those of a binary heap.
 *
 * The queue has no fixed capacity; it grows until memory runs out.
 */
#ifndef PQUEUE_H
#define PQUEUE_H

#include <stdbool.h>
#include <stddef.h>

/* Opaque priority queue type. Its definition is private to pqueue.c. */
typedef struct PQueue PQueue;

/* Result of an operation that can fail. */
typedef enum {
    PQUEUE_OK = 0,              /* success */
    PQUEUE_ERR_NULL,            /* a required pointer argument was NULL */
    PQUEUE_ERR_EMPTY,           /* pop or peek on an empty queue */
    PQUEUE_ERR_NOMEM,           /* memory allocation failed */
    PQUEUE_ERR_NOT_IMPLEMENTED  /* returned only by unfinished stubs */
} PQueueStatus;

/*
 * Orders two items. Returns a negative value if a has higher priority
 * than b (comes out first), 0 if they have equal priority, and a positive
 * value if b has higher priority. It must be a consistent total order.
 */
typedef int (*PQueueCompare)(const void *a, const void *b);

/* ---- lifecycle ---------------------------------------------------------- */

/*
 * Creates an empty priority queue ordered by cmp.
 *
 * Returns: a new queue, or NULL if cmp is NULL or memory allocation fails.
 *          The caller must release it with pqueue_destroy().
 * Post:    pqueue_size(result) == 0.
 * Cost:    O(1).
 */
PQueue *pqueue_create(PQueueCompare cmp);

/*
 * Creates a priority queue ordered by cmp that holds items[0..n-1].
 * The array of pointers is copied: the caller may change or free it
 * afterwards. items may be NULL when n is 0.
 *
 * Returns: a new queue, or NULL if cmp is NULL, items is NULL with n > 0,
 *          or memory allocation fails.
 * Post:    pqueue_size(result) == n.
 * Cost:    O(n), by building the heap bottom-up ("heapify"), which is
 *          faster than n pushes at O(log n) each.
 */
PQueue *pqueue_from_array(PQueueCompare cmp, void *const items[], size_t n);

/*
 * Destroys a queue and frees the memory the queue itself uses.
 * The items are not freed: they belong to the caller.
 *
 * Pre:     pq is NULL or was returned by pqueue_create() or
 *          pqueue_from_array() and not yet destroyed. Passing NULL does
 *          nothing.
 * Post:    pq must not be used again.
 * Cost:    O(1).
 */
void pqueue_destroy(PQueue *pq);

/* ---- adding and removing ------------------------------------------------ */

/*
 * Adds item to the queue.
 *
 * Returns: PQUEUE_OK, PQUEUE_ERR_NULL if pq is NULL, or PQUEUE_ERR_NOMEM if
 *          the queue could not grow (the queue is then unchanged).
 * Post:    on success, the size grows by 1.
 * Cost:    O(log n) amortized.
 */
PQueueStatus pqueue_push(PQueue *pq, void *item);

/*
 * Removes the highest-priority item (the one that orders first by cmp)
 * and stores it in *out.
 *
 * Returns: PQUEUE_OK, PQUEUE_ERR_NULL if pq or out is NULL, or
 *          PQUEUE_ERR_EMPTY. On failure *out is left unchanged.
 * Post:    on success, the size shrinks by 1.
 * Cost:    O(log n).
 */
PQueueStatus pqueue_pop(PQueue *pq, void **out);

/*
 * Stores the highest-priority item in *out without removing it.
 *
 * Returns: PQUEUE_OK, PQUEUE_ERR_NULL if pq or out is NULL, or
 *          PQUEUE_ERR_EMPTY. On failure *out is left unchanged.
 * Post:    the queue is unchanged.
 * Cost:    O(1).
 */
PQueueStatus pqueue_peek(const PQueue *pq, void **out);

/*
 * Removes every item. The items are not freed. The queue stays usable.
 * Passing NULL does nothing.
 *
 * Post:    pqueue_size(pq) == 0.
 * Cost:    O(1).
 */
void pqueue_clear(PQueue *pq);

/* ---- size --------------------------------------------------------------- */

/*
 * Returns the number of items in the queue, or 0 if pq is NULL.
 * Cost:    O(1).
 */
size_t pqueue_size(const PQueue *pq);

/*
 * Returns true if the queue holds no items. A NULL queue counts as empty.
 * Cost:    O(1).
 */
bool pqueue_is_empty(const PQueue *pq);

#endif /* PQUEUE_H */
