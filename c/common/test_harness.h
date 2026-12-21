/*
 * test_harness.h - a minimal, dependency-free unit test harness.
 *
 * Usage:
 *
 *     #include "test_harness.h"
 *
 *     TEST(test_something) {
 *         ASSERT_TRUE(1 + 1 == 2);
 *     }
 *
 *     int main(void) {
 *         RUN_TEST(test_something);
 *         return TEST_SUMMARY();
 *     }
 *
 * A failed assertion prints where it failed and returns from the current
 * test, so the remaining tests still run. TEST_SUMMARY() returns 0 when
 * every test passed and 1 otherwise, so `make test` fails on any failure.
 * If a test crashes (a bad pointer in the implementation, say), the last
 * "[ RUN  ]" line printed names it; `make test SANITIZE=1` explains why.
 *
 * Include this header from exactly one .c file per test executable.
 */
#ifndef TEST_HARNESS_H
#define TEST_HARNESS_H

#include <stdio.h>

static int th_tests_run;
static int th_tests_failed;
static int th_current_failed;

static inline void th_fail(const char *file, int line, const char *message)
{
    printf("    %s:%d: %s\n", file, line, message);
    th_current_failed = 1;
}

/* Defines a test function. */
#define TEST(name) static void name(void)

#define ASSERT_TRUE(cond)                                                     \
    do {                                                                      \
        if (!(cond)) {                                                        \
            th_fail(__FILE__, __LINE__, "expected true: " #cond);             \
            return;                                                           \
        }                                                                     \
    } while (0)

#define ASSERT_FALSE(cond)                                                    \
    do {                                                                      \
        if (cond) {                                                           \
            th_fail(__FILE__, __LINE__, "expected false: " #cond);            \
            return;                                                           \
        }                                                                     \
    } while (0)

/* Compares two integer values (any integer or enum type). */
#define ASSERT_EQ_INT(expected, actual)                                       \
    do {                                                                      \
        long long th_e_ = (long long)(expected);                              \
        long long th_a_ = (long long)(actual);                                \
        if (th_e_ != th_a_) {                                                 \
            printf("    %s:%d: expected %s == %s (%lld), got %lld\n",         \
                   __FILE__, __LINE__, #actual, #expected, th_e_, th_a_);     \
            th_current_failed = 1;                                            \
            return;                                                           \
        }                                                                     \
    } while (0)

/* Compares two pointers for identity. */
#define ASSERT_EQ_PTR(expected, actual)                                       \
    do {                                                                      \
        const void *th_e_ = (const void *)(expected);                         \
        const void *th_a_ = (const void *)(actual);                           \
        if (th_e_ != th_a_) {                                                 \
            printf("    %s:%d: expected %s == %s (%p), got %p\n",             \
                   __FILE__, __LINE__, #actual, #expected, th_e_, th_a_);     \
            th_current_failed = 1;                                            \
            return;                                                           \
        }                                                                     \
    } while (0)

#define ASSERT_NULL(ptr)     ASSERT_EQ_PTR(NULL, ptr)

#define ASSERT_NOT_NULL(ptr)                                                  \
    do {                                                                      \
        if ((ptr) == NULL) {                                                  \
            th_fail(__FILE__, __LINE__, "expected non-NULL: " #ptr);          \
            return;                                                           \
        }                                                                     \
    } while (0)

/* Runs one test and records whether it passed. */
#define RUN_TEST(fn)                                                          \
    do {                                                                      \
        printf("[ RUN  ] %s\n", #fn);                                         \
        fflush(stdout); /* if fn crashes, this line still shows which test */ \
        th_current_failed = 0;                                                \
        fn();                                                                 \
        th_tests_run++;                                                       \
        if (th_current_failed) {                                              \
            th_tests_failed++;                                                \
            printf("[ FAIL ] %s\n", #fn);                                     \
        } else {                                                              \
            printf("[  OK  ] %s\n", #fn);                                     \
        }                                                                     \
    } while (0)

/* Prints the totals; evaluates to the process exit status. */
#define TEST_SUMMARY()                                                        \
    (printf("\n%d test(s), %d passed, %d failed\n", th_tests_run,             \
            th_tests_run - th_tests_failed, th_tests_failed),                 \
     th_tests_failed == 0 ? 0 : 1)

#endif /* TEST_HARNESS_H */
