/*
 * test_dlist.c - test harness for the DList ADT.
 *
 * Uses only the public interface in dlist.h, so the tests stay valid
 * whatever representation dlist.c chooses.
 */
#include "dlist.h"
#include "test_harness.h"

#include <stddef.h>

/* Items are pointers; these give the tests distinct addresses to store. */
static int items[] = {10, 20, 30, 40, 50};
#define N_ITEMS (sizeof items / sizeof items[0])

/* Compares two int items by value. */
static int cmp_int(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

/* dlist_foreach / dlist_foreach_reverse callback: records each item seen. */
#define MAX_SEEN 16
typedef struct {
    void  *seen[MAX_SEEN];
    size_t count;
} Visited;

static void record(void *item, void *ctx)
{
    Visited *v = ctx;
    if (v->count < MAX_SEEN) {
        v->seen[v->count] = item;
    }
    v->count++;
}

/*
 * Checks that the list holds exactly expected[0..n-1], front to back, in all
 * three ways it can be read: by position (dlist_get), along the next links
 * (dlist_foreach) and along the prev links (dlist_foreach_reverse). A link
 * that one operation forgot to update makes the directions disagree.
 * Returns 1 if all agree with expected, 0 otherwise (so tests can ASSERT
 * on it). n must be at most MAX_SEEN.
 */
static int list_equals(const DList *l, int *const expected[], size_t n)
{
    size_t i;
    void *out = NULL;
    Visited fwd = {{NULL}, 0};
    Visited bwd = {{NULL}, 0};
    if (n > MAX_SEEN || dlist_size(l) != n) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (dlist_get(l, i, &out) != DLIST_OK || out != expected[i]) {
            return 0;
        }
    }
    if (dlist_foreach(l, record, &fwd) != DLIST_OK || fwd.count != n ||
        dlist_foreach_reverse(l, record, &bwd) != DLIST_OK || bwd.count != n) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (fwd.seen[i] != expected[i] || bwd.seen[n - 1 - i] != expected[i]) {
            return 0;
        }
    }
    return 1;
}

/* ---- lifecycle ---------------------------------------------------------- */

TEST(test_create_returns_empty_list)
{
    DList *l = dlist_create();
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(0, dlist_size(l));
    ASSERT_TRUE(dlist_is_empty(l));
    dlist_destroy(l);
}

TEST(test_destroy_null_does_nothing)
{
    dlist_destroy(NULL);
}

TEST(test_destroy_non_empty_list)
{
    DList *l = dlist_create();
    size_t i;
    ASSERT_NOT_NULL(l);
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[i]));
    }
    dlist_destroy(l); /* must not leak; check with `make test SANITIZE=1` */
}

/* ---- adding ------------------------------------------------------------- */

TEST(test_push_front_adds_in_reverse_order)
{
    DList *l = dlist_create();
    int *const expected[] = {&items[2], &items[1], &items[0]};
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_OK, dlist_push_front(l, &items[0]));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_front(l, &items[1]));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_front(l, &items[2]));
    ASSERT_TRUE(list_equals(l, expected, 3));
    ASSERT_FALSE(dlist_is_empty(l));
    dlist_destroy(l);
}

TEST(test_push_back_adds_in_order)
{
    DList *l = dlist_create();
    int *const expected[] = {&items[0], &items[1], &items[2]};
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[0]));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[1]));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[2]));
    ASSERT_TRUE(list_equals(l, expected, 3));
    dlist_destroy(l);
}

TEST(test_mixed_push_front_and_back)
{
    DList *l = dlist_create();
    int *const expected[] = {&items[2], &items[0], &items[1], &items[3]};
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[0]));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[1]));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_front(l, &items[2]));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[3]));
    ASSERT_TRUE(list_equals(l, expected, 4));
    dlist_destroy(l);
}

TEST(test_insert_at_front_middle_and_back)
{
    DList *l = dlist_create();
    int *const expected[] = {&items[0], &items[1], &items[2], &items[3]};
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_OK, dlist_insert(l, 0, &items[1]));  /* [1]       */
    ASSERT_EQ_INT(DLIST_OK, dlist_insert(l, 1, &items[3]));  /* [1 3]     */
    ASSERT_EQ_INT(DLIST_OK, dlist_insert(l, 0, &items[0]));  /* [0 1 3]   */
    ASSERT_EQ_INT(DLIST_OK, dlist_insert(l, 2, &items[2]));  /* [0 1 2 3] */
    ASSERT_TRUE(list_equals(l, expected, 4));
    dlist_destroy(l);
}

TEST(test_insert_at_size_updates_back)
{
    DList *l = dlist_create();
    void *out = NULL;
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[0]));
    ASSERT_EQ_INT(DLIST_OK, dlist_insert(l, 1, &items[1]));
    ASSERT_EQ_INT(DLIST_OK, dlist_back(l, &out));
    ASSERT_EQ_PTR(&items[1], out);
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[2]));
    ASSERT_EQ_INT(DLIST_OK, dlist_get(l, 2, &out));
    ASSERT_EQ_PTR(&items[2], out);
    dlist_destroy(l);
}

TEST(test_insert_past_end_fails)
{
    DList *l = dlist_create();
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_ERR_INDEX, dlist_insert(l, 1, &items[0]));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[0]));
    ASSERT_EQ_INT(DLIST_ERR_INDEX, dlist_insert(l, 2, &items[1]));
    ASSERT_EQ_INT(1, dlist_size(l));
    dlist_destroy(l);
}

TEST(test_null_item_is_allowed)
{
    DList *l = dlist_create();
    void *out = &items[0];
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, NULL));
    ASSERT_EQ_INT(1, dlist_size(l));
    ASSERT_EQ_INT(DLIST_OK, dlist_get(l, 0, &out));
    ASSERT_NULL(out);
    dlist_destroy(l);
}

/* ---- removing ----------------------------------------------------------- */

TEST(test_pop_front_removes_in_order)
{
    DList *l = dlist_create();
    void *out = NULL;
    size_t i;
    ASSERT_NOT_NULL(l);
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[i]));
    }
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_INT(DLIST_OK, dlist_pop_front(l, &out));
        ASSERT_EQ_PTR(&items[i], out);
        ASSERT_EQ_INT(N_ITEMS - i - 1, dlist_size(l));
    }
    ASSERT_TRUE(dlist_is_empty(l));
    dlist_destroy(l);
}

TEST(test_pop_back_removes_in_reverse_order)
{
    DList *l = dlist_create();
    void *out = NULL;
    size_t i;
    ASSERT_NOT_NULL(l);
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[i]));
    }
    for (i = N_ITEMS; i > 0; i--) {
        ASSERT_EQ_INT(DLIST_OK, dlist_pop_back(l, &out));
        ASSERT_EQ_PTR(&items[i - 1], out);
    }
    ASSERT_TRUE(dlist_is_empty(l));
    dlist_destroy(l);
}

TEST(test_pop_back_then_push_back_keeps_tail_correct)
{
    DList *l = dlist_create();
    void *out = NULL;
    int *const expected[] = {&items[0], &items[2]};
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[0]));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[1]));
    ASSERT_EQ_INT(DLIST_OK, dlist_pop_back(l, &out));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[2]));
    ASSERT_TRUE(list_equals(l, expected, 2));
    ASSERT_EQ_INT(DLIST_OK, dlist_back(l, &out));
    ASSERT_EQ_PTR(&items[2], out);
    dlist_destroy(l);
}

TEST(test_emptying_then_reusing_list)
{
    DList *l = dlist_create();
    void *out = NULL;
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[0]));
    ASSERT_EQ_INT(DLIST_OK, dlist_pop_front(l, &out));
    ASSERT_TRUE(dlist_is_empty(l));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[1]));
    ASSERT_EQ_INT(DLIST_OK, dlist_front(l, &out));
    ASSERT_EQ_PTR(&items[1], out);
    ASSERT_EQ_INT(DLIST_OK, dlist_back(l, &out));
    ASSERT_EQ_PTR(&items[1], out);
    ASSERT_EQ_INT(DLIST_OK, dlist_pop_back(l, &out));
    ASSERT_TRUE(dlist_is_empty(l));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_front(l, &items[2]));
    ASSERT_EQ_INT(DLIST_OK, dlist_back(l, &out));
    ASSERT_EQ_PTR(&items[2], out);
    dlist_destroy(l);
}

TEST(test_remove_at_front_middle_and_back)
{
    DList *l = dlist_create();
    void *out = NULL;
    size_t i;
    int *const after_middle[] = {&items[0], &items[1], &items[3], &items[4]};
    int *const after_front[]  = {&items[1], &items[3], &items[4]};
    int *const after_back[]   = {&items[1], &items[3]};
    ASSERT_NOT_NULL(l);
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[i]));
    }
    ASSERT_EQ_INT(DLIST_OK, dlist_remove(l, 2, &out));
    ASSERT_EQ_PTR(&items[2], out);
    ASSERT_TRUE(list_equals(l, after_middle, 4));
    ASSERT_EQ_INT(DLIST_OK, dlist_remove(l, 0, &out));
    ASSERT_EQ_PTR(&items[0], out);
    ASSERT_TRUE(list_equals(l, after_front, 3));
    ASSERT_EQ_INT(DLIST_OK, dlist_remove(l, 2, &out));
    ASSERT_EQ_PTR(&items[4], out);
    ASSERT_TRUE(list_equals(l, after_back, 2));
    ASSERT_EQ_INT(DLIST_OK, dlist_back(l, &out)); /* tail moved back */
    ASSERT_EQ_PTR(&items[3], out);
    dlist_destroy(l);
}

TEST(test_remove_out_of_range_fails_and_leaves_out_unchanged)
{
    DList *l = dlist_create();
    void *out = &items[4];
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_ERR_INDEX, dlist_remove(l, 0, &out));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[0]));
    ASSERT_EQ_INT(DLIST_ERR_INDEX, dlist_remove(l, 1, &out));
    ASSERT_EQ_PTR(&items[4], out);
    ASSERT_EQ_INT(1, dlist_size(l));
    dlist_destroy(l);
}

TEST(test_insert_and_remove_near_the_back)
{
    /* Positions past the middle may be reached by walking from the tail. */
    DList *l = dlist_create();
    void *out = NULL;
    size_t i;
    int *const after_insert[] = {&items[0], &items[1], &items[2], &items[3],
                                 &items[0], &items[4]};
    int *const after_remove[] = {&items[0], &items[1], &items[2], &items[0],
                                 &items[4]};
    ASSERT_NOT_NULL(l);
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[i]));
    }
    ASSERT_EQ_INT(DLIST_OK, dlist_get(l, 3, &out));
    ASSERT_EQ_PTR(&items[3], out);
    ASSERT_EQ_INT(DLIST_OK, dlist_insert(l, 4, &items[0]));
    ASSERT_TRUE(list_equals(l, after_insert, 6));
    ASSERT_EQ_INT(DLIST_OK, dlist_remove(l, 3, &out));
    ASSERT_EQ_PTR(&items[3], out);
    ASSERT_TRUE(list_equals(l, after_remove, 5));
    ASSERT_EQ_INT(DLIST_OK, dlist_set(l, 4, &items[1]));
    ASSERT_EQ_INT(DLIST_OK, dlist_back(l, &out));
    ASSERT_EQ_PTR(&items[1], out);
    dlist_destroy(l);
}

TEST(test_clear_empties_list_and_keeps_it_usable)
{
    DList *l = dlist_create();
    void *out = NULL;
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[0]));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[1]));
    dlist_clear(l);
    ASSERT_EQ_INT(0, dlist_size(l));
    ASSERT_TRUE(dlist_is_empty(l));
    ASSERT_EQ_INT(DLIST_ERR_EMPTY, dlist_front(l, &out));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[2]));
    ASSERT_EQ_INT(DLIST_OK, dlist_front(l, &out));
    ASSERT_EQ_PTR(&items[2], out);
    dlist_destroy(l);
}

TEST(test_clear_null_does_nothing)
{
    dlist_clear(NULL);
}

/* ---- reading and replacing ---------------------------------------------- */

TEST(test_front_and_back_do_not_remove)
{
    DList *l = dlist_create();
    void *out = NULL;
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[0]));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[1]));
    ASSERT_EQ_INT(DLIST_OK, dlist_front(l, &out));
    ASSERT_EQ_PTR(&items[0], out);
    ASSERT_EQ_INT(DLIST_OK, dlist_back(l, &out));
    ASSERT_EQ_PTR(&items[1], out);
    ASSERT_EQ_INT(2, dlist_size(l));
    dlist_destroy(l);
}

TEST(test_get_out_of_range_fails_and_leaves_out_unchanged)
{
    DList *l = dlist_create();
    void *out = &items[4];
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_ERR_INDEX, dlist_get(l, 0, &out));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[0]));
    ASSERT_EQ_INT(DLIST_ERR_INDEX, dlist_get(l, 1, &out));
    ASSERT_EQ_PTR(&items[4], out);
    dlist_destroy(l);
}

TEST(test_set_replaces_item)
{
    DList *l = dlist_create();
    int *const expected[] = {&items[0], &items[4], &items[2]};
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[0]));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[1]));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[2]));
    ASSERT_EQ_INT(DLIST_OK, dlist_set(l, 1, &items[4]));
    ASSERT_TRUE(list_equals(l, expected, 3));
    ASSERT_EQ_INT(DLIST_ERR_INDEX, dlist_set(l, 3, &items[4]));
    ASSERT_TRUE(list_equals(l, expected, 3));
    dlist_destroy(l);
}

/* ---- searching and traversal -------------------------------------------- */

TEST(test_find_by_pointer_identity)
{
    DList *l = dlist_create();
    size_t index = 99;
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[0]));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[1]));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[1]));
    ASSERT_EQ_INT(DLIST_OK, dlist_find(l, &items[1], NULL, &index));
    ASSERT_EQ_INT(1, index); /* the first match */
    ASSERT_EQ_INT(DLIST_ERR_NOT_FOUND, dlist_find(l, &items[3], NULL, &index));
    ASSERT_EQ_INT(1, index);
    dlist_destroy(l);
}

TEST(test_find_with_compare_function)
{
    DList *l = dlist_create();
    int key = 30; /* equal in value to items[2], but a different address */
    int missing = 99;
    size_t index = 99;
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[0]));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[1]));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[2]));
    ASSERT_EQ_INT(DLIST_ERR_NOT_FOUND, dlist_find(l, &key, NULL, &index));
    ASSERT_EQ_INT(DLIST_OK, dlist_find(l, &key, cmp_int, &index));
    ASSERT_EQ_INT(2, index);
    ASSERT_EQ_INT(DLIST_ERR_NOT_FOUND,
                  dlist_find(l, &missing, cmp_int, &index));
    dlist_destroy(l);
}

TEST(test_find_in_empty_list)
{
    DList *l = dlist_create();
    size_t index = 99;
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_ERR_NOT_FOUND, dlist_find(l, &items[0], NULL, &index));
    ASSERT_EQ_INT(99, index);
    dlist_destroy(l);
}

TEST(test_foreach_visits_front_to_back)
{
    DList *l = dlist_create();
    Visited v = {{NULL}, 0};
    size_t i;
    ASSERT_NOT_NULL(l);
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[i]));
    }
    ASSERT_EQ_INT(DLIST_OK, dlist_foreach(l, record, &v));
    ASSERT_EQ_INT(N_ITEMS, v.count);
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_PTR(&items[i], v.seen[i]);
    }
    dlist_destroy(l);
}

TEST(test_foreach_on_empty_list_visits_nothing)
{
    DList *l = dlist_create();
    Visited v = {{NULL}, 0};
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_OK, dlist_foreach(l, record, &v));
    ASSERT_EQ_INT(0, v.count);
    ASSERT_EQ_INT(DLIST_OK, dlist_foreach_reverse(l, record, &v));
    ASSERT_EQ_INT(0, v.count);
    dlist_destroy(l);
}

TEST(test_foreach_reverse_visits_back_to_front)
{
    DList *l = dlist_create();
    Visited v = {{NULL}, 0};
    size_t i;
    ASSERT_NOT_NULL(l);
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[i]));
    }
    ASSERT_EQ_INT(DLIST_OK, dlist_foreach_reverse(l, record, &v));
    ASSERT_EQ_INT(N_ITEMS, v.count);
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_PTR(&items[N_ITEMS - 1 - i], v.seen[i]);
    }
    dlist_destroy(l);
}

TEST(test_reverse_reverses_order_and_swaps_ends)
{
    DList *l = dlist_create();
    void *out = NULL;
    size_t i;
    int *const expected[] = {&items[4], &items[3], &items[2], &items[1],
                             &items[0]};
    int *const after_push[] = {&items[4], &items[3], &items[2], &items[1],
                               &items[0], &items[2]};
    ASSERT_NOT_NULL(l);
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[i]));
    }
    dlist_reverse(l);
    ASSERT_TRUE(list_equals(l, expected, N_ITEMS));
    ASSERT_EQ_INT(DLIST_OK, dlist_front(l, &out));
    ASSERT_EQ_PTR(&items[4], out);
    ASSERT_EQ_INT(DLIST_OK, dlist_back(l, &out));
    ASSERT_EQ_PTR(&items[0], out);
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[2])); /* tail is valid */
    ASSERT_TRUE(list_equals(l, after_push, N_ITEMS + 1));
    dlist_destroy(l);
}

TEST(test_reverse_empty_single_and_null)
{
    DList *l = dlist_create();
    void *out = NULL;
    ASSERT_NOT_NULL(l);
    dlist_reverse(NULL);
    dlist_reverse(l);
    ASSERT_TRUE(dlist_is_empty(l));
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[0]));
    dlist_reverse(l);
    ASSERT_EQ_INT(1, dlist_size(l));
    ASSERT_EQ_INT(DLIST_OK, dlist_front(l, &out));
    ASSERT_EQ_PTR(&items[0], out);
    ASSERT_EQ_INT(DLIST_OK, dlist_back(l, &out));
    ASSERT_EQ_PTR(&items[0], out);
    dlist_destroy(l);
}

TEST(test_many_items)
{
    enum { N = 10000 };
    static int many[N];
    DList *l = dlist_create();
    void *out = NULL;
    size_t i;
    ASSERT_NOT_NULL(l);
    for (i = 0; i < N; i++) {
        ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &many[i]));
    }
    ASSERT_EQ_INT(N, dlist_size(l));
    ASSERT_EQ_INT(DLIST_OK, dlist_get(l, N - 1, &out));
    ASSERT_EQ_PTR(&many[N - 1], out);
    ASSERT_EQ_INT(DLIST_OK, dlist_get(l, N - 2, &out));
    ASSERT_EQ_PTR(&many[N - 2], out);
    /* Empty it from both ends at once. */
    for (i = 0; i < N / 2; i++) {
        ASSERT_EQ_INT(DLIST_OK, dlist_pop_front(l, &out));
        ASSERT_EQ_PTR(&many[i], out);
        ASSERT_EQ_INT(DLIST_OK, dlist_pop_back(l, &out));
        ASSERT_EQ_PTR(&many[N - 1 - i], out);
    }
    ASSERT_TRUE(dlist_is_empty(l));
    dlist_destroy(l);
}

/* ---- error cases -------------------------------------------------------- */

TEST(test_empty_list_read_and_pop_fail_and_leave_out_unchanged)
{
    DList *l = dlist_create();
    void *out = &items[4];
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_ERR_EMPTY, dlist_front(l, &out));
    ASSERT_EQ_INT(DLIST_ERR_EMPTY, dlist_back(l, &out));
    ASSERT_EQ_INT(DLIST_ERR_EMPTY, dlist_pop_front(l, &out));
    ASSERT_EQ_INT(DLIST_ERR_EMPTY, dlist_pop_back(l, &out));
    ASSERT_EQ_PTR(&items[4], out);
    ASSERT_EQ_INT(0, dlist_size(l));
    dlist_destroy(l);
}

TEST(test_null_list_arguments)
{
    void *out = &items[4];
    size_t index = 99;
    Visited v = {{NULL}, 0};
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_push_front(NULL, &items[0]));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_push_back(NULL, &items[0]));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_insert(NULL, 0, &items[0]));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_pop_front(NULL, &out));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_pop_back(NULL, &out));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_remove(NULL, 0, &out));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_front(NULL, &out));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_back(NULL, &out));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_get(NULL, 0, &out));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_set(NULL, 0, &items[0]));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_find(NULL, &items[0], NULL, &index));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_foreach(NULL, record, &v));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_foreach_reverse(NULL, record, &v));
    ASSERT_EQ_PTR(&items[4], out);
    ASSERT_EQ_INT(99, index);
    ASSERT_EQ_INT(0, v.count);
    ASSERT_EQ_INT(0, dlist_size(NULL));
    ASSERT_TRUE(dlist_is_empty(NULL));
}

TEST(test_null_out_and_callback_arguments)
{
    DList *l = dlist_create();
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(DLIST_OK, dlist_push_back(l, &items[0]));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_pop_front(l, NULL));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_pop_back(l, NULL));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_remove(l, 0, NULL));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_front(l, NULL));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_back(l, NULL));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_get(l, 0, NULL));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_find(l, &items[0], NULL, NULL));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_foreach(l, NULL, NULL));
    ASSERT_EQ_INT(DLIST_ERR_NULL, dlist_foreach_reverse(l, NULL, NULL));
    ASSERT_EQ_INT(1, dlist_size(l));
    dlist_destroy(l);
}

int main(void)
{
    /* lifecycle */
    RUN_TEST(test_create_returns_empty_list);
    RUN_TEST(test_destroy_null_does_nothing);
    RUN_TEST(test_destroy_non_empty_list);
    /* adding */
    RUN_TEST(test_push_front_adds_in_reverse_order);
    RUN_TEST(test_push_back_adds_in_order);
    RUN_TEST(test_mixed_push_front_and_back);
    RUN_TEST(test_insert_at_front_middle_and_back);
    RUN_TEST(test_insert_at_size_updates_back);
    RUN_TEST(test_insert_past_end_fails);
    RUN_TEST(test_null_item_is_allowed);
    /* removing */
    RUN_TEST(test_pop_front_removes_in_order);
    RUN_TEST(test_pop_back_removes_in_reverse_order);
    RUN_TEST(test_pop_back_then_push_back_keeps_tail_correct);
    RUN_TEST(test_emptying_then_reusing_list);
    RUN_TEST(test_remove_at_front_middle_and_back);
    RUN_TEST(test_remove_out_of_range_fails_and_leaves_out_unchanged);
    RUN_TEST(test_insert_and_remove_near_the_back);
    RUN_TEST(test_clear_empties_list_and_keeps_it_usable);
    RUN_TEST(test_clear_null_does_nothing);
    /* reading and replacing */
    RUN_TEST(test_front_and_back_do_not_remove);
    RUN_TEST(test_get_out_of_range_fails_and_leaves_out_unchanged);
    RUN_TEST(test_set_replaces_item);
    /* searching and traversal */
    RUN_TEST(test_find_by_pointer_identity);
    RUN_TEST(test_find_with_compare_function);
    RUN_TEST(test_find_in_empty_list);
    RUN_TEST(test_foreach_visits_front_to_back);
    RUN_TEST(test_foreach_on_empty_list_visits_nothing);
    RUN_TEST(test_foreach_reverse_visits_back_to_front);
    RUN_TEST(test_reverse_reverses_order_and_swaps_ends);
    RUN_TEST(test_reverse_empty_single_and_null);
    RUN_TEST(test_many_items);
    /* error cases */
    RUN_TEST(test_empty_list_read_and_pop_fail_and_leave_out_unchanged);
    RUN_TEST(test_null_list_arguments);
    RUN_TEST(test_null_out_and_callback_arguments);
    return TEST_SUMMARY();
}
