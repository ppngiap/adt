/*
 * queue.c - Queue ADT implementation (STUB).
 *
 * Every function below compiles but does no real work, so the test harness
 * builds and then fails. Replace each stub body with a real implementation
 * until `make test` passes.
 *
 * Choose a representation and define struct Queue here. Two common ones:
 *
 * 1. Circular buffer (ring): an array of void * used as a circle.
 *
 *        struct Queue {
 *            void  **data;
 *            size_t  capacity;   slots in data
 *            size_t  head;       index of the front item
 *            size_t  size;       number of items
 *        };
 *
 *    The back slot is (head + size) % capacity. Dequeue moves head forward
 *    by one, wrapping to 0. When the array is full, grow it; the items may
 *    wrap past the end of the array, so copy them into the new array in
 *    queue order (front first), not with a single memcpy of the old array.
 *
 * 2. Linked list: nodes with a next link, a head pointer for the front and
 *    a tail pointer for the back. Enqueue appends at the tail; dequeue
 *    removes at the head. When the last item leaves, reset the tail too.
 *
 * Callers never see this definition, so you can switch from one to the
 * other later without changing queue.h or the tests. Try both.
 */
#include "queue.h"

#include <stdlib.h>

/* TODO: define the representation.
 *
 * struct Queue {
 *     ...
 * };
 */

Queue *queue_create(void)
{
    /* TODO: allocate and initialize an empty queue. */
    return NULL;
}

void queue_destroy(Queue *q)
{
    /* TODO: free everything the queue allocated (not the items). */
    (void)q;
}

QueueStatus queue_enqueue(Queue *q, void *item)
{
    /* TODO */
    (void)q;
    (void)item;
    return QUEUE_ERR_NOT_IMPLEMENTED;
}

QueueStatus queue_dequeue(Queue *q, void **out)
{
    /* TODO */
    (void)q;
    (void)out;
    return QUEUE_ERR_NOT_IMPLEMENTED;
}

QueueStatus queue_peek(const Queue *q, void **out)
{
    /* TODO */
    (void)q;
    (void)out;
    return QUEUE_ERR_NOT_IMPLEMENTED;
}

size_t queue_size(const Queue *q)
{
    /* TODO */
    (void)q;
    return 0;
}

bool queue_is_empty(const Queue *q)
{
    /* TODO */
    (void)q;
    return false;
}

void queue_clear(Queue *q)
{
    /* TODO */
    (void)q;
}
