/*
 * test_queue.c - test harness for the Queue ADT.
 *
 * Uses only the public interface in queue.h, so the tests stay valid
 * whatever representation queue.c chooses (circular buffer or linked list).
 */
#include "queue.h"
#include "test_harness.h"

#include <stddef.h>

/* Items are pointers; these give the tests distinct addresses to enqueue. */
static int items[] = {10, 20, 30, 40, 50};
#define N_ITEMS (sizeof items / sizeof items[0])

/* ---- creation and destruction ------------------------------------------ */

TEST(test_create_returns_empty_queue)
{
    Queue *q = queue_create();
    ASSERT_NOT_NULL(q);
    ASSERT_EQ_INT(0, queue_size(q));
    ASSERT_TRUE(queue_is_empty(q));
    queue_destroy(q);
}

TEST(test_destroy_null_does_nothing)
{
    queue_destroy(NULL);
}

TEST(test_destroy_non_empty_queue)
{
    Queue *q = queue_create();
    ASSERT_NOT_NULL(q);
    ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &items[0]));
    ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &items[1]));
    queue_destroy(q); /* must not leak; check with `make test SANITIZE=1` */
}

/* ---- enqueue, peek, dequeue --------------------------------------------- */

TEST(test_enqueue_increases_size)
{
    Queue *q = queue_create();
    ASSERT_NOT_NULL(q);
    ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &items[0]));
    ASSERT_EQ_INT(1, queue_size(q));
    ASSERT_FALSE(queue_is_empty(q));
    ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &items[1]));
    ASSERT_EQ_INT(2, queue_size(q));
    queue_destroy(q);
}

TEST(test_peek_returns_front_without_removing_it)
{
    Queue *q = queue_create();
    void *front = NULL;
    ASSERT_NOT_NULL(q);
    ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &items[0]));
    ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &items[1]));
    ASSERT_EQ_INT(QUEUE_OK, queue_peek(q, &front));
    ASSERT_EQ_PTR(&items[0], front); /* the first in, not the last */
    ASSERT_EQ_INT(2, queue_size(q));
    ASSERT_EQ_INT(QUEUE_OK, queue_peek(q, &front));
    ASSERT_EQ_PTR(&items[0], front);
    queue_destroy(q);
}

TEST(test_dequeue_returns_items_in_fifo_order)
{
    Queue *q = queue_create();
    void *out = NULL;
    size_t i;
    ASSERT_NOT_NULL(q);
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &items[i]));
    }
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_INT(QUEUE_OK, queue_dequeue(q, &out));
        ASSERT_EQ_PTR(&items[i], out);
        ASSERT_EQ_INT(N_ITEMS - i - 1, queue_size(q));
    }
    ASSERT_TRUE(queue_is_empty(q));
    queue_destroy(q);
}

TEST(test_enqueue_null_item_is_allowed)
{
    Queue *q = queue_create();
    void *out = &items[0];
    ASSERT_NOT_NULL(q);
    ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, NULL));
    ASSERT_EQ_INT(1, queue_size(q));
    ASSERT_EQ_INT(QUEUE_OK, queue_dequeue(q, &out));
    ASSERT_NULL(out);
    queue_destroy(q);
}

TEST(test_interleaved_enqueue_and_dequeue)
{
    Queue *q = queue_create();
    void *out = NULL;
    ASSERT_NOT_NULL(q);
    ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &items[0]));
    ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &items[1]));
    ASSERT_EQ_INT(QUEUE_OK, queue_dequeue(q, &out));
    ASSERT_EQ_PTR(&items[0], out);
    ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &items[2]));
    ASSERT_EQ_INT(QUEUE_OK, queue_peek(q, &out));
    ASSERT_EQ_PTR(&items[1], out);
    ASSERT_EQ_INT(QUEUE_OK, queue_dequeue(q, &out));
    ASSERT_EQ_PTR(&items[1], out);
    ASSERT_EQ_INT(QUEUE_OK, queue_dequeue(q, &out));
    ASSERT_EQ_PTR(&items[2], out);
    ASSERT_TRUE(queue_is_empty(q));
    queue_destroy(q);
}

TEST(test_emptying_then_reusing_queue)
{
    /* A linked list must reset its tail when the last item leaves. */
    Queue *q = queue_create();
    void *out = NULL;
    ASSERT_NOT_NULL(q);
    ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &items[0]));
    ASSERT_EQ_INT(QUEUE_OK, queue_dequeue(q, &out));
    ASSERT_TRUE(queue_is_empty(q));
    ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &items[1]));
    ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &items[2]));
    ASSERT_EQ_INT(QUEUE_OK, queue_dequeue(q, &out));
    ASSERT_EQ_PTR(&items[1], out);
    ASSERT_EQ_INT(QUEUE_OK, queue_dequeue(q, &out));
    ASSERT_EQ_PTR(&items[2], out);
    ASSERT_TRUE(queue_is_empty(q));
    queue_destroy(q);
}

/* ---- circular buffer edge cases ----------------------------------------- */

TEST(test_steady_state_wraps_around)
{
    /*
     * Keeps a few items in the queue while many pass through it, so a
     * circular buffer's head and back wrap past the end of the array many
     * times without the queue needing to grow.
     */
    enum { N = 1000, KEEP = 3 };
    static int many[N];
    Queue *q = queue_create();
    void *out = NULL;
    size_t in = 0, next_out = 0;
    ASSERT_NOT_NULL(q);
    for (; in < KEEP; in++) {
        ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &many[in]));
    }
    for (; in < N; in++) {
        ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &many[in]));
        ASSERT_EQ_INT(QUEUE_OK, queue_dequeue(q, &out));
        ASSERT_EQ_PTR(&many[next_out], out);
        next_out++;
        ASSERT_EQ_INT(KEEP, queue_size(q));
    }
    while (next_out < N) {
        ASSERT_EQ_INT(QUEUE_OK, queue_dequeue(q, &out));
        ASSERT_EQ_PTR(&many[next_out], out);
        next_out++;
    }
    ASSERT_TRUE(queue_is_empty(q));
    queue_destroy(q);
}

TEST(test_growing_while_wrapped_keeps_order)
{
    /*
     * The classic circular-buffer bug: growing the array while the items
     * wrap past its end, and copying them in array order instead of queue
     * order. Each round first moves the front forward by `offset`, then
     * fills the queue well past any small starting capacity. Trying every
     * offset and fill up to 40 reaches the wrapped, full state whatever
     * capacity the implementation starts with or how it grows.
     */
    enum { MAX = 40 };
    static int many[2 * MAX];
    size_t offset, fill, i;
    void *out = NULL;
    for (offset = 0; offset < MAX; offset++) {
        for (fill = 1; fill <= MAX; fill += 3) {
            Queue *q = queue_create();
            ASSERT_NOT_NULL(q);
            for (i = 0; i < offset; i++) {
                ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &many[i]));
            }
            for (i = 0; i < offset; i++) {
                ASSERT_EQ_INT(QUEUE_OK, queue_dequeue(q, &out));
            }
            for (i = 0; i < fill; i++) {
                ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &many[MAX + i]));
            }
            ASSERT_EQ_INT(fill, queue_size(q));
            for (i = 0; i < fill; i++) {
                ASSERT_EQ_INT(QUEUE_OK, queue_dequeue(q, &out));
                ASSERT_EQ_PTR(&many[MAX + i], out);
            }
            ASSERT_TRUE(queue_is_empty(q));
            queue_destroy(q);
        }
    }
}

TEST(test_many_items_grow_the_queue)
{
    enum { N = 10000 };
    static int many[N];
    Queue *q = queue_create();
    void *out = NULL;
    size_t i;
    ASSERT_NOT_NULL(q);
    for (i = 0; i < N; i++) {
        ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &many[i]));
    }
    ASSERT_EQ_INT(N, queue_size(q));
    ASSERT_EQ_INT(QUEUE_OK, queue_peek(q, &out));
    ASSERT_EQ_PTR(&many[0], out);
    for (i = 0; i < N; i++) {
        ASSERT_EQ_INT(QUEUE_OK, queue_dequeue(q, &out));
        ASSERT_EQ_PTR(&many[i], out);
    }
    ASSERT_TRUE(queue_is_empty(q));
    queue_destroy(q);
}

/* ---- clear -------------------------------------------------------------- */

TEST(test_clear_empties_queue_and_keeps_it_usable)
{
    Queue *q = queue_create();
    void *out = NULL;
    ASSERT_NOT_NULL(q);
    ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &items[0]));
    ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &items[1]));
    ASSERT_EQ_INT(QUEUE_OK, queue_dequeue(q, &out)); /* front is not at 0 */
    queue_clear(q);
    ASSERT_EQ_INT(0, queue_size(q));
    ASSERT_TRUE(queue_is_empty(q));
    ASSERT_EQ_INT(QUEUE_ERR_EMPTY, queue_peek(q, &out));
    ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &items[2]));
    ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &items[3]));
    ASSERT_EQ_INT(QUEUE_OK, queue_dequeue(q, &out));
    ASSERT_EQ_PTR(&items[2], out);
    ASSERT_EQ_INT(QUEUE_OK, queue_dequeue(q, &out));
    ASSERT_EQ_PTR(&items[3], out);
    queue_destroy(q);
}

TEST(test_clear_null_does_nothing)
{
    queue_clear(NULL);
}

/* ---- error cases -------------------------------------------------------- */

TEST(test_dequeue_on_empty_queue_fails_and_leaves_out_unchanged)
{
    Queue *q = queue_create();
    void *out = &items[0];
    ASSERT_NOT_NULL(q);
    ASSERT_EQ_INT(QUEUE_ERR_EMPTY, queue_dequeue(q, &out));
    ASSERT_EQ_PTR(&items[0], out);
    ASSERT_EQ_INT(0, queue_size(q));
    queue_destroy(q);
}

TEST(test_peek_on_empty_queue_fails_and_leaves_out_unchanged)
{
    Queue *q = queue_create();
    void *out = &items[0];
    ASSERT_NOT_NULL(q);
    ASSERT_EQ_INT(QUEUE_ERR_EMPTY, queue_peek(q, &out));
    ASSERT_EQ_PTR(&items[0], out);
    queue_destroy(q);
}

TEST(test_dequeue_after_emptying_fails)
{
    Queue *q = queue_create();
    void *out = NULL;
    ASSERT_NOT_NULL(q);
    ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &items[0]));
    ASSERT_EQ_INT(QUEUE_OK, queue_dequeue(q, &out));
    ASSERT_EQ_INT(QUEUE_ERR_EMPTY, queue_dequeue(q, &out));
    ASSERT_EQ_INT(0, queue_size(q));
    queue_destroy(q);
}

TEST(test_null_queue_arguments)
{
    void *out = &items[0];
    ASSERT_EQ_INT(QUEUE_ERR_NULL, queue_enqueue(NULL, &items[0]));
    ASSERT_EQ_INT(QUEUE_ERR_NULL, queue_dequeue(NULL, &out));
    ASSERT_EQ_INT(QUEUE_ERR_NULL, queue_peek(NULL, &out));
    ASSERT_EQ_PTR(&items[0], out);
    ASSERT_EQ_INT(0, queue_size(NULL));
    ASSERT_TRUE(queue_is_empty(NULL));
}

TEST(test_null_out_argument)
{
    Queue *q = queue_create();
    ASSERT_NOT_NULL(q);
    ASSERT_EQ_INT(QUEUE_OK, queue_enqueue(q, &items[0]));
    ASSERT_EQ_INT(QUEUE_ERR_NULL, queue_dequeue(q, NULL));
    ASSERT_EQ_INT(QUEUE_ERR_NULL, queue_peek(q, NULL));
    ASSERT_EQ_INT(1, queue_size(q));
    queue_destroy(q);
}

int main(void)
{
    /* creation and destruction */
    RUN_TEST(test_create_returns_empty_queue);
    RUN_TEST(test_destroy_null_does_nothing);
    RUN_TEST(test_destroy_non_empty_queue);
    /* enqueue, peek, dequeue */
    RUN_TEST(test_enqueue_increases_size);
    RUN_TEST(test_peek_returns_front_without_removing_it);
    RUN_TEST(test_dequeue_returns_items_in_fifo_order);
    RUN_TEST(test_enqueue_null_item_is_allowed);
    RUN_TEST(test_interleaved_enqueue_and_dequeue);
    RUN_TEST(test_emptying_then_reusing_queue);
    /* circular buffer edge cases */
    RUN_TEST(test_steady_state_wraps_around);
    RUN_TEST(test_growing_while_wrapped_keeps_order);
    RUN_TEST(test_many_items_grow_the_queue);
    /* clear */
    RUN_TEST(test_clear_empties_queue_and_keeps_it_usable);
    RUN_TEST(test_clear_null_does_nothing);
    /* error cases */
    RUN_TEST(test_dequeue_on_empty_queue_fails_and_leaves_out_unchanged);
    RUN_TEST(test_peek_on_empty_queue_fails_and_leaves_out_unchanged);
    RUN_TEST(test_dequeue_after_emptying_fails);
    RUN_TEST(test_null_queue_arguments);
    RUN_TEST(test_null_out_argument);
    return TEST_SUMMARY();
}
