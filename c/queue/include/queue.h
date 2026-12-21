/*
 * queue.h - Queue ADT: a first-in, first-out (FIFO) collection.
 *
 * Items join at the back (enqueue) and leave from the front (dequeue), so
 * they come out in the order they went in.
 *
 * Items are generic pointers (void *). The queue stores the pointers only:
 * it never copies, frees or dereferences the items. The caller owns the
 * items and must keep them valid while they are in the queue. NULL is a
 * valid item.
 *
 * The representation is hidden: callers get an opaque Queue * from
 * queue_create() and use only the functions below.
 *
 * The queue has no fixed capacity; it grows until memory runs out.
 */
#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>
#include <stddef.h>

/* Opaque queue type. Its definition is private to queue.c. */
typedef struct Queue Queue;

/* Result of an operation that can fail. */
typedef enum {
    QUEUE_OK = 0,              /* success */
    QUEUE_ERR_NULL,            /* a required pointer argument was NULL */
    QUEUE_ERR_EMPTY,           /* dequeue or peek on an empty queue */
    QUEUE_ERR_NOMEM,           /* memory allocation failed */
    QUEUE_ERR_NOT_IMPLEMENTED  /* returned only by unfinished stubs */
} QueueStatus;

/*
 * Creates an empty queue.
 *
 * Returns: a new queue, or NULL if memory allocation fails.
 *          The caller must release it with queue_destroy().
 * Post:    queue_size(result) == 0.
 * Cost:    O(1).
 */
Queue *queue_create(void);

/*
 * Destroys a queue and frees the memory the queue itself uses.
 * The items are not freed: they belong to the caller.
 *
 * Pre:     q is NULL or was returned by queue_create() and not yet
 *          destroyed. Passing NULL does nothing.
 * Post:    q must not be used again.
 * Cost:    O(1) or O(n), depending on the representation.
 */
void queue_destroy(Queue *q);

/*
 * Adds item at the back of the queue.
 *
 * Returns: QUEUE_OK, QUEUE_ERR_NULL if q is NULL, or QUEUE_ERR_NOMEM if the
 *          queue could not grow (the queue is then unchanged).
 * Post:    on success, the size grows by 1 and item is at the back.
 * Cost:    O(1) amortized.
 */
QueueStatus queue_enqueue(Queue *q, void *item);

/*
 * Removes the front item (the one enqueued earliest) and stores it in *out.
 *
 * Returns: QUEUE_OK, QUEUE_ERR_NULL if q or out is NULL, or QUEUE_ERR_EMPTY
 *          if the queue is empty. On failure *out is left unchanged.
 * Post:    on success, the size shrinks by 1.
 * Cost:    O(1).
 */
QueueStatus queue_dequeue(Queue *q, void **out);

/*
 * Stores the front item in *out without removing it.
 *
 * Returns: QUEUE_OK, QUEUE_ERR_NULL if q or out is NULL, or QUEUE_ERR_EMPTY
 *          if the queue is empty. On failure *out is left unchanged.
 * Post:    the queue is unchanged.
 * Cost:    O(1).
 */
QueueStatus queue_peek(const Queue *q, void **out);

/*
 * Returns the number of items in the queue, or 0 if q is NULL.
 * Cost:    O(1).
 */
size_t queue_size(const Queue *q);

/*
 * Returns true if the queue holds no items. A NULL queue counts as empty.
 * Cost:    O(1).
 */
bool queue_is_empty(const Queue *q);

/*
 * Removes every item. The items are not freed. The queue stays usable.
 * Passing NULL does nothing.
 *
 * Post:    queue_size(q) == 0.
 * Cost:    O(1) or O(n), depending on the representation.
 */
void queue_clear(Queue *q);

#endif /* QUEUE_H */
