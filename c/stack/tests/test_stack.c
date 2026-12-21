/*
 * test_stack.c - test harness for the Stack ADT.
 *
 * Uses only the public interface in stack.h, so the tests stay valid
 * whatever representation stack.c chooses.
 */
#include "stack.h"
#include "test_harness.h"

#include <stddef.h>

/* Items are pointers; these give the tests distinct addresses to push. */
static int items[] = {10, 20, 30, 40, 50};

/* ---- creation and destruction ------------------------------------------ */

TEST(test_create_returns_empty_stack)
{
    Stack *s = stack_create();
    ASSERT_NOT_NULL(s);
    ASSERT_EQ_INT(0, stack_size(s));
    ASSERT_TRUE(stack_is_empty(s));
    stack_destroy(s);
}

TEST(test_destroy_null_does_nothing)
{
    stack_destroy(NULL);
}

TEST(test_destroy_non_empty_stack)
{
    Stack *s = stack_create();
    ASSERT_NOT_NULL(s);
    ASSERT_EQ_INT(STACK_OK, stack_push(s, &items[0]));
    ASSERT_EQ_INT(STACK_OK, stack_push(s, &items[1]));
    stack_destroy(s); /* must not leak; check with `make test SANITIZE=1` */
}

/* ---- push, peek, pop ---------------------------------------------------- */

TEST(test_push_increases_size)
{
    Stack *s = stack_create();
    ASSERT_NOT_NULL(s);
    ASSERT_EQ_INT(STACK_OK, stack_push(s, &items[0]));
    ASSERT_EQ_INT(1, stack_size(s));
    ASSERT_FALSE(stack_is_empty(s));
    ASSERT_EQ_INT(STACK_OK, stack_push(s, &items[1]));
    ASSERT_EQ_INT(2, stack_size(s));
    stack_destroy(s);
}

TEST(test_peek_returns_top_without_removing_it)
{
    Stack *s = stack_create();
    void *top = NULL;
    ASSERT_NOT_NULL(s);
    ASSERT_EQ_INT(STACK_OK, stack_push(s, &items[0]));
    ASSERT_EQ_INT(STACK_OK, stack_push(s, &items[1]));
    ASSERT_EQ_INT(STACK_OK, stack_peek(s, &top));
    ASSERT_EQ_PTR(&items[1], top);
    ASSERT_EQ_INT(2, stack_size(s));
    ASSERT_EQ_INT(STACK_OK, stack_peek(s, &top));
    ASSERT_EQ_PTR(&items[1], top);
    stack_destroy(s);
}

TEST(test_pop_returns_items_in_lifo_order)
{
    Stack *s = stack_create();
    void *out = NULL;
    size_t i;
    const size_t n = sizeof items / sizeof items[0];
    ASSERT_NOT_NULL(s);
    for (i = 0; i < n; i++) {
        ASSERT_EQ_INT(STACK_OK, stack_push(s, &items[i]));
    }
    for (i = n; i > 0; i--) {
        ASSERT_EQ_INT(STACK_OK, stack_pop(s, &out));
        ASSERT_EQ_PTR(&items[i - 1], out);
        ASSERT_EQ_INT(i - 1, stack_size(s));
    }
    ASSERT_TRUE(stack_is_empty(s));
    stack_destroy(s);
}

TEST(test_push_null_item_is_allowed)
{
    Stack *s = stack_create();
    void *out = &items[0];
    ASSERT_NOT_NULL(s);
    ASSERT_EQ_INT(STACK_OK, stack_push(s, NULL));
    ASSERT_EQ_INT(1, stack_size(s));
    ASSERT_EQ_INT(STACK_OK, stack_pop(s, &out));
    ASSERT_NULL(out);
    stack_destroy(s);
}

TEST(test_interleaved_push_and_pop)
{
    Stack *s = stack_create();
    void *out = NULL;
    ASSERT_NOT_NULL(s);
    ASSERT_EQ_INT(STACK_OK, stack_push(s, &items[0]));
    ASSERT_EQ_INT(STACK_OK, stack_push(s, &items[1]));
    ASSERT_EQ_INT(STACK_OK, stack_pop(s, &out));
    ASSERT_EQ_PTR(&items[1], out);
    ASSERT_EQ_INT(STACK_OK, stack_push(s, &items[2]));
    ASSERT_EQ_INT(STACK_OK, stack_pop(s, &out));
    ASSERT_EQ_PTR(&items[2], out);
    ASSERT_EQ_INT(STACK_OK, stack_pop(s, &out));
    ASSERT_EQ_PTR(&items[0], out);
    ASSERT_TRUE(stack_is_empty(s));
    stack_destroy(s);
}

TEST(test_many_items_grow_the_stack)
{
    enum { N = 10000 };
    static int many[N];
    Stack *s = stack_create();
    void *out = NULL;
    size_t i;
    ASSERT_NOT_NULL(s);
    for (i = 0; i < N; i++) {
        ASSERT_EQ_INT(STACK_OK, stack_push(s, &many[i]));
    }
    ASSERT_EQ_INT(N, stack_size(s));
    for (i = N; i > 0; i--) {
        ASSERT_EQ_INT(STACK_OK, stack_pop(s, &out));
        ASSERT_EQ_PTR(&many[i - 1], out);
    }
    ASSERT_TRUE(stack_is_empty(s));
    stack_destroy(s);
}

/* ---- clear -------------------------------------------------------------- */

TEST(test_clear_empties_stack_and_keeps_it_usable)
{
    Stack *s = stack_create();
    void *out = NULL;
    ASSERT_NOT_NULL(s);
    ASSERT_EQ_INT(STACK_OK, stack_push(s, &items[0]));
    ASSERT_EQ_INT(STACK_OK, stack_push(s, &items[1]));
    stack_clear(s);
    ASSERT_EQ_INT(0, stack_size(s));
    ASSERT_TRUE(stack_is_empty(s));
    ASSERT_EQ_INT(STACK_OK, stack_push(s, &items[2]));
    ASSERT_EQ_INT(STACK_OK, stack_pop(s, &out));
    ASSERT_EQ_PTR(&items[2], out);
    stack_destroy(s);
}

TEST(test_clear_null_does_nothing)
{
    stack_clear(NULL);
}

/* ---- error cases -------------------------------------------------------- */

TEST(test_pop_on_empty_stack_fails_and_leaves_out_unchanged)
{
    Stack *s = stack_create();
    void *out = &items[0];
    ASSERT_NOT_NULL(s);
    ASSERT_EQ_INT(STACK_ERR_EMPTY, stack_pop(s, &out));
    ASSERT_EQ_PTR(&items[0], out);
    ASSERT_EQ_INT(0, stack_size(s));
    stack_destroy(s);
}

TEST(test_peek_on_empty_stack_fails_and_leaves_out_unchanged)
{
    Stack *s = stack_create();
    void *out = &items[0];
    ASSERT_NOT_NULL(s);
    ASSERT_EQ_INT(STACK_ERR_EMPTY, stack_peek(s, &out));
    ASSERT_EQ_PTR(&items[0], out);
    stack_destroy(s);
}

TEST(test_pop_after_emptying_fails)
{
    Stack *s = stack_create();
    void *out = NULL;
    ASSERT_NOT_NULL(s);
    ASSERT_EQ_INT(STACK_OK, stack_push(s, &items[0]));
    ASSERT_EQ_INT(STACK_OK, stack_pop(s, &out));
    ASSERT_EQ_INT(STACK_ERR_EMPTY, stack_pop(s, &out));
    stack_destroy(s);
}

TEST(test_null_stack_arguments)
{
    void *out = &items[0];
    ASSERT_EQ_INT(STACK_ERR_NULL, stack_push(NULL, &items[0]));
    ASSERT_EQ_INT(STACK_ERR_NULL, stack_pop(NULL, &out));
    ASSERT_EQ_INT(STACK_ERR_NULL, stack_peek(NULL, &out));
    ASSERT_EQ_PTR(&items[0], out);
    ASSERT_EQ_INT(0, stack_size(NULL));
    ASSERT_TRUE(stack_is_empty(NULL));
}

TEST(test_null_out_argument)
{
    Stack *s = stack_create();
    ASSERT_NOT_NULL(s);
    ASSERT_EQ_INT(STACK_OK, stack_push(s, &items[0]));
    ASSERT_EQ_INT(STACK_ERR_NULL, stack_pop(s, NULL));
    ASSERT_EQ_INT(STACK_ERR_NULL, stack_peek(s, NULL));
    ASSERT_EQ_INT(1, stack_size(s));
    stack_destroy(s);
}

int main(void)
{
    RUN_TEST(test_create_returns_empty_stack);
    RUN_TEST(test_destroy_null_does_nothing);
    RUN_TEST(test_destroy_non_empty_stack);
    RUN_TEST(test_push_increases_size);
    RUN_TEST(test_peek_returns_top_without_removing_it);
    RUN_TEST(test_pop_returns_items_in_lifo_order);
    RUN_TEST(test_push_null_item_is_allowed);
    RUN_TEST(test_interleaved_push_and_pop);
    RUN_TEST(test_many_items_grow_the_stack);
    RUN_TEST(test_clear_empties_stack_and_keeps_it_usable);
    RUN_TEST(test_clear_null_does_nothing);
    RUN_TEST(test_pop_on_empty_stack_fails_and_leaves_out_unchanged);
    RUN_TEST(test_peek_on_empty_stack_fails_and_leaves_out_unchanged);
    RUN_TEST(test_pop_after_emptying_fails);
    RUN_TEST(test_null_stack_arguments);
    RUN_TEST(test_null_out_argument);
    return TEST_SUMMARY();
}
