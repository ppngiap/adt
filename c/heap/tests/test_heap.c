/*
 * test_heap.c - test harness for the Heap ADT.
 *
 * Uses only the public interface in heap.h. Items are int *, compared by
 * value with cmp_int. Equal values may come out in any order, so the
 * tests compare values, and check that each pointer comes out exactly
 * once, but never the order of pointers to equal values.
 */
#include "heap.h"
#include "test_harness.h"

#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* ---- helpers ------------------------------------------------------------ */

#define ARRAY_LEN(a) (sizeof (a) / sizeof (a)[0])
#define BAD_KIND ((HeapKind)42)

static int cmp_int(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

/* Orders the other way round: a different function from cmp_int. */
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

/* Returns 1 if a may come out before b in a heap of this kind. */
static int in_order(HeapKind kind, const void *a, const void *b)
{
    int c = cmp_int(a, b);
    return kind == HEAP_MIN ? c <= 0 : c >= 0;
}

/*
 * Returns 1 if p points at one of base[0..n-1] that seen[] has not marked
 * yet, and marks it; 0 otherwise.
 */
static int mark_once(const void *p, int base[], size_t n,
                     unsigned char seen[])
{
    uintptr_t lo = (uintptr_t)&base[0];
    uintptr_t q = (uintptr_t)p;
    size_t index;
    if (q < lo || (q - lo) % sizeof (int) != 0) {
        return 0;
    }
    index = (size_t)((q - lo) / sizeof (int));
    if (index >= n || seen[index]) {
        return 0;
    }
    seen[index] = 1;
    return 1;
}

/*
 * Pops every item from h. Returns 1 if exactly n came out, in heap order
 * for `kind`, and each of &base[0] .. &base[n-1] exactly once; 0 otherwise.
 */
#define MAX_ITEMS 10000
static unsigned char seen[MAX_ITEMS];

static int drains_in_order(Heap *h, HeapKind kind, int base[], size_t n)
{
    void *out = NULL;
    void *prev = NULL;
    size_t i;
    if (n > MAX_ITEMS || heap_size(h) != n) {
        return 0;
    }
    memset(seen, 0, n);
    for (i = 0; i < n; i++) {
        if (heap_pop(h, &out) != HEAP_OK || !mark_once(out, base, n, seen)) {
            return 0;
        }
        if (prev != NULL && !in_order(kind, prev, out)) {
            return 0;
        }
        prev = out;
    }
    return heap_is_empty(h);
}

/*
 * Returns 1 if items[0..n-1] is in ascending order by cmp and holds each
 * of &base[0] .. &base[n-1] exactly once; 0 otherwise.
 */
static int sorted_permutation(void *items[], int base[], size_t n,
                              HeapCompare cmp)
{
    size_t i;
    if (n > MAX_ITEMS) {
        return 0;
    }
    memset(seen, 0, n);
    for (i = 0; i < n; i++) {
        if (!mark_once(items[i], base, n, seen)) {
            return 0;
        }
        if (i > 0 && cmp(items[i - 1], items[i]) > 0) {
            return 0;
        }
    }
    return 1;
}

static int push_all(Heap *h, int values[], size_t n)
{
    size_t i;
    for (i = 0; i < n; i++) {
        if (heap_push(h, &values[i]) != HEAP_OK) {
            return 0;
        }
    }
    return 1;
}

/*
 * A model of a heap's contents for values 0..RANGE-1: how many of each.
 * The top is the smallest or largest value with a non-zero count.
 */
#define RANGE 100
typedef struct {
    size_t count[RANGE];
    size_t size;
} Model;

static int model_top(const Model *m, HeapKind kind)
{
    int v;
    if (kind == HEAP_MIN) {
        for (v = 0; m->count[v] == 0; v++) {
        }
    } else {
        for (v = RANGE - 1; m->count[v] == 0; v--) {
        }
    }
    return v;
}

/* ---- lifecycle ---------------------------------------------------------- */

TEST(test_create_returns_empty_heap)
{
    Heap *min = heap_create(HEAP_MIN, cmp_int);
    Heap *max = heap_create(HEAP_MAX, cmp_int);
    ASSERT_NOT_NULL(min);
    ASSERT_NOT_NULL(max);
    ASSERT_EQ_INT(0, heap_size(min));
    ASSERT_TRUE(heap_is_empty(min));
    ASSERT_TRUE(heap_is_empty(max));
    heap_destroy(min);
    heap_destroy(max);
}

TEST(test_create_with_bad_arguments_fails)
{
    ASSERT_NULL(heap_create(HEAP_MIN, NULL));
    ASSERT_NULL(heap_create(BAD_KIND, cmp_int));
}

TEST(test_destroy_null_does_nothing)
{
    heap_destroy(NULL);
}

TEST(test_destroy_non_empty_heap)
{
    int values[] = {3, 1, 2};
    Heap *h = heap_create(HEAP_MIN, cmp_int);
    ASSERT_NOT_NULL(h);
    ASSERT_TRUE(push_all(h, values, 3));
    heap_destroy(h); /* must not leak; check with `make test SANITIZE=1` */
}

/* ---- push, peek, pop ---------------------------------------------------- */

TEST(test_min_heap_puts_the_smallest_on_top)
{
    int values[] = {50, 30, 70, 20, 40, 60, 10};
    void *out = NULL;
    Heap *h = heap_create(HEAP_MIN, cmp_int);
    ASSERT_NOT_NULL(h);
    ASSERT_TRUE(push_all(h, values, ARRAY_LEN(values)));
    ASSERT_EQ_INT(7, heap_size(h));
    ASSERT_EQ_INT(HEAP_OK, heap_peek(h, &out));
    ASSERT_EQ_PTR(&values[6], out); /* 10 */
    ASSERT_EQ_INT(7, heap_size(h)); /* peek does not remove */
    ASSERT_TRUE(drains_in_order(h, HEAP_MIN, values, ARRAY_LEN(values)));
    heap_destroy(h);
}

TEST(test_max_heap_puts_the_largest_on_top)
{
    int values[] = {50, 30, 70, 20, 40, 60, 10};
    void *out = NULL;
    Heap *h = heap_create(HEAP_MAX, cmp_int); /* same compare function */
    ASSERT_NOT_NULL(h);
    ASSERT_TRUE(push_all(h, values, ARRAY_LEN(values)));
    ASSERT_EQ_INT(HEAP_OK, heap_peek(h, &out));
    ASSERT_EQ_PTR(&values[2], out); /* 70 */
    ASSERT_TRUE(drains_in_order(h, HEAP_MAX, values, ARRAY_LEN(values)));
    heap_destroy(h);
}

TEST(test_top_changes_as_items_arrive)
{
    int values[] = {50, 30, 40, 10, 20, 90};
    int *const min_top[] = {&values[0], &values[1], &values[1],
                            &values[3], &values[3], &values[3]};
    int *const max_top[] = {&values[0], &values[0], &values[0],
                            &values[0], &values[0], &values[5]};
    void *out = NULL;
    size_t i;
    Heap *min = heap_create(HEAP_MIN, cmp_int);
    Heap *max = heap_create(HEAP_MAX, cmp_int);
    ASSERT_NOT_NULL(min);
    ASSERT_NOT_NULL(max);
    for (i = 0; i < ARRAY_LEN(values); i++) {
        ASSERT_EQ_INT(HEAP_OK, heap_push(min, &values[i]));
        ASSERT_EQ_INT(HEAP_OK, heap_push(max, &values[i]));
        ASSERT_EQ_INT(HEAP_OK, heap_peek(min, &out));
        ASSERT_EQ_PTR(min_top[i], out);
        ASSERT_EQ_INT(HEAP_OK, heap_peek(max, &out));
        ASSERT_EQ_PTR(max_top[i], out);
    }
    heap_destroy(min);
    heap_destroy(max);
}

TEST(test_equal_values_all_come_out)
{
    int values[] = {5, 5, 5, 1, 1, 9, 9, 5};
    Heap *min = heap_create(HEAP_MIN, cmp_int);
    Heap *max = heap_create(HEAP_MAX, cmp_int);
    ASSERT_NOT_NULL(min);
    ASSERT_NOT_NULL(max);
    ASSERT_TRUE(push_all(min, values, ARRAY_LEN(values)));
    ASSERT_TRUE(push_all(max, values, ARRAY_LEN(values)));
    ASSERT_TRUE(drains_in_order(min, HEAP_MIN, values, ARRAY_LEN(values)));
    ASSERT_TRUE(drains_in_order(max, HEAP_MAX, values, ARRAY_LEN(values)));
    heap_destroy(min);
    heap_destroy(max);
}

TEST(test_every_size_up_to_64_both_kinds)
{
    enum { MAX = 64 };
    static int values[MAX];
    HeapKind kinds[] = {HEAP_MIN, HEAP_MAX};
    size_t k, n, i;
    rng_seed(7);
    for (k = 0; k < 2; k++) {
        for (n = 1; n <= MAX; n++) {
            Heap *h = heap_create(kinds[k], cmp_int);
            ASSERT_NOT_NULL(h);
            for (i = 0; i < n; i++) {
                values[i] = (int)rng_next(20);
            }
            ASSERT_TRUE(push_all(h, values, n));
            ASSERT_TRUE(drains_in_order(h, kinds[k], values, n));
            heap_destroy(h);
        }
    }
}

TEST(test_many_items)
{
    enum { N = 10000 };
    static int values[N];
    size_t i;
    Heap *h = heap_create(HEAP_MAX, cmp_int);
    ASSERT_NOT_NULL(h);
    rng_seed(99);
    for (i = 0; i < N; i++) {
        values[i] = (int)rng_next(1000000);
    }
    ASSERT_TRUE(push_all(h, values, N));
    ASSERT_TRUE(drains_in_order(h, HEAP_MAX, values, N));
    heap_destroy(h);
}

/* ---- from_array --------------------------------------------------------- */

TEST(test_from_array_builds_a_heap_and_copies_the_array)
{
    int values[] = {50, 30, 70, 20, 40, 60, 10};
    int other = -1;
    void *items[ARRAY_LEN(values)];
    void *out = NULL;
    size_t i;
    Heap *h;
    for (i = 0; i < ARRAY_LEN(values); i++) {
        items[i] = &values[i];
    }
    h = heap_from_array(HEAP_MAX, cmp_int, items, ARRAY_LEN(items));
    ASSERT_NOT_NULL(h);
    for (i = 0; i < ARRAY_LEN(items); i++) {
        items[i] = &other; /* the heap must not see this */
    }
    ASSERT_EQ_INT(HEAP_OK, heap_peek(h, &out));
    ASSERT_EQ_PTR(&values[2], out); /* 70 */
    ASSERT_TRUE(drains_in_order(h, HEAP_MAX, values, ARRAY_LEN(values)));
    heap_destroy(h);
}

TEST(test_from_array_every_size_up_to_64_both_kinds)
{
    enum { MAX = 64 };
    static int values[MAX];
    static void *items[MAX];
    HeapKind kinds[] = {HEAP_MIN, HEAP_MAX};
    size_t k, n, i;
    rng_seed(11);
    for (k = 0; k < 2; k++) {
        for (n = 1; n <= MAX; n++) {
            Heap *h;
            for (i = 0; i < n; i++) {
                values[i] = (int)rng_next(20);
                items[i] = &values[i];
            }
            h = heap_from_array(kinds[k], cmp_int, items, n);
            ASSERT_NOT_NULL(h);
            ASSERT_TRUE(drains_in_order(h, kinds[k], values, n));
            heap_destroy(h);
        }
    }
}

TEST(test_from_empty_array_then_push)
{
    int value = 1;
    void *out = NULL;
    Heap *h = heap_from_array(HEAP_MIN, cmp_int, NULL, 0);
    ASSERT_NOT_NULL(h);
    ASSERT_TRUE(heap_is_empty(h));
    ASSERT_EQ_INT(HEAP_OK, heap_push(h, &value));
    ASSERT_EQ_INT(HEAP_OK, heap_pop(h, &out));
    ASSERT_EQ_PTR(&value, out);
    heap_destroy(h);
}

TEST(test_from_array_with_bad_arguments_fails)
{
    int value = 1;
    void *items[1];
    items[0] = &value;
    ASSERT_NULL(heap_from_array(HEAP_MIN, NULL, items, 1));
    ASSERT_NULL(heap_from_array(BAD_KIND, cmp_int, items, 1));
    ASSERT_NULL(heap_from_array(HEAP_MIN, cmp_int, NULL, 1));
}

/* ---- replace ------------------------------------------------------------ */

TEST(test_replace_returns_old_top_and_adds_item)
{
    int values[] = {20, 50, 30};
    int incoming = 40;
    int expected_values[] = {30, 40, 50};
    void *out = NULL;
    size_t i;
    Heap *h = heap_create(HEAP_MIN, cmp_int);
    ASSERT_NOT_NULL(h);
    ASSERT_TRUE(push_all(h, values, 3));
    ASSERT_EQ_INT(HEAP_OK, heap_replace(h, &incoming, &out));
    ASSERT_EQ_PTR(&values[0], out); /* the old top, 20 */
    ASSERT_EQ_INT(3, heap_size(h));
    for (i = 0; i < 3; i++) {
        ASSERT_EQ_INT(HEAP_OK, heap_pop(h, &out));
        ASSERT_EQ_INT(expected_values[i], *(int *)out);
    }
    heap_destroy(h);
}

TEST(test_replace_with_a_new_top)
{
    /* Unlike pushpop, replace returns the old top even if item is better. */
    int values[] = {20, 50, 30};
    int incoming = 5;
    void *out = NULL;
    Heap *h = heap_create(HEAP_MIN, cmp_int);
    ASSERT_NOT_NULL(h);
    ASSERT_TRUE(push_all(h, values, 3));
    ASSERT_EQ_INT(HEAP_OK, heap_replace(h, &incoming, &out));
    ASSERT_EQ_PTR(&values[0], out);
    ASSERT_EQ_INT(HEAP_OK, heap_peek(h, &out));
    ASSERT_EQ_PTR(&incoming, out);
    heap_destroy(h);
}

TEST(test_replace_on_empty_heap_fails_and_changes_nothing)
{
    int incoming = 5;
    int marker = 0;
    void *out = &marker;
    Heap *h = heap_create(HEAP_MIN, cmp_int);
    ASSERT_NOT_NULL(h);
    ASSERT_EQ_INT(HEAP_ERR_EMPTY, heap_replace(h, &incoming, &out));
    ASSERT_EQ_PTR(&marker, out);
    ASSERT_TRUE(heap_is_empty(h)); /* item was not added */
    heap_destroy(h);
}

/* ---- pushpop ------------------------------------------------------------ */

TEST(test_pushpop_returns_old_top_when_item_is_worse)
{
    int values[] = {20, 50, 30};
    int incoming = 40;
    void *out = NULL;
    Heap *h = heap_create(HEAP_MIN, cmp_int);
    ASSERT_NOT_NULL(h);
    ASSERT_TRUE(push_all(h, values, 3));
    ASSERT_EQ_INT(HEAP_OK, heap_pushpop(h, &incoming, &out));
    ASSERT_EQ_PTR(&values[0], out); /* 20 */
    ASSERT_EQ_INT(3, heap_size(h));
    ASSERT_EQ_INT(HEAP_OK, heap_peek(h, &out));
    ASSERT_EQ_PTR(&values[2], out); /* 30 is the new top */
    heap_destroy(h);
}

TEST(test_pushpop_returns_item_when_it_would_be_on_top)
{
    int values[] = {20, 50, 30};
    int incoming = 5;
    void *out = NULL;
    Heap *h = heap_create(HEAP_MIN, cmp_int);
    ASSERT_NOT_NULL(h);
    ASSERT_TRUE(push_all(h, values, 3));
    ASSERT_EQ_INT(HEAP_OK, heap_pushpop(h, &incoming, &out));
    ASSERT_EQ_PTR(&incoming, out); /* straight back out */
    ASSERT_EQ_INT(3, heap_size(h));
    ASSERT_TRUE(drains_in_order(h, HEAP_MIN, values, 3)); /* unchanged */
    heap_destroy(h);
}

TEST(test_pushpop_on_empty_heap_returns_item)
{
    int incoming = 5;
    void *out = NULL;
    Heap *h = heap_create(HEAP_MAX, cmp_int);
    ASSERT_NOT_NULL(h);
    ASSERT_EQ_INT(HEAP_OK, heap_pushpop(h, &incoming, &out));
    ASSERT_EQ_PTR(&incoming, out);
    ASSERT_TRUE(heap_is_empty(h));
    heap_destroy(h);
}

TEST(test_pushpop_on_max_heap)
{
    int values[] = {20, 50, 30};
    int bigger = 60, smaller = 40;
    void *out = NULL;
    Heap *h = heap_create(HEAP_MAX, cmp_int);
    ASSERT_NOT_NULL(h);
    ASSERT_TRUE(push_all(h, values, 3));
    ASSERT_EQ_INT(HEAP_OK, heap_pushpop(h, &bigger, &out));
    ASSERT_EQ_PTR(&bigger, out);
    ASSERT_EQ_INT(HEAP_OK, heap_pushpop(h, &smaller, &out));
    ASSERT_EQ_PTR(&values[1], out); /* 50 */
    ASSERT_EQ_INT(HEAP_OK, heap_peek(h, &out));
    ASSERT_EQ_PTR(&smaller, out);
    heap_destroy(h);
}

TEST(test_pushpop_with_a_tie_returns_an_equal_value)
{
    int values[] = {20, 50};
    int tie = 20;
    void *out = NULL;
    Heap *h = heap_create(HEAP_MIN, cmp_int);
    ASSERT_NOT_NULL(h);
    ASSERT_TRUE(push_all(h, values, 2));
    ASSERT_EQ_INT(HEAP_OK, heap_pushpop(h, &tie, &out));
    ASSERT_EQ_INT(20, *(int *)out); /* either 20 may come out */
    ASSERT_EQ_INT(2, heap_size(h));
    ASSERT_EQ_INT(HEAP_OK, heap_peek(h, &out));
    ASSERT_EQ_INT(20, *(int *)out);
    heap_destroy(h);
}

/* ---- random operations -------------------------------------------------- */

TEST(test_random_operations_match_a_simple_model)
{
    /*
     * Mixes push, pop, replace and pushpop at random on a min-heap and a
     * max-heap, checking every result against a model that counts how
     * many of each value the heap holds.
     */
    enum { STEPS = 20000 };
    static int pool[STEPS];
    static Model model;
    HeapKind kinds[] = {HEAP_MIN, HEAP_MAX};
    size_t k, step, used;
    void *out = NULL;
    for (k = 0; k < 2; k++) {
        HeapKind kind = kinds[k];
        Heap *h = heap_create(kind, cmp_int);
        ASSERT_NOT_NULL(h);
        memset(&model, 0, sizeof model);
        used = 0;
        rng_seed(2024 + k);
        for (step = 0; step < STEPS; step++) {
            unsigned op = model.size == 0 ? 0 : rng_next(10);
            int top;
            if (op < 4) { /* push */
                pool[used] = (int)rng_next(RANGE);
                ASSERT_EQ_INT(HEAP_OK, heap_push(h, &pool[used]));
                model.count[pool[used]]++;
                model.size++;
                used++;
                continue;
            }
            top = model_top(&model, kind);
            ASSERT_EQ_INT(HEAP_OK, heap_peek(h, &out));
            ASSERT_EQ_INT(top, *(int *)out);
            if (op < 7) { /* pop */
                ASSERT_EQ_INT(HEAP_OK, heap_pop(h, &out));
                ASSERT_EQ_INT(top, *(int *)out);
                model.count[top]--;
                model.size--;
            } else if (op < 9) { /* replace */
                pool[used] = (int)rng_next(RANGE);
                ASSERT_EQ_INT(HEAP_OK, heap_replace(h, &pool[used], &out));
                ASSERT_EQ_INT(top, *(int *)out);
                model.count[top]--;
                model.count[pool[used]]++;
                used++;
            } else { /* pushpop */
                int incoming = (int)rng_next(RANGE);
                int expected;
                pool[used] = incoming;
                model.count[incoming]++;
                expected = model_top(&model, kind);
                ASSERT_EQ_INT(HEAP_OK, heap_pushpop(h, &pool[used], &out));
                ASSERT_EQ_INT(expected, *(int *)out);
                model.count[expected]--;
                used++;
            }
            ASSERT_EQ_INT(model.size, heap_size(h));
        }
        heap_destroy(h);
    }
}

/* ---- merge -------------------------------------------------------------- */

TEST(test_merge_moves_every_item)
{
    int values[] = {50, 30, 70, 20, 40, 60, 10, 80};
    int more = 5;
    void *out = NULL;
    Heap *h = heap_create(HEAP_MIN, cmp_int);
    Heap *other = heap_create(HEAP_MIN, cmp_int);
    ASSERT_NOT_NULL(h);
    ASSERT_NOT_NULL(other);
    ASSERT_TRUE(push_all(h, values, 3));
    ASSERT_TRUE(push_all(other, values + 3, 5));
    ASSERT_EQ_INT(HEAP_OK, heap_merge(h, other));
    ASSERT_EQ_INT(8, heap_size(h));
    ASSERT_TRUE(heap_is_empty(other));
    ASSERT_EQ_INT(HEAP_OK, heap_push(other, &more)); /* other still works */
    ASSERT_EQ_INT(HEAP_OK, heap_pop(other, &out));
    ASSERT_EQ_PTR(&more, out);
    ASSERT_TRUE(drains_in_order(h, HEAP_MIN, values, 8));
    heap_destroy(h);
    heap_destroy(other);
}

TEST(test_merge_with_empty_heaps)
{
    int values[] = {3, 1, 2};
    Heap *h = heap_create(HEAP_MAX, cmp_int);
    Heap *empty = heap_create(HEAP_MAX, cmp_int);
    Heap *target = heap_create(HEAP_MAX, cmp_int);
    ASSERT_NOT_NULL(h);
    ASSERT_NOT_NULL(empty);
    ASSERT_NOT_NULL(target);
    ASSERT_TRUE(push_all(h, values, 3));
    ASSERT_EQ_INT(HEAP_OK, heap_merge(h, empty)); /* nothing to move */
    ASSERT_EQ_INT(3, heap_size(h));
    ASSERT_EQ_INT(HEAP_OK, heap_merge(target, h)); /* into an empty heap */
    ASSERT_TRUE(heap_is_empty(h));
    ASSERT_TRUE(drains_in_order(target, HEAP_MAX, values, 3));
    heap_destroy(h);
    heap_destroy(empty);
    heap_destroy(target);
}

TEST(test_merge_large_heaps)
{
    enum { N = 10000, SPLIT = 3000 };
    static int values[N];
    size_t i;
    Heap *h = heap_create(HEAP_MAX, cmp_int);
    Heap *other = heap_create(HEAP_MAX, cmp_int);
    ASSERT_NOT_NULL(h);
    ASSERT_NOT_NULL(other);
    rng_seed(31);
    for (i = 0; i < N; i++) {
        values[i] = (int)rng_next(1000000);
    }
    ASSERT_TRUE(push_all(h, values, SPLIT));
    ASSERT_TRUE(push_all(other, values + SPLIT, N - SPLIT));
    ASSERT_EQ_INT(HEAP_OK, heap_merge(h, other));
    ASSERT_TRUE(drains_in_order(h, HEAP_MAX, values, N));
    heap_destroy(h);
    heap_destroy(other);
}

TEST(test_merge_mismatched_heaps_fails_and_changes_nothing)
{
    int a[] = {1, 2};
    int b[] = {3, 4};
    Heap *min = heap_create(HEAP_MIN, cmp_int);
    Heap *max = heap_create(HEAP_MAX, cmp_int);
    Heap *other_cmp = heap_create(HEAP_MIN, cmp_int_desc);
    ASSERT_NOT_NULL(min);
    ASSERT_NOT_NULL(max);
    ASSERT_NOT_NULL(other_cmp);
    ASSERT_TRUE(push_all(min, a, 2));
    ASSERT_TRUE(push_all(max, b, 2));
    ASSERT_EQ_INT(HEAP_ERR_MISMATCH, heap_merge(min, max));
    ASSERT_EQ_INT(HEAP_ERR_MISMATCH, heap_merge(min, other_cmp));
    ASSERT_EQ_INT(HEAP_ERR_SAME, heap_merge(min, min));
    ASSERT_TRUE(drains_in_order(min, HEAP_MIN, a, 2));
    ASSERT_TRUE(drains_in_order(max, HEAP_MAX, b, 2));
    heap_destroy(min);
    heap_destroy(max);
    heap_destroy(other_cmp);
}

/* ---- heap_sort ---------------------------------------------------------- */

TEST(test_sort_small_array)
{
    int values[] = {50, 30, 70, 20, 40, 60, 10};
    void *items[ARRAY_LEN(values)];
    size_t i;
    for (i = 0; i < ARRAY_LEN(values); i++) {
        items[i] = &values[i];
    }
    ASSERT_EQ_INT(HEAP_OK, heap_sort(items, ARRAY_LEN(items), cmp_int));
    ASSERT_TRUE(sorted_permutation(items, values, ARRAY_LEN(values), cmp_int));
    ASSERT_EQ_PTR(&values[6], items[0]); /* 10 */
    ASSERT_EQ_PTR(&values[2], items[6]); /* 70 */
}

TEST(test_sort_every_size_up_to_64)
{
    enum { MAX = 64 };
    static int values[MAX];
    static void *items[MAX];
    size_t n, i;
    rng_seed(3);
    for (n = 0; n <= MAX; n++) {
        for (i = 0; i < n; i++) {
            values[i] = (int)rng_next(20);
            items[i] = &values[i];
        }
        ASSERT_EQ_INT(HEAP_OK, heap_sort(items, n, cmp_int));
        ASSERT_TRUE(sorted_permutation(items, values, n, cmp_int));
    }
}

TEST(test_sort_special_orders)
{
    enum { N = 200 };
    static int values[N];
    static void *items[N];
    size_t i, pattern;
    for (pattern = 0; pattern < 3; pattern++) {
        for (i = 0; i < N; i++) {
            values[i] = pattern == 0 ? (int)i        /* already sorted */
                      : pattern == 1 ? (int)(N - i)  /* reversed */
                      : 7;                           /* all equal */
            items[i] = &values[i];
        }
        ASSERT_EQ_INT(HEAP_OK, heap_sort(items, N, cmp_int));
        ASSERT_TRUE(sorted_permutation(items, values, N, cmp_int));
    }
}

TEST(test_sort_descending_with_reversed_compare)
{
    int values[] = {3, 9, 1, 7, 5};
    void *items[ARRAY_LEN(values)];
    size_t i;
    for (i = 0; i < ARRAY_LEN(values); i++) {
        items[i] = &values[i];
    }
    ASSERT_EQ_INT(HEAP_OK, heap_sort(items, ARRAY_LEN(items), cmp_int_desc));
    ASSERT_TRUE(sorted_permutation(items, values, ARRAY_LEN(values),
                                   cmp_int_desc));
    ASSERT_EQ_PTR(&values[1], items[0]); /* 9 */
}

TEST(test_sort_many_items)
{
    enum { N = 10000 };
    static int values[N];
    static void *items[N];
    size_t i;
    rng_seed(77);
    for (i = 0; i < N; i++) {
        values[i] = (int)rng_next(1000000);
        items[i] = &values[i];
    }
    ASSERT_EQ_INT(HEAP_OK, heap_sort(items, N, cmp_int));
    ASSERT_TRUE(sorted_permutation(items, values, N, cmp_int));
}

TEST(test_sort_with_bad_arguments)
{
    int value = 1;
    void *items[1];
    items[0] = &value;
    ASSERT_EQ_INT(HEAP_ERR_NULL, heap_sort(items, 1, NULL));
    ASSERT_EQ_INT(HEAP_ERR_NULL, heap_sort(NULL, 1, cmp_int));
    ASSERT_EQ_PTR(&value, items[0]);
    ASSERT_EQ_INT(HEAP_OK, heap_sort(NULL, 0, cmp_int));
}

/* ---- clear -------------------------------------------------------------- */

TEST(test_clear_empties_heap_and_keeps_it_usable)
{
    int values[] = {3, 1, 2};
    int fresh[] = {9, 8};
    void *out = NULL;
    Heap *h = heap_create(HEAP_MIN, cmp_int);
    ASSERT_NOT_NULL(h);
    ASSERT_TRUE(push_all(h, values, 3));
    heap_clear(h);
    ASSERT_EQ_INT(0, heap_size(h));
    ASSERT_TRUE(heap_is_empty(h));
    ASSERT_EQ_INT(HEAP_ERR_EMPTY, heap_peek(h, &out));
    ASSERT_TRUE(push_all(h, fresh, 2));
    ASSERT_TRUE(drains_in_order(h, HEAP_MIN, fresh, 2));
    heap_destroy(h);
}

TEST(test_clear_null_does_nothing)
{
    heap_clear(NULL);
}

/* ---- error cases -------------------------------------------------------- */

TEST(test_pop_and_peek_on_empty_heap_fail_and_leave_out_unchanged)
{
    int marker = 0;
    void *out = &marker;
    Heap *h = heap_create(HEAP_MIN, cmp_int);
    ASSERT_NOT_NULL(h);
    ASSERT_EQ_INT(HEAP_ERR_EMPTY, heap_pop(h, &out));
    ASSERT_EQ_INT(HEAP_ERR_EMPTY, heap_peek(h, &out));
    ASSERT_EQ_PTR(&marker, out);
    heap_destroy(h);
}

TEST(test_null_heap_arguments)
{
    int marker = 0;
    void *out = &marker;
    Heap *h = heap_create(HEAP_MIN, cmp_int);
    ASSERT_NOT_NULL(h);
    ASSERT_EQ_INT(HEAP_ERR_NULL, heap_push(NULL, &marker));
    ASSERT_EQ_INT(HEAP_ERR_NULL, heap_pop(NULL, &out));
    ASSERT_EQ_INT(HEAP_ERR_NULL, heap_peek(NULL, &out));
    ASSERT_EQ_INT(HEAP_ERR_NULL, heap_replace(NULL, &marker, &out));
    ASSERT_EQ_INT(HEAP_ERR_NULL, heap_pushpop(NULL, &marker, &out));
    ASSERT_EQ_INT(HEAP_ERR_NULL, heap_merge(NULL, h));
    ASSERT_EQ_INT(HEAP_ERR_NULL, heap_merge(h, NULL));
    ASSERT_EQ_PTR(&marker, out);
    ASSERT_EQ_INT(0, heap_size(NULL));
    ASSERT_TRUE(heap_is_empty(NULL));
    heap_destroy(h);
}

TEST(test_null_out_argument)
{
    int value = 1, incoming = 2;
    Heap *h = heap_create(HEAP_MIN, cmp_int);
    ASSERT_NOT_NULL(h);
    ASSERT_EQ_INT(HEAP_OK, heap_push(h, &value));
    ASSERT_EQ_INT(HEAP_ERR_NULL, heap_pop(h, NULL));
    ASSERT_EQ_INT(HEAP_ERR_NULL, heap_peek(h, NULL));
    ASSERT_EQ_INT(HEAP_ERR_NULL, heap_replace(h, &incoming, NULL));
    ASSERT_EQ_INT(HEAP_ERR_NULL, heap_pushpop(h, &incoming, NULL));
    ASSERT_EQ_INT(1, heap_size(h));
    heap_destroy(h);
}

int main(void)
{
    /* lifecycle */
    RUN_TEST(test_create_returns_empty_heap);
    RUN_TEST(test_create_with_bad_arguments_fails);
    RUN_TEST(test_destroy_null_does_nothing);
    RUN_TEST(test_destroy_non_empty_heap);
    /* push, peek, pop */
    RUN_TEST(test_min_heap_puts_the_smallest_on_top);
    RUN_TEST(test_max_heap_puts_the_largest_on_top);
    RUN_TEST(test_top_changes_as_items_arrive);
    RUN_TEST(test_equal_values_all_come_out);
    RUN_TEST(test_every_size_up_to_64_both_kinds);
    RUN_TEST(test_many_items);
    /* from_array */
    RUN_TEST(test_from_array_builds_a_heap_and_copies_the_array);
    RUN_TEST(test_from_array_every_size_up_to_64_both_kinds);
    RUN_TEST(test_from_empty_array_then_push);
    RUN_TEST(test_from_array_with_bad_arguments_fails);
    /* replace */
    RUN_TEST(test_replace_returns_old_top_and_adds_item);
    RUN_TEST(test_replace_with_a_new_top);
    RUN_TEST(test_replace_on_empty_heap_fails_and_changes_nothing);
    /* pushpop */
    RUN_TEST(test_pushpop_returns_old_top_when_item_is_worse);
    RUN_TEST(test_pushpop_returns_item_when_it_would_be_on_top);
    RUN_TEST(test_pushpop_on_empty_heap_returns_item);
    RUN_TEST(test_pushpop_on_max_heap);
    RUN_TEST(test_pushpop_with_a_tie_returns_an_equal_value);
    /* random operations */
    RUN_TEST(test_random_operations_match_a_simple_model);
    /* merge */
    RUN_TEST(test_merge_moves_every_item);
    RUN_TEST(test_merge_with_empty_heaps);
    RUN_TEST(test_merge_large_heaps);
    RUN_TEST(test_merge_mismatched_heaps_fails_and_changes_nothing);
    /* heap_sort */
    RUN_TEST(test_sort_small_array);
    RUN_TEST(test_sort_every_size_up_to_64);
    RUN_TEST(test_sort_special_orders);
    RUN_TEST(test_sort_descending_with_reversed_compare);
    RUN_TEST(test_sort_many_items);
    RUN_TEST(test_sort_with_bad_arguments);
    /* clear */
    RUN_TEST(test_clear_empties_heap_and_keeps_it_usable);
    RUN_TEST(test_clear_null_does_nothing);
    /* error cases */
    RUN_TEST(test_pop_and_peek_on_empty_heap_fail_and_leave_out_unchanged);
    RUN_TEST(test_null_heap_arguments);
    RUN_TEST(test_null_out_argument);
    return TEST_SUMMARY();
}
