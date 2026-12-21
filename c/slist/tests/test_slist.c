/*
 * test_slist.c - test harness for the SList ADT.
 *
 * Uses only the public interface in slist.h, so the tests stay valid
 * whatever representation slist.c chooses.
 */
#include "slist.h"
#include "test_harness.h"

#include <stddef.h>

/* Items are pointers; these give the tests distinct addresses to store. */
static int items[] = {10, 20, 30, 40, 50};
#define N_ITEMS (sizeof items / sizeof items[0])

/*
 * Checks that the list holds exactly expected[0..n-1], front to back, using
 * slist_get. Returns 1 if it does, 0 otherwise (so tests can ASSERT on it).
 */
static int list_equals(const SList *l, int *const expected[], size_t n)
{
    size_t i;
    void *out = NULL;
    if (slist_size(l) != n) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (slist_get(l, i, &out) != SLIST_OK || out != expected[i]) {
            return 0;
        }
    }
    return 1;
}

/* Compares two int items by value. */
static int cmp_int(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

/* slist_foreach callback: records each item it sees. */
typedef struct {
    void  *seen[16];
    size_t count;
} Visited;

static void record(void *item, void *ctx)
{
    Visited *v = ctx;
    if (v->count < sizeof v->seen / sizeof v->seen[0]) {
        v->seen[v->count] = item;
    }
    v->count++;
}

/* ---- lifecycle ---------------------------------------------------------- */

TEST(test_create_returns_empty_list)
{
    SList *l = slist_create();
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(0, slist_size(l));
    ASSERT_TRUE(slist_is_empty(l));
    slist_destroy(l);
}

TEST(test_destroy_null_does_nothing)
{
    slist_destroy(NULL);
}

TEST(test_destroy_non_empty_list)
{
    SList *l = slist_create();
    size_t i;
    ASSERT_NOT_NULL(l);
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[i]));
    }
    slist_destroy(l); /* must not leak; check with `make test SANITIZE=1` */
}

/* ---- adding ------------------------------------------------------------- */

TEST(test_push_front_adds_in_reverse_order)
{
    SList *l = slist_create();
    int *const expected[] = {&items[2], &items[1], &items[0]};
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_OK, slist_push_front(l, &items[0]));
    ASSERT_EQ_INT(SLIST_OK, slist_push_front(l, &items[1]));
    ASSERT_EQ_INT(SLIST_OK, slist_push_front(l, &items[2]));
    ASSERT_TRUE(list_equals(l, expected, 3));
    ASSERT_FALSE(slist_is_empty(l));
    slist_destroy(l);
}

TEST(test_push_back_adds_in_order)
{
    SList *l = slist_create();
    int *const expected[] = {&items[0], &items[1], &items[2]};
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[0]));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[1]));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[2]));
    ASSERT_TRUE(list_equals(l, expected, 3));
    slist_destroy(l);
}

TEST(test_mixed_push_front_and_back)
{
    SList *l = slist_create();
    int *const expected[] = {&items[2], &items[0], &items[1], &items[3]};
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[0]));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[1]));
    ASSERT_EQ_INT(SLIST_OK, slist_push_front(l, &items[2]));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[3]));
    ASSERT_TRUE(list_equals(l, expected, 4));
    slist_destroy(l);
}

TEST(test_insert_at_front_middle_and_back)
{
    SList *l = slist_create();
    int *const expected[] = {&items[0], &items[1], &items[2], &items[3]};
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_OK, slist_insert(l, 0, &items[1]));  /* [1]       */
    ASSERT_EQ_INT(SLIST_OK, slist_insert(l, 1, &items[3]));  /* [1 3]     */
    ASSERT_EQ_INT(SLIST_OK, slist_insert(l, 0, &items[0]));  /* [0 1 3]   */
    ASSERT_EQ_INT(SLIST_OK, slist_insert(l, 2, &items[2]));  /* [0 1 2 3] */
    ASSERT_TRUE(list_equals(l, expected, 4));
    slist_destroy(l);
}

TEST(test_insert_at_size_updates_back)
{
    SList *l = slist_create();
    void *out = NULL;
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[0]));
    ASSERT_EQ_INT(SLIST_OK, slist_insert(l, 1, &items[1]));
    ASSERT_EQ_INT(SLIST_OK, slist_back(l, &out));
    ASSERT_EQ_PTR(&items[1], out);
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[2]));
    ASSERT_EQ_INT(SLIST_OK, slist_get(l, 2, &out));
    ASSERT_EQ_PTR(&items[2], out);
    slist_destroy(l);
}

TEST(test_insert_past_end_fails)
{
    SList *l = slist_create();
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_ERR_INDEX, slist_insert(l, 1, &items[0]));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[0]));
    ASSERT_EQ_INT(SLIST_ERR_INDEX, slist_insert(l, 2, &items[1]));
    ASSERT_EQ_INT(1, slist_size(l));
    slist_destroy(l);
}

TEST(test_null_item_is_allowed)
{
    SList *l = slist_create();
    void *out = &items[0];
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, NULL));
    ASSERT_EQ_INT(1, slist_size(l));
    ASSERT_EQ_INT(SLIST_OK, slist_get(l, 0, &out));
    ASSERT_NULL(out);
    slist_destroy(l);
}

/* ---- removing ----------------------------------------------------------- */

TEST(test_pop_front_removes_in_order)
{
    SList *l = slist_create();
    void *out = NULL;
    size_t i;
    ASSERT_NOT_NULL(l);
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[i]));
    }
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_INT(SLIST_OK, slist_pop_front(l, &out));
        ASSERT_EQ_PTR(&items[i], out);
        ASSERT_EQ_INT(N_ITEMS - i - 1, slist_size(l));
    }
    ASSERT_TRUE(slist_is_empty(l));
    slist_destroy(l);
}

TEST(test_pop_back_removes_in_reverse_order)
{
    SList *l = slist_create();
    void *out = NULL;
    size_t i;
    ASSERT_NOT_NULL(l);
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[i]));
    }
    for (i = N_ITEMS; i > 0; i--) {
        ASSERT_EQ_INT(SLIST_OK, slist_pop_back(l, &out));
        ASSERT_EQ_PTR(&items[i - 1], out);
    }
    ASSERT_TRUE(slist_is_empty(l));
    slist_destroy(l);
}

TEST(test_pop_back_then_push_back_keeps_tail_correct)
{
    SList *l = slist_create();
    void *out = NULL;
    int *const expected[] = {&items[0], &items[2]};
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[0]));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[1]));
    ASSERT_EQ_INT(SLIST_OK, slist_pop_back(l, &out));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[2]));
    ASSERT_TRUE(list_equals(l, expected, 2));
    ASSERT_EQ_INT(SLIST_OK, slist_back(l, &out));
    ASSERT_EQ_PTR(&items[2], out);
    slist_destroy(l);
}

TEST(test_emptying_then_reusing_list)
{
    SList *l = slist_create();
    void *out = NULL;
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[0]));
    ASSERT_EQ_INT(SLIST_OK, slist_pop_front(l, &out));
    ASSERT_TRUE(slist_is_empty(l));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[1]));
    ASSERT_EQ_INT(SLIST_OK, slist_front(l, &out));
    ASSERT_EQ_PTR(&items[1], out);
    ASSERT_EQ_INT(SLIST_OK, slist_back(l, &out));
    ASSERT_EQ_PTR(&items[1], out);
    ASSERT_EQ_INT(SLIST_OK, slist_pop_back(l, &out));
    ASSERT_TRUE(slist_is_empty(l));
    ASSERT_EQ_INT(SLIST_OK, slist_push_front(l, &items[2]));
    ASSERT_EQ_INT(SLIST_OK, slist_back(l, &out));
    ASSERT_EQ_PTR(&items[2], out);
    slist_destroy(l);
}

TEST(test_remove_at_front_middle_and_back)
{
    SList *l = slist_create();
    void *out = NULL;
    size_t i;
    int *const after_middle[] = {&items[0], &items[1], &items[3], &items[4]};
    int *const after_front[]  = {&items[1], &items[3], &items[4]};
    int *const after_back[]   = {&items[1], &items[3]};
    ASSERT_NOT_NULL(l);
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[i]));
    }
    ASSERT_EQ_INT(SLIST_OK, slist_remove(l, 2, &out));
    ASSERT_EQ_PTR(&items[2], out);
    ASSERT_TRUE(list_equals(l, after_middle, 4));
    ASSERT_EQ_INT(SLIST_OK, slist_remove(l, 0, &out));
    ASSERT_EQ_PTR(&items[0], out);
    ASSERT_TRUE(list_equals(l, after_front, 3));
    ASSERT_EQ_INT(SLIST_OK, slist_remove(l, 2, &out));
    ASSERT_EQ_PTR(&items[4], out);
    ASSERT_TRUE(list_equals(l, after_back, 2));
    ASSERT_EQ_INT(SLIST_OK, slist_back(l, &out)); /* tail moved back */
    ASSERT_EQ_PTR(&items[3], out);
    slist_destroy(l);
}

TEST(test_remove_out_of_range_fails_and_leaves_out_unchanged)
{
    SList *l = slist_create();
    void *out = &items[4];
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_ERR_INDEX, slist_remove(l, 0, &out));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[0]));
    ASSERT_EQ_INT(SLIST_ERR_INDEX, slist_remove(l, 1, &out));
    ASSERT_EQ_PTR(&items[4], out);
    ASSERT_EQ_INT(1, slist_size(l));
    slist_destroy(l);
}

TEST(test_clear_empties_list_and_keeps_it_usable)
{
    SList *l = slist_create();
    void *out = NULL;
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[0]));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[1]));
    slist_clear(l);
    ASSERT_EQ_INT(0, slist_size(l));
    ASSERT_TRUE(slist_is_empty(l));
    ASSERT_EQ_INT(SLIST_ERR_EMPTY, slist_front(l, &out));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[2]));
    ASSERT_EQ_INT(SLIST_OK, slist_front(l, &out));
    ASSERT_EQ_PTR(&items[2], out);
    slist_destroy(l);
}

TEST(test_clear_null_does_nothing)
{
    slist_clear(NULL);
}

/* ---- reading and replacing ---------------------------------------------- */

TEST(test_front_and_back_do_not_remove)
{
    SList *l = slist_create();
    void *out = NULL;
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[0]));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[1]));
    ASSERT_EQ_INT(SLIST_OK, slist_front(l, &out));
    ASSERT_EQ_PTR(&items[0], out);
    ASSERT_EQ_INT(SLIST_OK, slist_back(l, &out));
    ASSERT_EQ_PTR(&items[1], out);
    ASSERT_EQ_INT(2, slist_size(l));
    slist_destroy(l);
}

TEST(test_get_out_of_range_fails_and_leaves_out_unchanged)
{
    SList *l = slist_create();
    void *out = &items[4];
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_ERR_INDEX, slist_get(l, 0, &out));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[0]));
    ASSERT_EQ_INT(SLIST_ERR_INDEX, slist_get(l, 1, &out));
    ASSERT_EQ_PTR(&items[4], out);
    slist_destroy(l);
}

TEST(test_set_replaces_item)
{
    SList *l = slist_create();
    int *const expected[] = {&items[0], &items[4], &items[2]};
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[0]));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[1]));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[2]));
    ASSERT_EQ_INT(SLIST_OK, slist_set(l, 1, &items[4]));
    ASSERT_TRUE(list_equals(l, expected, 3));
    ASSERT_EQ_INT(SLIST_ERR_INDEX, slist_set(l, 3, &items[4]));
    ASSERT_TRUE(list_equals(l, expected, 3));
    slist_destroy(l);
}

/* ---- searching and traversal -------------------------------------------- */

TEST(test_find_by_pointer_identity)
{
    SList *l = slist_create();
    size_t index = 99;
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[0]));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[1]));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[1]));
    ASSERT_EQ_INT(SLIST_OK, slist_find(l, &items[1], NULL, &index));
    ASSERT_EQ_INT(1, index); /* the first match */
    ASSERT_EQ_INT(SLIST_ERR_NOT_FOUND, slist_find(l, &items[3], NULL, &index));
    ASSERT_EQ_INT(1, index);
    slist_destroy(l);
}

TEST(test_find_with_compare_function)
{
    SList *l = slist_create();
    int key = 30; /* equal in value to items[2], but a different address */
    int missing = 99;
    size_t index = 99;
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[0]));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[1]));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[2]));
    ASSERT_EQ_INT(SLIST_ERR_NOT_FOUND, slist_find(l, &key, NULL, &index));
    ASSERT_EQ_INT(SLIST_OK, slist_find(l, &key, cmp_int, &index));
    ASSERT_EQ_INT(2, index);
    ASSERT_EQ_INT(SLIST_ERR_NOT_FOUND,
                  slist_find(l, &missing, cmp_int, &index));
    slist_destroy(l);
}

TEST(test_find_in_empty_list)
{
    SList *l = slist_create();
    size_t index = 99;
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_ERR_NOT_FOUND, slist_find(l, &items[0], NULL, &index));
    ASSERT_EQ_INT(99, index);
    slist_destroy(l);
}

TEST(test_foreach_visits_front_to_back)
{
    SList *l = slist_create();
    Visited v = {{NULL}, 0};
    size_t i;
    ASSERT_NOT_NULL(l);
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[i]));
    }
    ASSERT_EQ_INT(SLIST_OK, slist_foreach(l, record, &v));
    ASSERT_EQ_INT(N_ITEMS, v.count);
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_PTR(&items[i], v.seen[i]);
    }
    slist_destroy(l);
}

TEST(test_foreach_on_empty_list_visits_nothing)
{
    SList *l = slist_create();
    Visited v = {{NULL}, 0};
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_OK, slist_foreach(l, record, &v));
    ASSERT_EQ_INT(0, v.count);
    slist_destroy(l);
}

TEST(test_reverse_reverses_order_and_swaps_ends)
{
    SList *l = slist_create();
    void *out = NULL;
    size_t i;
    int *const expected[] = {&items[4], &items[3], &items[2], &items[1],
                             &items[0]};
    int *const after_push[] = {&items[4], &items[3], &items[2], &items[1],
                               &items[0], &items[2]};
    ASSERT_NOT_NULL(l);
    for (i = 0; i < N_ITEMS; i++) {
        ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[i]));
    }
    slist_reverse(l);
    ASSERT_TRUE(list_equals(l, expected, N_ITEMS));
    ASSERT_EQ_INT(SLIST_OK, slist_front(l, &out));
    ASSERT_EQ_PTR(&items[4], out);
    ASSERT_EQ_INT(SLIST_OK, slist_back(l, &out));
    ASSERT_EQ_PTR(&items[0], out);
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[2])); /* tail is valid */
    ASSERT_TRUE(list_equals(l, after_push, N_ITEMS + 1));
    slist_destroy(l);
}

TEST(test_reverse_empty_single_and_null)
{
    SList *l = slist_create();
    void *out = NULL;
    ASSERT_NOT_NULL(l);
    slist_reverse(NULL);
    slist_reverse(l);
    ASSERT_TRUE(slist_is_empty(l));
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[0]));
    slist_reverse(l);
    ASSERT_EQ_INT(1, slist_size(l));
    ASSERT_EQ_INT(SLIST_OK, slist_front(l, &out));
    ASSERT_EQ_PTR(&items[0], out);
    ASSERT_EQ_INT(SLIST_OK, slist_back(l, &out));
    ASSERT_EQ_PTR(&items[0], out);
    slist_destroy(l);
}

TEST(test_many_items)
{
    enum { N = 10000 };
    static int many[N];
    SList *l = slist_create();
    void *out = NULL;
    size_t i;
    ASSERT_NOT_NULL(l);
    for (i = 0; i < N; i++) {
        ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &many[i]));
    }
    ASSERT_EQ_INT(N, slist_size(l));
    ASSERT_EQ_INT(SLIST_OK, slist_get(l, N - 1, &out));
    ASSERT_EQ_PTR(&many[N - 1], out);
    for (i = 0; i < N; i++) {
        ASSERT_EQ_INT(SLIST_OK, slist_pop_front(l, &out));
        ASSERT_EQ_PTR(&many[i], out);
    }
    ASSERT_TRUE(slist_is_empty(l));
    slist_destroy(l);
}

/* ---- error cases -------------------------------------------------------- */

TEST(test_empty_list_read_and_pop_fail_and_leave_out_unchanged)
{
    SList *l = slist_create();
    void *out = &items[4];
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_ERR_EMPTY, slist_front(l, &out));
    ASSERT_EQ_INT(SLIST_ERR_EMPTY, slist_back(l, &out));
    ASSERT_EQ_INT(SLIST_ERR_EMPTY, slist_pop_front(l, &out));
    ASSERT_EQ_INT(SLIST_ERR_EMPTY, slist_pop_back(l, &out));
    ASSERT_EQ_PTR(&items[4], out);
    ASSERT_EQ_INT(0, slist_size(l));
    slist_destroy(l);
}

TEST(test_null_list_arguments)
{
    void *out = &items[4];
    size_t index = 99;
    Visited v = {{NULL}, 0};
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_push_front(NULL, &items[0]));
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_push_back(NULL, &items[0]));
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_insert(NULL, 0, &items[0]));
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_pop_front(NULL, &out));
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_pop_back(NULL, &out));
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_remove(NULL, 0, &out));
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_front(NULL, &out));
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_back(NULL, &out));
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_get(NULL, 0, &out));
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_set(NULL, 0, &items[0]));
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_find(NULL, &items[0], NULL, &index));
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_foreach(NULL, record, &v));
    ASSERT_EQ_PTR(&items[4], out);
    ASSERT_EQ_INT(99, index);
    ASSERT_EQ_INT(0, v.count);
    ASSERT_EQ_INT(0, slist_size(NULL));
    ASSERT_TRUE(slist_is_empty(NULL));
}

TEST(test_null_out_and_callback_arguments)
{
    SList *l = slist_create();
    ASSERT_NOT_NULL(l);
    ASSERT_EQ_INT(SLIST_OK, slist_push_back(l, &items[0]));
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_pop_front(l, NULL));
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_pop_back(l, NULL));
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_remove(l, 0, NULL));
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_front(l, NULL));
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_back(l, NULL));
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_get(l, 0, NULL));
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_find(l, &items[0], NULL, NULL));
    ASSERT_EQ_INT(SLIST_ERR_NULL, slist_foreach(l, NULL, NULL));
    ASSERT_EQ_INT(1, slist_size(l));
    slist_destroy(l);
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
    RUN_TEST(test_reverse_reverses_order_and_swaps_ends);
    RUN_TEST(test_reverse_empty_single_and_null);
    RUN_TEST(test_many_items);
    /* error cases */
    RUN_TEST(test_empty_list_read_and_pop_fail_and_leave_out_unchanged);
    RUN_TEST(test_null_list_arguments);
    RUN_TEST(test_null_out_and_callback_arguments);
    return TEST_SUMMARY();
}
