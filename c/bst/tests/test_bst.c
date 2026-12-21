/*
 * test_bst.c - test harness for the Bst ADT.
 *
 * Uses only the public interface in bst.h. The traversals make the tree's
 * shape visible from outside, so the tests check the shape as well as the
 * contents: preorder (root first) and level order differ for two trees that
 * hold the same items in different shapes.
 *
 * Items are int *, ordered by value with cmp_int.
 */
#include "bst.h"
#include "test_harness.h"

#include <stddef.h>

/* ---- helpers ------------------------------------------------------------ */

static int cmp_int(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

#define ARRAY_LEN(a) (sizeof (a) / sizeof (a)[0])

/* Records what a traversal visits: each item's value and its address. */
#define MAX_SEEN 32
typedef struct {
    int    values[MAX_SEEN];
    void  *ptrs[MAX_SEEN];
    size_t count;
} Visited;

static void record(void *item, void *ctx)
{
    Visited *v = ctx;
    if (v->count < MAX_SEEN) {
        v->values[v->count] = *(int *)item;
        v->ptrs[v->count] = item;
    }
    v->count++;
}

typedef BstStatus (*Traversal)(const Bst *t, BstVisit visit, void *ctx);

/*
 * Returns 1 if walking t with `walk` visits exactly the values
 * expected[0..n-1], in that order; 0 otherwise.
 */
static int order_is(const Bst *t, Traversal walk, const int expected[],
                    size_t n)
{
    Visited v = {{0}, {NULL}, 0};
    size_t i;
    if (n > MAX_SEEN || walk(t, record, &v) != BST_OK || v.count != n) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (v.values[i] != expected[i]) {
            return 0;
        }
    }
    return 1;
}

/* Checks, through a traversal, that items arrive in strictly rising order. */
typedef struct {
    int    prev;
    size_t count;
    int    ok;
} Ascending;

static void check_ascending(void *item, void *ctx)
{
    Ascending *a = ctx;
    int value = *(int *)item;
    if (a->count > 0 && value <= a->prev) {
        a->ok = 0;
    }
    a->prev = value;
    a->count++;
}

/*
 * The sample tree, built by inserting keys[] in order:
 *
 *              50
 *           /      \
 *         30        70
 *        /  \      /  \
 *      20    40  60    80
 */
static int keys[] = {50, 30, 70, 20, 40, 60, 80};

static Bst *make_sample(void)
{
    Bst *t = bst_create(cmp_int);
    size_t i;
    if (t == NULL) {
        return NULL;
    }
    for (i = 0; i < ARRAY_LEN(keys); i++) {
        if (bst_insert(t, &keys[i]) != BST_OK) {
            bst_destroy(t);
            return NULL;
        }
    }
    return t;
}

/* Inserts values[0..n-1] (which must outlive the tree) in order. */
static int insert_all(Bst *t, int values[], size_t n)
{
    size_t i;
    for (i = 0; i < n; i++) {
        if (bst_insert(t, &values[i]) != BST_OK) {
            return 0;
        }
    }
    return 1;
}

/* ---- lifecycle ---------------------------------------------------------- */

TEST(test_create_returns_empty_tree)
{
    Bst *t = bst_create(cmp_int);
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(0, bst_size(t));
    ASSERT_TRUE(bst_is_empty(t));
    ASSERT_EQ_INT(0, bst_height(t));
    bst_destroy(t);
}

TEST(test_create_without_compare_fails)
{
    ASSERT_NULL(bst_create(NULL));
}

TEST(test_destroy_null_does_nothing)
{
    bst_destroy(NULL);
}

TEST(test_destroy_non_empty_tree)
{
    Bst *t = make_sample();
    ASSERT_NOT_NULL(t);
    bst_destroy(t); /* must not leak; check with `make test SANITIZE=1` */
}

/* ---- insert and shape --------------------------------------------------- */

TEST(test_insert_increases_size)
{
    Bst *t = bst_create(cmp_int);
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(BST_OK, bst_insert(t, &keys[0]));
    ASSERT_EQ_INT(1, bst_size(t));
    ASSERT_FALSE(bst_is_empty(t));
    ASSERT_EQ_INT(BST_OK, bst_insert(t, &keys[1]));
    ASSERT_EQ_INT(2, bst_size(t));
    bst_destroy(t);
}

TEST(test_traversal_orders_of_sample_tree)
{
    const int in[]    = {20, 30, 40, 50, 60, 70, 80};
    const int pre[]   = {50, 30, 20, 40, 70, 60, 80};
    const int post[]  = {20, 40, 30, 60, 80, 70, 50};
    const int level[] = {50, 30, 70, 20, 40, 60, 80};
    Bst *t = make_sample();
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(7, bst_size(t));
    ASSERT_TRUE(order_is(t, bst_inorder, in, 7));
    ASSERT_TRUE(order_is(t, bst_preorder, pre, 7));
    ASSERT_TRUE(order_is(t, bst_postorder, post, 7));
    ASSERT_TRUE(order_is(t, bst_levelorder, level, 7));
    bst_destroy(t);
}

TEST(test_shape_depends_on_insertion_order)
{
    /*
     *   40               20
     *  /  \     vs         \
     * 20   60               40
     *                         \
     *                          60
     */
    int balanced[] = {40, 20, 60};
    int sorted[]   = {20, 40, 60};
    const int in[]          = {20, 40, 60};
    const int pre_balanced[] = {40, 20, 60};
    const int pre_sorted[]   = {20, 40, 60};
    Bst *a = bst_create(cmp_int);
    Bst *b = bst_create(cmp_int);
    ASSERT_NOT_NULL(a);
    ASSERT_NOT_NULL(b);
    ASSERT_TRUE(insert_all(a, balanced, 3));
    ASSERT_TRUE(insert_all(b, sorted, 3));
    ASSERT_TRUE(order_is(a, bst_inorder, in, 3)); /* same items ...   */
    ASSERT_TRUE(order_is(b, bst_inorder, in, 3));
    ASSERT_TRUE(order_is(a, bst_preorder, pre_balanced, 3)); /* ... */
    ASSERT_TRUE(order_is(b, bst_preorder, pre_sorted, 3)); /* other shape */
    ASSERT_EQ_INT(2, bst_height(a));
    ASSERT_EQ_INT(3, bst_height(b));
    bst_destroy(a);
    bst_destroy(b);
}

TEST(test_new_items_become_leaves)
{
    /*
     * Inserting 35 then 45 into the sample tree:
     *
     *              50
     *           /      \
     *         30        70
     *        /  \      /  \
     *      20    40  60    80
     *           /  \
     *         35    45
     */
    int more[] = {35, 45};
    const int pre[]   = {50, 30, 20, 40, 35, 45, 70, 60, 80};
    const int level[] = {50, 30, 70, 20, 40, 60, 80, 35, 45};
    Bst *t = make_sample();
    ASSERT_NOT_NULL(t);
    ASSERT_TRUE(insert_all(t, more, 2));
    ASSERT_TRUE(order_is(t, bst_preorder, pre, 9));
    ASSERT_TRUE(order_is(t, bst_levelorder, level, 9));
    ASSERT_EQ_INT(4, bst_height(t));
    bst_destroy(t);
}

TEST(test_insert_duplicate_fails_and_keeps_original)
{
    int copy = 40; /* equal to keys[4], at a different address */
    void *out = NULL;
    const int in[] = {20, 30, 40, 50, 60, 70, 80};
    Bst *t = make_sample();
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(BST_ERR_DUPLICATE, bst_insert(t, &copy));
    ASSERT_EQ_INT(BST_ERR_DUPLICATE, bst_insert(t, &keys[4]));
    ASSERT_EQ_INT(7, bst_size(t));
    ASSERT_TRUE(order_is(t, bst_inorder, in, 7));
    ASSERT_EQ_INT(BST_OK, bst_find(t, &copy, &out));
    ASSERT_EQ_PTR(&keys[4], out);
    bst_destroy(t);
}

/* ---- searching ---------------------------------------------------------- */

TEST(test_find_returns_the_stored_item)
{
    int key = 60; /* a probe: equal in value to keys[5] */
    void *out = NULL;
    Bst *t = make_sample();
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(BST_OK, bst_find(t, &key, &out));
    ASSERT_EQ_PTR(&keys[5], out); /* the inserted pointer, not the probe */
    key = 50;
    ASSERT_EQ_INT(BST_OK, bst_find(t, &key, &out));
    ASSERT_EQ_PTR(&keys[0], out); /* the root */
    key = 20;
    ASSERT_EQ_INT(BST_OK, bst_find(t, &key, &out));
    ASSERT_EQ_PTR(&keys[3], out); /* a leaf */
    bst_destroy(t);
}

TEST(test_find_missing_fails_and_leaves_out_unchanged)
{
    int probes[] = {10, 25, 45, 55, 75, 90};
    void *out = &keys[0];
    size_t i;
    Bst *t = make_sample();
    ASSERT_NOT_NULL(t);
    for (i = 0; i < ARRAY_LEN(probes); i++) {
        ASSERT_EQ_INT(BST_ERR_NOT_FOUND, bst_find(t, &probes[i], &out));
    }
    ASSERT_EQ_PTR(&keys[0], out);
    bst_destroy(t);
}

TEST(test_contains)
{
    int present = 70, absent = 65;
    Bst *t = make_sample();
    ASSERT_NOT_NULL(t);
    ASSERT_TRUE(bst_contains(t, &present));
    ASSERT_FALSE(bst_contains(t, &absent));
    bst_destroy(t);
}

TEST(test_min_and_max)
{
    int lower = 5, higher = 95;
    void *out = NULL;
    Bst *t = make_sample();
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(BST_OK, bst_min(t, &out));
    ASSERT_EQ_PTR(&keys[3], out); /* 20 */
    ASSERT_EQ_INT(BST_OK, bst_max(t, &out));
    ASSERT_EQ_PTR(&keys[6], out); /* 80 */
    ASSERT_EQ_INT(BST_OK, bst_insert(t, &lower));
    ASSERT_EQ_INT(BST_OK, bst_insert(t, &higher));
    ASSERT_EQ_INT(BST_OK, bst_min(t, &out));
    ASSERT_EQ_PTR(&lower, out);
    ASSERT_EQ_INT(BST_OK, bst_max(t, &out));
    ASSERT_EQ_PTR(&higher, out);
    bst_destroy(t);
}

TEST(test_min_and_max_when_root_is_the_extreme)
{
    int values[] = {50, 60, 70}; /* no left subtree: the root is the min */
    void *out = NULL;
    Bst *t = bst_create(cmp_int);
    ASSERT_NOT_NULL(t);
    ASSERT_TRUE(insert_all(t, values, 3));
    ASSERT_EQ_INT(BST_OK, bst_min(t, &out));
    ASSERT_EQ_PTR(&values[0], out);
    ASSERT_EQ_INT(BST_OK, bst_max(t, &out));
    ASSERT_EQ_PTR(&values[2], out);
    bst_destroy(t);
}

/* ---- height ------------------------------------------------------------- */

TEST(test_height)
{
    int one = 1;
    Bst *t = bst_create(cmp_int);
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(0, bst_height(t));
    ASSERT_EQ_INT(BST_OK, bst_insert(t, &one));
    ASSERT_EQ_INT(1, bst_height(t));
    bst_destroy(t);
    t = make_sample();
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(3, bst_height(t));
    bst_destroy(t);
}

/* ---- remove ------------------------------------------------------------- */

TEST(test_remove_leaf)
{
    int key = 20;
    void *out = NULL;
    const int pre[] = {50, 30, 40, 70, 60, 80};
    Bst *t = make_sample();
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(BST_OK, bst_remove(t, &key, &out));
    ASSERT_EQ_PTR(&keys[3], out); /* the stored item, not the probe */
    ASSERT_EQ_INT(6, bst_size(t));
    ASSERT_FALSE(bst_contains(t, &key));
    ASSERT_TRUE(order_is(t, bst_preorder, pre, 6));
    bst_destroy(t);
}

TEST(test_remove_node_with_only_a_right_child)
{
    /* After removing 20, node 30 has only its right child 40. */
    int k20 = 20, k30 = 30;
    void *out = NULL;
    const int pre[] = {50, 40, 70, 60, 80};
    Bst *t = make_sample();
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(BST_OK, bst_remove(t, &k20, &out));
    ASSERT_EQ_INT(BST_OK, bst_remove(t, &k30, &out));
    ASSERT_EQ_PTR(&keys[1], out);
    ASSERT_TRUE(order_is(t, bst_preorder, pre, 5));
    bst_destroy(t);
}

TEST(test_remove_node_with_only_a_left_child)
{
    /* After removing 40, node 30 has only its left child 20. */
    int k40 = 40, k30 = 30;
    void *out = NULL;
    const int pre[] = {50, 20, 70, 60, 80};
    Bst *t = make_sample();
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(BST_OK, bst_remove(t, &k40, &out));
    ASSERT_EQ_INT(BST_OK, bst_remove(t, &k30, &out));
    ASSERT_EQ_PTR(&keys[1], out);
    ASSERT_TRUE(order_is(t, bst_preorder, pre, 5));
    bst_destroy(t);
}

TEST(test_remove_node_with_two_children_uses_successor)
{
    /* 30's successor is 40, the smallest item in its right subtree. */
    int key = 30;
    void *out = NULL;
    const int pre[] = {50, 40, 20, 70, 60, 80};
    const int in[]  = {20, 40, 50, 60, 70, 80};
    Bst *t = make_sample();
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(BST_OK, bst_remove(t, &key, &out));
    ASSERT_EQ_PTR(&keys[1], out);
    ASSERT_TRUE(order_is(t, bst_preorder, pre, 6));
    ASSERT_TRUE(order_is(t, bst_inorder, in, 6));
    bst_destroy(t);
}

TEST(test_remove_root_with_two_children)
{
    /* The root 50 takes 60, its successor; 60's old node goes. */
    int key = 50;
    void *out = NULL;
    const int pre[] = {60, 30, 20, 40, 70, 80};
    Bst *t = make_sample();
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(BST_OK, bst_remove(t, &key, &out));
    ASSERT_EQ_PTR(&keys[0], out);
    ASSERT_TRUE(order_is(t, bst_preorder, pre, 6));
    ASSERT_EQ_INT(BST_OK, bst_find(t, &keys[5], &out)); /* 60 moved */
    ASSERT_EQ_PTR(&keys[5], out); /* ... with its item pointer intact */
    bst_destroy(t);
}

TEST(test_remove_when_successor_has_a_right_child)
{
    /*
     *      50                 60
     *     /  \               /  \
     *   30    70     =>    30    70
     *        /  \               /  \
     *      60    80           65    80
     *        \
     *         65
     *
     * The successor 60 has a right child (65), which takes its place.
     */
    int values[] = {50, 30, 70, 60, 80, 65};
    int key = 50;
    void *out = NULL;
    const int pre[] = {60, 30, 70, 65, 80};
    Bst *t = bst_create(cmp_int);
    ASSERT_NOT_NULL(t);
    ASSERT_TRUE(insert_all(t, values, ARRAY_LEN(values)));
    ASSERT_EQ_INT(BST_OK, bst_remove(t, &key, &out));
    ASSERT_EQ_PTR(&values[0], out);
    ASSERT_TRUE(order_is(t, bst_preorder, pre, 5));
    bst_destroy(t);
}

TEST(test_remove_root_with_one_child)
{
    int values[] = {50, 30, 20};
    int key = 50;
    void *out = NULL;
    const int pre[] = {30, 20};
    Bst *t = bst_create(cmp_int);
    ASSERT_NOT_NULL(t);
    ASSERT_TRUE(insert_all(t, values, 3));
    ASSERT_EQ_INT(BST_OK, bst_remove(t, &key, &out));
    ASSERT_TRUE(order_is(t, bst_preorder, pre, 2));
    bst_destroy(t);
}

TEST(test_remove_every_item_then_reuse)
{
    int order[] = {50, 20, 80, 30, 70, 40, 60};
    int fresh = 10;
    void *out = NULL;
    size_t i;
    Bst *t = make_sample();
    ASSERT_NOT_NULL(t);
    for (i = 0; i < ARRAY_LEN(order); i++) {
        ASSERT_EQ_INT(BST_OK, bst_remove(t, &order[i], &out));
        ASSERT_EQ_INT(*(int *)out, order[i]);
        ASSERT_EQ_INT(ARRAY_LEN(order) - i - 1, bst_size(t));
    }
    ASSERT_TRUE(bst_is_empty(t));
    ASSERT_EQ_INT(0, bst_height(t));
    ASSERT_EQ_INT(BST_ERR_EMPTY, bst_min(t, &out));
    ASSERT_EQ_INT(BST_OK, bst_insert(t, &fresh));
    ASSERT_EQ_INT(BST_OK, bst_min(t, &out));
    ASSERT_EQ_PTR(&fresh, out);
    bst_destroy(t);
}

TEST(test_remove_missing_fails_and_leaves_tree_unchanged)
{
    int key = 45;
    void *out = &keys[0];
    const int pre[] = {50, 30, 20, 40, 70, 60, 80};
    Bst *t = make_sample();
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(BST_ERR_NOT_FOUND, bst_remove(t, &key, &out));
    ASSERT_EQ_PTR(&keys[0], out);
    ASSERT_EQ_INT(7, bst_size(t));
    ASSERT_TRUE(order_is(t, bst_preorder, pre, 7));
    bst_destroy(t);
}

TEST(test_remove_from_empty_tree_fails)
{
    int key = 1;
    void *out = &keys[0];
    Bst *t = bst_create(cmp_int);
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(BST_ERR_NOT_FOUND, bst_remove(t, &key, &out));
    ASSERT_EQ_PTR(&keys[0], out);
    bst_destroy(t);
}

/* ---- clear -------------------------------------------------------------- */

TEST(test_clear_empties_tree_and_keeps_it_usable)
{
    int fresh = 15;
    const int pre[] = {15};
    Bst *t = make_sample();
    ASSERT_NOT_NULL(t);
    bst_clear(t);
    ASSERT_EQ_INT(0, bst_size(t));
    ASSERT_TRUE(bst_is_empty(t));
    ASSERT_EQ_INT(0, bst_height(t));
    ASSERT_FALSE(bst_contains(t, &keys[0]));
    ASSERT_EQ_INT(BST_OK, bst_insert(t, &fresh));
    ASSERT_TRUE(order_is(t, bst_preorder, pre, 1));
    bst_destroy(t);
}

TEST(test_clear_null_does_nothing)
{
    bst_clear(NULL);
}

/* ---- traversal ---------------------------------------------------------- */

TEST(test_traversals_of_empty_tree_visit_nothing)
{
    Visited v = {{0}, {NULL}, 0};
    Bst *t = bst_create(cmp_int);
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(BST_OK, bst_inorder(t, record, &v));
    ASSERT_EQ_INT(BST_OK, bst_preorder(t, record, &v));
    ASSERT_EQ_INT(BST_OK, bst_postorder(t, record, &v));
    ASSERT_EQ_INT(BST_OK, bst_levelorder(t, record, &v));
    ASSERT_EQ_INT(0, v.count);
    bst_destroy(t);
}

TEST(test_traversals_pass_the_stored_pointers)
{
    Visited v = {{0}, {NULL}, 0};
    Bst *t = make_sample();
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(BST_OK, bst_levelorder(t, record, &v));
    ASSERT_EQ_INT(7, v.count);
    ASSERT_EQ_PTR(&keys[0], v.ptrs[0]);
    ASSERT_EQ_PTR(&keys[6], v.ptrs[6]);
    bst_destroy(t);
}

/* ---- many items --------------------------------------------------------- */

TEST(test_many_items_in_random_order)
{
    /*
     * Inserts 0..N-1 in a fixed pseudo-random order, so the tree is
     * reasonably balanced, then removes them in a different order.
     */
    enum { N = 10000 };
    static int values[N];
    static size_t order[N];
    unsigned long seed = 12345;
    Ascending asc = {0, 0, 1};
    size_t i, h;
    void *out = NULL;
    Bst *t = bst_create(cmp_int);
    ASSERT_NOT_NULL(t);
    for (i = 0; i < N; i++) {
        values[i] = (int)i;
        order[i] = i;
    }
    for (i = N - 1; i > 0; i--) { /* Fisher-Yates shuffle, fixed seed */
        size_t j, tmp;
        seed = seed * 1103515245UL + 12345UL;
        j = (size_t)((seed >> 16) % (i + 1));
        tmp = order[i];
        order[i] = order[j];
        order[j] = tmp;
    }
    for (i = 0; i < N; i++) {
        ASSERT_EQ_INT(BST_OK, bst_insert(t, &values[order[i]]));
    }
    ASSERT_EQ_INT(N, bst_size(t));
    ASSERT_EQ_INT(BST_OK, bst_inorder(t, check_ascending, &asc));
    ASSERT_EQ_INT(N, asc.count);
    ASSERT_TRUE(asc.ok);
    h = bst_height(t);
    ASSERT_TRUE(h >= 14);  /* no binary tree of 10000 nodes is lower */
    ASSERT_TRUE(h < 100);  /* random order keeps it far from 10000 */
    ASSERT_EQ_INT(BST_OK, bst_min(t, &out));
    ASSERT_EQ_PTR(&values[0], out);
    ASSERT_EQ_INT(BST_OK, bst_max(t, &out));
    ASSERT_EQ_PTR(&values[N - 1], out);
    for (i = 0; i < N; i += 2) { /* remove the even values */
        ASSERT_EQ_INT(BST_OK, bst_remove(t, &values[i], &out));
        ASSERT_EQ_PTR(&values[i], out);
    }
    ASSERT_EQ_INT(N / 2, bst_size(t));
    for (i = 0; i < N; i++) {
        ASSERT_EQ_INT(i % 2 == 1, bst_contains(t, &values[i]));
    }
    asc.count = 0;
    ASSERT_EQ_INT(BST_OK, bst_inorder(t, check_ascending, &asc));
    ASSERT_EQ_INT(N / 2, asc.count);
    ASSERT_TRUE(asc.ok);
    for (i = 1; i < N; i += 2) { /* and the odd ones */
        ASSERT_EQ_INT(BST_OK, bst_remove(t, &values[i], &out));
    }
    ASSERT_TRUE(bst_is_empty(t));
    bst_destroy(t);
}

TEST(test_sorted_insertion_degenerates_into_a_list)
{
    enum { N = 1000 };
    static int values[N];
    Ascending asc = {0, 0, 1};
    size_t i;
    Bst *t = bst_create(cmp_int);
    ASSERT_NOT_NULL(t);
    for (i = 0; i < N; i++) {
        values[i] = (int)i;
        ASSERT_EQ_INT(BST_OK, bst_insert(t, &values[i]));
    }
    ASSERT_EQ_INT(N, bst_height(t)); /* every node has only a right child */
    ASSERT_EQ_INT(BST_OK, bst_inorder(t, check_ascending, &asc));
    ASSERT_EQ_INT(N, asc.count);
    ASSERT_TRUE(asc.ok);
    bst_destroy(t);
}

/* ---- error cases -------------------------------------------------------- */

TEST(test_min_and_max_on_empty_tree_fail_and_leave_out_unchanged)
{
    void *out = &keys[0];
    Bst *t = bst_create(cmp_int);
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(BST_ERR_EMPTY, bst_min(t, &out));
    ASSERT_EQ_INT(BST_ERR_EMPTY, bst_max(t, &out));
    ASSERT_EQ_PTR(&keys[0], out);
    bst_destroy(t);
}

TEST(test_null_tree_arguments)
{
    void *out = &keys[0];
    Visited v = {{0}, {NULL}, 0};
    ASSERT_EQ_INT(BST_ERR_NULL, bst_insert(NULL, &keys[0]));
    ASSERT_EQ_INT(BST_ERR_NULL, bst_remove(NULL, &keys[0], &out));
    ASSERT_EQ_INT(BST_ERR_NULL, bst_find(NULL, &keys[0], &out));
    ASSERT_EQ_INT(BST_ERR_NULL, bst_min(NULL, &out));
    ASSERT_EQ_INT(BST_ERR_NULL, bst_max(NULL, &out));
    ASSERT_EQ_INT(BST_ERR_NULL, bst_inorder(NULL, record, &v));
    ASSERT_EQ_INT(BST_ERR_NULL, bst_preorder(NULL, record, &v));
    ASSERT_EQ_INT(BST_ERR_NULL, bst_postorder(NULL, record, &v));
    ASSERT_EQ_INT(BST_ERR_NULL, bst_levelorder(NULL, record, &v));
    ASSERT_EQ_PTR(&keys[0], out);
    ASSERT_EQ_INT(0, v.count);
    ASSERT_FALSE(bst_contains(NULL, &keys[0]));
    ASSERT_EQ_INT(0, bst_size(NULL));
    ASSERT_TRUE(bst_is_empty(NULL));
    ASSERT_EQ_INT(0, bst_height(NULL));
}

TEST(test_null_out_and_callback_arguments)
{
    Bst *t = make_sample();
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(BST_ERR_NULL, bst_remove(t, &keys[0], NULL));
    ASSERT_EQ_INT(BST_ERR_NULL, bst_find(t, &keys[0], NULL));
    ASSERT_EQ_INT(BST_ERR_NULL, bst_min(t, NULL));
    ASSERT_EQ_INT(BST_ERR_NULL, bst_max(t, NULL));
    ASSERT_EQ_INT(BST_ERR_NULL, bst_inorder(t, NULL, NULL));
    ASSERT_EQ_INT(BST_ERR_NULL, bst_preorder(t, NULL, NULL));
    ASSERT_EQ_INT(BST_ERR_NULL, bst_postorder(t, NULL, NULL));
    ASSERT_EQ_INT(BST_ERR_NULL, bst_levelorder(t, NULL, NULL));
    ASSERT_EQ_INT(7, bst_size(t));
    bst_destroy(t);
}

int main(void)
{
    /* lifecycle */
    RUN_TEST(test_create_returns_empty_tree);
    RUN_TEST(test_create_without_compare_fails);
    RUN_TEST(test_destroy_null_does_nothing);
    RUN_TEST(test_destroy_non_empty_tree);
    /* insert and shape */
    RUN_TEST(test_insert_increases_size);
    RUN_TEST(test_traversal_orders_of_sample_tree);
    RUN_TEST(test_shape_depends_on_insertion_order);
    RUN_TEST(test_new_items_become_leaves);
    RUN_TEST(test_insert_duplicate_fails_and_keeps_original);
    /* searching */
    RUN_TEST(test_find_returns_the_stored_item);
    RUN_TEST(test_find_missing_fails_and_leaves_out_unchanged);
    RUN_TEST(test_contains);
    RUN_TEST(test_min_and_max);
    RUN_TEST(test_min_and_max_when_root_is_the_extreme);
    /* height */
    RUN_TEST(test_height);
    /* remove */
    RUN_TEST(test_remove_leaf);
    RUN_TEST(test_remove_node_with_only_a_right_child);
    RUN_TEST(test_remove_node_with_only_a_left_child);
    RUN_TEST(test_remove_node_with_two_children_uses_successor);
    RUN_TEST(test_remove_root_with_two_children);
    RUN_TEST(test_remove_when_successor_has_a_right_child);
    RUN_TEST(test_remove_root_with_one_child);
    RUN_TEST(test_remove_every_item_then_reuse);
    RUN_TEST(test_remove_missing_fails_and_leaves_tree_unchanged);
    RUN_TEST(test_remove_from_empty_tree_fails);
    /* clear */
    RUN_TEST(test_clear_empties_tree_and_keeps_it_usable);
    RUN_TEST(test_clear_null_does_nothing);
    /* traversal */
    RUN_TEST(test_traversals_of_empty_tree_visit_nothing);
    RUN_TEST(test_traversals_pass_the_stored_pointers);
    /* many items */
    RUN_TEST(test_many_items_in_random_order);
    RUN_TEST(test_sorted_insertion_degenerates_into_a_list);
    /* error cases */
    RUN_TEST(test_min_and_max_on_empty_tree_fail_and_leave_out_unchanged);
    RUN_TEST(test_null_tree_arguments);
    RUN_TEST(test_null_out_and_callback_arguments);
    return TEST_SUMMARY();
}
