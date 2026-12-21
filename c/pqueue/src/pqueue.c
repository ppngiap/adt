/*
 * pqueue.c - PQueue ADT implementation (STUB).
 *
 * Every function below compiles but does no real work, so the test harness
 * builds and then fails. Replace each stub body with a real implementation
 * until `make test` passes.
 *
 * The usual representation is a binary heap: a complete binary tree
 * stored in a dynamic array, with no pointers at all.
 *
 *     struct PQueue {
 *         void        **data;      the heap, data[0] is the root
 *         size_t        size;
 *         size_t        capacity;
 *         PQueueCompare cmp;
 *     };
 *
 * For the node at index i:
 *     parent = (i - 1) / 2,   left child = 2 * i + 1,   right child = 2 * i + 2
 *
 * Heap property, to keep after every operation: no item has higher
 * priority than its parent, so data[0] is always the highest-priority item
 * (cmp(data[parent], data[i]) <= 0 for every i > 0).
 *
 *   push:  put the item at the end (data[size]), then "sift up": while it
 *          has higher priority than its parent, swap the two.
 *   pop:   take data[0], move the last item to index 0, then "sift down":
 *          while it has lower priority than its higher-priority child, swap
 *          with that child. Compare against the better of the two children,
 *          and remember that a node near the end may have only a left child.
 *   heapify (pqueue_from_array): copy the items in, then sift down every
 *          node that has children, from the last one (size / 2 - 1) back
 *          to the root. This is O(n), not O(n log n).
 *
 * To see why the heap is worth it, try a second representation once the
 * tests pass, such as a sorted array (O(n) push, O(1) pop) or an unsorted
 * one (O(1) push, O(n) pop). The tests work for any of them.
 *
 * Callers never see this definition, so you can change it without changing
 * pqueue.h or the tests.
 */
#include "pqueue.h"

#include <stdlib.h>

/* TODO: define struct PQueue. */

/* ---- lifecycle ---------------------------------------------------------- */

PQueue *pqueue_create(PQueueCompare cmp)
{
    /* TODO: return NULL if cmp is NULL. */
    (void)cmp;
    return NULL;
}

PQueue *pqueue_from_array(PQueueCompare cmp, void *const items[], size_t n)
{
    /* TODO: copy items[0..n-1], then heapify. */
    (void)cmp;
    (void)items;
    (void)n;
    return NULL;
}

void pqueue_destroy(PQueue *pq)
{
    /* TODO: free the array and the queue (not the items). */
    (void)pq;
}

/* ---- adding and removing ------------------------------------------------ */

PQueueStatus pqueue_push(PQueue *pq, void *item)
{
    /* TODO: grow if full, append, sift up. */
    (void)pq;
    (void)item;
    return PQUEUE_ERR_NOT_IMPLEMENTED;
}

PQueueStatus pqueue_pop(PQueue *pq, void **out)
{
    /* TODO: take the root, move the last item to the root, sift down. */
    (void)pq;
    (void)out;
    return PQUEUE_ERR_NOT_IMPLEMENTED;
}

PQueueStatus pqueue_peek(const PQueue *pq, void **out)
{
    /* TODO */
    (void)pq;
    (void)out;
    return PQUEUE_ERR_NOT_IMPLEMENTED;
}

void pqueue_clear(PQueue *pq)
{
    /* TODO */
    (void)pq;
}

/* ---- size --------------------------------------------------------------- */

size_t pqueue_size(const PQueue *pq)
{
    /* TODO */
    (void)pq;
    return 0;
}

bool pqueue_is_empty(const PQueue *pq)
{
    /* TODO */
    (void)pq;
    return false;
}
