/*
 * test_pqueue.c - test harness for the PQueue ADT.
 *
 * Uses only the public interface in pqueue.h, so the tests stay valid for
 * a binary heap, a sorted array or any other representation.
 *
 * Items are int *, ordered by value. Equal values may come out in any
 * order, so the tests compare values, and check that each pointer comes
 * out exactly once, but never the order of pointers to equal values.
 */
#include "pqueue.h"
#include "test_harness.h"

#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* ---- helpers ------------------------------------------------------------ */

#define ARRAY_LEN(a) (sizeof (a) / sizeof (a)[0])

/* Smallest value first (a min-priority queue). */
static int cmp_int(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

/* Largest value first (a max-priority queue). */
static int cmp_int_desc(const void *a, const void *b)
{
    return cmp_int(b, a);
}

/* A small fixed pseudo-random generator, so every run is the same. */
static unsigned long rng_state;

static void rng_seed(unsigned long seed)
{
    rng_state = seed;
}

static unsigned rng_next(unsigned bound)
{
    rng_state = rng_state * 1103515245UL + 12345UL;
    return (unsigned)((rng_state >> 16) % bound);
}

/*
 * Pops every item from pq. Returns 1 if exactly n items came out, each in
 * priority order by cmp (never one that should have come out earlier), and
 * each of &base[0] .. &base[n-1] exactly once; 0 otherwise.
 */
#define MAX_DRAIN 10000
static int drains_in_order(PQueue *pq, PQueueCompare cmp, int base[],
                           size_t n)
{
    static unsigned char seen[MAX_DRAIN];
    uintptr_t lo = (uintptr_t)&base[0];
    void *out = NULL;
    void *prev = NULL;
    size_t i;
    if (n > MAX_DRAIN || pqueue_size(pq) != n) {
        return 0;
    }
    memset(seen, 0, n);
    for (i = 0; i < n; i++) {
        uintptr_t p;
        size_t index;
        if (pqueue_pop(pq, &out) != PQUEUE_OK) {
            return 0;
        }
        p = (uintptr_t)out;
        if (p < lo || (p - lo) % sizeof (int) != 0) {
            return 0;
        }
        index = (size_t)((p - lo) / sizeof (int));
        if (index >= n || seen[index]) {
            return 0; /* not one of ours, or out twice */
        }
        seen[index] = 1;
        if (prev != NULL && cmp(prev, out) > 0) {
            return 0; /* came out after a lower-priority item */
        }
        prev = out;
    }
    return pqueue_is_empty(pq);
}

/* Pushes &values[0..n-1]. Returns 1 if every push succeeded. */
static int push_all(PQueue *pq, int values[], size_t n)
{
    size_t i;
    for (i = 0; i < n; i++) {
        if (pqueue_push(pq, &values[i]) != PQUEUE_OK) {
            return 0;
        }
    }
    return 1;
}

/* ---- lifecycle ---------------------------------------------------------- */

TEST(test_create_returns_empty_queue)
{
    PQueue *pq = pqueue_create(cmp_int);
    ASSERT_NOT_NULL(pq);
    ASSERT_EQ_INT(0, pqueue_size(pq));
    ASSERT_TRUE(pqueue_is_empty(pq));
    pqueue_destroy(pq);
}

TEST(test_create_without_compare_fails)
{
    ASSERT_NULL(pqueue_create(NULL));
}

TEST(test_destroy_null_does_nothing)
{
    pqueue_destroy(NULL);
}

TEST(test_destroy_non_empty_queue)
{
    int values[] = {3, 1, 2};
    PQueue *pq = pqueue_create(cmp_int);
    ASSERT_NOT_NULL(pq);
    ASSERT_TRUE(push_all(pq, values, ARRAY_LEN(values)));
    pqueue_destroy(pq); /* must not leak; check with `make test SANITIZE=1` */
}

/* ---- push, peek, pop ---------------------------------------------------- */

TEST(test_push_increases_size)
{
    int values[] = {5, 7};
    PQueue *pq = pqueue_create(cmp_int);
    ASSERT_NOT_NULL(pq);
    ASSERT_EQ_INT(PQUEUE_OK, pqueue_push(pq, &values[0]));
    ASSERT_EQ_INT(1, pqueue_size(pq));
    ASSERT_FALSE(pqueue_is_empty(pq));
    ASSERT_EQ_INT(PQUEUE_OK, pqueue_push(pq, &values[1]));
    ASSERT_EQ_INT(2, pqueue_size(pq));
    pqueue_destroy(pq);
}

TEST(test_peek_returns_highest_priority_without_removing_it)
{
    int values[] = {50, 30, 70};
    void *out = NULL;
    PQueue *pq = pqueue_create(cmp_int);
    ASSERT_NOT_NULL(pq);
    ASSERT_TRUE(push_all(pq, values, 3));
    ASSERT_EQ_INT(PQUEUE_OK, pqueue_peek(pq, &out));
    ASSERT_EQ_PTR(&values[1], out); /* 30, not the first or last pushed */
    ASSERT_EQ_INT(3, pqueue_size(pq));
    ASSERT_EQ_INT(PQUEUE_OK, pqueue_peek(pq, &out));
    ASSERT_EQ_PTR(&values[1], out);
    pqueue_destroy(pq);
}

TEST(test_front_changes_when_a_higher_priority_item_arrives)
{
    int values[] = {50, 30, 40, 10, 20};
    int *const front_after[] = {&values[0], &values[1], &values[1],
                                &values[3], &values[3]};
    void *out = NULL;
    size_t i;
    PQueue *pq = pqueue_create(cmp_int);
    ASSERT_NOT_NULL(pq);
    for (i = 0; i < ARRAY_LEN(values); i++) {
        ASSERT_EQ_INT(PQUEUE_OK, pqueue_push(pq, &values[i]));
        ASSERT_EQ_INT(PQUEUE_OK, pqueue_peek(pq, &out));
        ASSERT_EQ_PTR(front_after[i], out);
    }
    pqueue_destroy(pq);
}

TEST(test_pop_returns_items_in_priority_order)
{
    int values[] = {50, 30, 70, 20, 40, 60, 10};
    int expected[] = {10, 20, 30, 40, 50, 60, 70};
    void *out = NULL;
    size_t i;
    PQueue *pq = pqueue_create(cmp_int);
    ASSERT_NOT_NULL(pq);
    ASSERT_TRUE(push_all(pq, values, ARRAY_LEN(values)));
    for (i = 0; i < ARRAY_LEN(expected); i++) {
        ASSERT_EQ_INT(PQUEUE_OK, pqueue_pop(pq, &out));
        ASSERT_EQ_INT(expected[i], *(int *)out);
        ASSERT_EQ_INT(ARRAY_LEN(expected) - i - 1, pqueue_size(pq));
    }
    ASSERT_TRUE(pqueue_is_empty(pq));
    pqueue_destroy(pq);
}

TEST(test_items_pushed_in_ascending_order)
{
    enum { N = 100 };
    static int values[N];
    size_t i;
    PQueue *pq = pqueue_create(cmp_int);
    ASSERT_NOT_NULL(pq);
    for (i = 0; i < N; i++) {
        values[i] = (int)i;
    }
    ASSERT_TRUE(push_all(pq, values, N));
    ASSERT_TRUE(drains_in_order(pq, cmp_int, values, N));
    pqueue_destroy(pq);
}

TEST(test_items_pushed_in_descending_order)
{
    enum { N = 100 };
    static int values[N];
    size_t i;
    PQueue *pq = pqueue_create(cmp_int);
    ASSERT_NOT_NULL(pq);
    for (i = 0; i < N; i++) {
        values[i] = (int)(N - i);
    }
    ASSERT_TRUE(push_all(pq, values, N));
    ASSERT_TRUE(drains_in_order(pq, cmp_int, values, N));
    pqueue_destroy(pq);
}

TEST(test_reversed_compare_makes_a_max_queue)
{
    int values[] = {50, 30, 70, 20, 40};
    void *out = NULL;
    PQueue *pq = pqueue_create(cmp_int_desc);
    ASSERT_NOT_NULL(pq);
    ASSERT_TRUE(push_all(pq, values, ARRAY_LEN(values)));
    ASSERT_EQ_INT(PQUEUE_OK, pqueue_peek(pq, &out));
    ASSERT_EQ_PTR(&values[2], out); /* 70 */
    ASSERT_TRUE(drains_in_order(pq, cmp_int_desc, values, ARRAY_LEN(values)));
    pqueue_destroy(pq);
}

TEST(test_equal_priorities_all_come_out)
{
    int values[] = {5, 5, 5, 1, 1, 9, 9, 5};
    PQueue *pq = pqueue_create(cmp_int);
    ASSERT_NOT_NULL(pq);
    ASSERT_TRUE(push_all(pq, values, ARRAY_LEN(values)));
    ASSERT_TRUE(drains_in_order(pq, cmp_int, values, ARRAY_LEN(values)));
    pqueue_destroy(pq);
}

TEST(test_emptying_then_reusing_queue)
{
    int values[] = {4, 2, 8};
    void *out = NULL;
    PQueue *pq = pqueue_create(cmp_int);
    ASSERT_NOT_NULL(pq);
    ASSERT_EQ_INT(PQUEUE_OK, pqueue_push(pq, &values[0]));
    ASSERT_EQ_INT(PQUEUE_OK, pqueue_pop(pq, &out));
    ASSERT_EQ_PTR(&values[0], out);
    ASSERT_TRUE(pqueue_is_empty(pq));
    ASSERT_TRUE(push_all(pq, values, 3));
    ASSERT_TRUE(drains_in_order(pq, cmp_int, values, 3));
    pqueue_destroy(pq);
}

/* ---- heap shapes -------------------------------------------------------- */

TEST(test_every_size_up_to_64)
{
    /*
     * Every size gives a different last level in a binary heap, including
     * a last parent with only a left child. Each size is tried with
     * random values (with repeats).
     */
    enum { MAX = 64 };
    static int values[MAX];
    size_t n, i;
    rng_seed(7);
    for (n = 1; n <= MAX; n++) {
        PQueue *pq = pqueue_create(cmp_int);
        ASSERT_NOT_NULL(pq);
        for (i = 0; i < n; i++) {
            values[i] = (int)rng_next(20);
        }
        ASSERT_TRUE(push_all(pq, values, n));
        ASSERT_TRUE(drains_in_order(pq, cmp_int, values, n));
        pqueue_destroy(pq);
    }
}

TEST(test_random_operations_match_a_simple_model)
{
    /*
     * Mixes pushes and pops at random and checks every result against a
     * model that just counts how many of each value are in the queue.
     */
    enum { STEPS = 20000, RANGE = 100 };
    static int pool[STEPS];
    static size_t model[RANGE];
    size_t model_size = 0, used = 0, step;
    void *out = NULL;
    PQueue *pq = pqueue_create(cmp_int);
    ASSERT_NOT_NULL(pq);
    memset(model, 0, sizeof model);
    rng_seed(2024);
    for (step = 0; step < STEPS; step++) {
        if (model_size == 0 || rng_next(10) < 6) {
            pool[used] = (int)rng_next(RANGE);
            ASSERT_EQ_INT(PQUEUE_OK, pqueue_push(pq, &pool[used]));
            model[pool[used]]++;
            model_size++;
            used++;
        } else {
            int expected = 0;
            while (model[expected] == 0) {
                expected++;
            }
            ASSERT_EQ_INT(PQUEUE_OK, pqueue_peek(pq, &out));
            ASSERT_EQ_INT(expected, *(int *)out);
            ASSERT_EQ_INT(PQUEUE_OK, pqueue_pop(pq, &out));
            ASSERT_EQ_INT(expected, *(int *)out);
            model[expected]--;
            model_size--;
        }
        ASSERT_EQ_INT(model_size, pqueue_size(pq));
    }
    pqueue_destroy(pq);
}

TEST(test_many_items_in_random_order)
{
    enum { N = 10000 };
    static int values[N];
    size_t i;
    PQueue *pq = pqueue_create(cmp_int);
    ASSERT_NOT_NULL(pq);
    rng_seed(99);
    for (i = 0; i < N; i++) {
        values[i] = (int)rng_next(1000000);
    }
    ASSERT_TRUE(push_all(pq, values, N));
    ASSERT_TRUE(drains_in_order(pq, cmp_int, values, N));
    pqueue_destroy(pq);
}

/* ---- building from an array --------------------------------------------- */

TEST(test_from_array_builds_a_queue)
{
    int values[] = {50, 30, 70, 20, 40, 60, 10};
    void *items[ARRAY_LEN(values)];
    void *out = NULL;
    size_t i;
    PQueue *pq;
    for (i = 0; i < ARRAY_LEN(values); i++) {
        items[i] = &values[i];
    }
    pq = pqueue_from_array(cmp_int, items, ARRAY_LEN(items));
    ASSERT_NOT_NULL(pq);
    ASSERT_EQ_INT(ARRAY_LEN(values), pqueue_size(pq));
    ASSERT_EQ_INT(PQUEUE_OK, pqueue_peek(pq, &out));
    ASSERT_EQ_PTR(&values[6], out); /* 10 */
    ASSERT_TRUE(drains_in_order(pq, cmp_int, values, ARRAY_LEN(values)));
    pqueue_destroy(pq);
}

TEST(test_from_array_copies_the_array)
{
    int values[] = {3, 1, 2};
    int other = -1;
    void *items[3];
    size_t i;
    PQueue *pq;
    for (i = 0; i < 3; i++) {
        items[i] = &values[i];
    }
    pq = pqueue_from_array(cmp_int, items, 3);
    ASSERT_NOT_NULL(pq);
    for (i = 0; i < 3; i++) {
        items[i] = &other; /* the queue must not see this */
    }
    ASSERT_TRUE(drains_in_order(pq, cmp_int, values, 3));
    pqueue_destroy(pq);
}

TEST(test_from_array_every_size_up_to_64)
{
    enum { MAX = 64 };
    static int values[MAX];
    static void *items[MAX];
    size_t n, i;
    rng_seed(11);
    for (n = 1; n <= MAX; n++) {
        PQueue *pq;
        for (i = 0; i < n; i++) {
            values[i] = (int)rng_next(20);
            items[i] = &values[i];
        }
        pq = pqueue_from_array(cmp_int, items, n);
        ASSERT_NOT_NULL(pq);
        ASSERT_TRUE(drains_in_order(pq, cmp_int, values, n));
        pqueue_destroy(pq);
    }
}

TEST(test_from_array_then_push_more)
{
    int values[] = {40, 20, 60, 10, 50, 30};
    void *items[3];
    PQueue *pq;
    items[0] = &values[0];
    items[1] = &values[1];
    items[2] = &values[2];
    pq = pqueue_from_array(cmp_int, items, 3);
    ASSERT_NOT_NULL(pq);
    ASSERT_EQ_INT(PQUEUE_OK, pqueue_push(pq, &values[3]));
    ASSERT_EQ_INT(PQUEUE_OK, pqueue_push(pq, &values[4]));
    ASSERT_EQ_INT(PQUEUE_OK, pqueue_push(pq, &values[5]));
    ASSERT_TRUE(drains_in_order(pq, cmp_int, values, ARRAY_LEN(values)));
    pqueue_destroy(pq);
}

TEST(test_from_array_many_items)
{
    enum { N = 10000 };
    static int values[N];
    static void *items[N];
    size_t i;
    PQueue *pq;
    rng_seed(5);
    for (i = 0; i < N; i++) {
        values[i] = (int)rng_next(1000000);
        items[i] = &values[i];
    }
    pq = pqueue_from_array(cmp_int, items, N);
    ASSERT_NOT_NULL(pq);
    ASSERT_TRUE(drains_in_order(pq, cmp_int, values, N));
    pqueue_destroy(pq);
}

TEST(test_from_empty_array)
{
    int value = 1;
    void *out = NULL;
    PQueue *pq = pqueue_from_array(cmp_int, NULL, 0);
    ASSERT_NOT_NULL(pq);
    ASSERT_TRUE(pqueue_is_empty(pq));
    ASSERT_EQ_INT(PQUEUE_OK, pqueue_push(pq, &value));
    ASSERT_EQ_INT(PQUEUE_OK, pqueue_pop(pq, &out));
    ASSERT_EQ_PTR(&value, out);
    pqueue_destroy(pq);
}

TEST(test_from_array_with_bad_arguments_fails)
{
    int value = 1;
    void *items[1];
    items[0] = &value;
    ASSERT_NULL(pqueue_from_array(NULL, items, 1));
    ASSERT_NULL(pqueue_from_array(cmp_int, NULL, 1));
}

/* ---- clear -------------------------------------------------------------- */

TEST(test_clear_empties_queue_and_keeps_it_usable)
{
    int values[] = {3, 1, 2};
    int fresh[] = {9, 8};
    void *out = NULL;
    PQueue *pq = pqueue_create(cmp_int);
    ASSERT_NOT_NULL(pq);
    ASSERT_TRUE(push_all(pq, values, 3));
    pqueue_clear(pq);
    ASSERT_EQ_INT(0, pqueue_size(pq));
    ASSERT_TRUE(pqueue_is_empty(pq));
    ASSERT_EQ_INT(PQUEUE_ERR_EMPTY, pqueue_peek(pq, &out));
    ASSERT_TRUE(push_all(pq, fresh, 2));
    ASSERT_TRUE(drains_in_order(pq, cmp_int, fresh, 2));
    pqueue_destroy(pq);
}

TEST(test_clear_null_does_nothing)
{
    pqueue_clear(NULL);
}

/* ---- error cases -------------------------------------------------------- */

TEST(test_pop_and_peek_on_empty_queue_fail_and_leave_out_unchanged)
{
    int marker = 0;
    void *out = &marker;
    PQueue *pq = pqueue_create(cmp_int);
    ASSERT_NOT_NULL(pq);
    ASSERT_EQ_INT(PQUEUE_ERR_EMPTY, pqueue_pop(pq, &out));
    ASSERT_EQ_INT(PQUEUE_ERR_EMPTY, pqueue_peek(pq, &out));
    ASSERT_EQ_PTR(&marker, out);
    ASSERT_EQ_INT(0, pqueue_size(pq));
    pqueue_destroy(pq);
}

TEST(test_pop_after_emptying_fails)
{
    int value = 1;
    void *out = NULL;
    PQueue *pq = pqueue_create(cmp_int);
    ASSERT_NOT_NULL(pq);
    ASSERT_EQ_INT(PQUEUE_OK, pqueue_push(pq, &value));
    ASSERT_EQ_INT(PQUEUE_OK, pqueue_pop(pq, &out));
    ASSERT_EQ_INT(PQUEUE_ERR_EMPTY, pqueue_pop(pq, &out));
    pqueue_destroy(pq);
}

TEST(test_null_queue_arguments)
{
    int marker = 0;
    void *out = &marker;
    ASSERT_EQ_INT(PQUEUE_ERR_NULL, pqueue_push(NULL, &marker));
    ASSERT_EQ_INT(PQUEUE_ERR_NULL, pqueue_pop(NULL, &out));
    ASSERT_EQ_INT(PQUEUE_ERR_NULL, pqueue_peek(NULL, &out));
    ASSERT_EQ_PTR(&marker, out);
    ASSERT_EQ_INT(0, pqueue_size(NULL));
    ASSERT_TRUE(pqueue_is_empty(NULL));
}

TEST(test_null_out_argument)
{
    int value = 1;
    PQueue *pq = pqueue_create(cmp_int);
    ASSERT_NOT_NULL(pq);
    ASSERT_EQ_INT(PQUEUE_OK, pqueue_push(pq, &value));
    ASSERT_EQ_INT(PQUEUE_ERR_NULL, pqueue_pop(pq, NULL));
    ASSERT_EQ_INT(PQUEUE_ERR_NULL, pqueue_peek(pq, NULL));
    ASSERT_EQ_INT(1, pqueue_size(pq));
    pqueue_destroy(pq);
}

int main(void)
{
    /* lifecycle */
    RUN_TEST(test_create_returns_empty_queue);
    RUN_TEST(test_create_without_compare_fails);
    RUN_TEST(test_destroy_null_does_nothing);
    RUN_TEST(test_destroy_non_empty_queue);
    /* push, peek, pop */
    RUN_TEST(test_push_increases_size);
    RUN_TEST(test_peek_returns_highest_priority_without_removing_it);
    RUN_TEST(test_front_changes_when_a_higher_priority_item_arrives);
    RUN_TEST(test_pop_returns_items_in_priority_order);
    RUN_TEST(test_items_pushed_in_ascending_order);
    RUN_TEST(test_items_pushed_in_descending_order);
    RUN_TEST(test_reversed_compare_makes_a_max_queue);
    RUN_TEST(test_equal_priorities_all_come_out);
    RUN_TEST(test_emptying_then_reusing_queue);
    /* heap shapes */
    RUN_TEST(test_every_size_up_to_64);
    RUN_TEST(test_random_operations_match_a_simple_model);
    RUN_TEST(test_many_items_in_random_order);
    /* building from an array */
    RUN_TEST(test_from_array_builds_a_queue);
    RUN_TEST(test_from_array_copies_the_array);
    RUN_TEST(test_from_array_every_size_up_to_64);
    RUN_TEST(test_from_array_then_push_more);
    RUN_TEST(test_from_array_many_items);
    RUN_TEST(test_from_empty_array);
    RUN_TEST(test_from_array_with_bad_arguments_fails);
    /* clear */
    RUN_TEST(test_clear_empties_queue_and_keeps_it_usable);
    RUN_TEST(test_clear_null_does_nothing);
    /* error cases */
    RUN_TEST(test_pop_and_peek_on_empty_queue_fail_and_leave_out_unchanged);
    RUN_TEST(test_pop_after_emptying_fails);
    RUN_TEST(test_null_queue_arguments);
    RUN_TEST(test_null_out_argument);
    return TEST_SUMMARY();
}
