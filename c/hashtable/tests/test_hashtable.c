/*
 * test_hashtable.c - test harness for the HashTable ADT.
 *
 * Uses only the public interface in hashtable.h, so the tests stay valid
 * for separate chaining and open addressing alike.
 *
 * Most tests use int keys with the hash functions below; one group uses
 * string keys with the library's own string helpers. Some tests pass a
 * deliberately bad hash, so that every key collides, to check that the
 * table stays correct (only slower) when hashes clash.
 */
#include "hashtable.h"
#include "test_harness.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- key helpers -------------------------------------------------------- */

#define ARRAY_LEN(a) (sizeof (a) / sizeof (a)[0])

/* A reasonable hash for int keys: mixes the bits of the value. */
static size_t hash_int(const void *key)
{
    unsigned long x = (unsigned long)(unsigned int)*(const int *)key;
    x ^= x >> 16;
    x *= 0x45d9f3bUL;
    x ^= x >> 16;
    return (size_t)x;
}

/* The worst hash: every key collides. */
static size_t hash_zero(const void *key)
{
    (void)key;
    return 0;
}

/* Hashes near SIZE_MAX, to catch arithmetic that overflows. */
static size_t hash_huge(const void *key)
{
    return (size_t)-1 - (size_t)(unsigned int)*(const int *)key;
}

static bool equal_int(const void *a, const void *b)
{
    return *(const int *)a == *(const int *)b;
}

/* Keys and values for the small tests. */
static int keys[]   = {1, 2, 3, 4, 5, 6, 7, 8};
static int values[] = {10, 20, 30, 40, 50, 60, 70, 80};

/* Puts keys[i] -> values[i] for i < n. Returns 1 if every put succeeded. */
static int put_first(HashTable *t, size_t n)
{
    size_t i;
    for (i = 0; i < n; i++) {
        if (hashtable_put(t, &keys[i], &values[i], NULL) != HASHTABLE_OK) {
            return 0;
        }
    }
    return 1;
}

/* foreach callback: counts visits per key (keys 0..MAX_KEY-1). */
#define MAX_KEY 512
typedef struct {
    unsigned visits[MAX_KEY];
    size_t   total;
    int      values_match; /* each value is 10 * its key */
    int      keys_in_range;
} Census;

static void count_entry(void *key, void *value, void *ctx)
{
    Census *c = ctx;
    int k = *(int *)key;
    c->total++;
    if (k < 0 || k >= MAX_KEY) {
        c->keys_in_range = 0;
        return;
    }
    c->visits[k]++;
    if (value == NULL || *(int *)value != 10 * k) {
        c->values_match = 0;
    }
}

/* ---- lifecycle ---------------------------------------------------------- */

TEST(test_create_returns_empty_table)
{
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(0, hashtable_size(t));
    ASSERT_TRUE(hashtable_is_empty(t));
    ASSERT_TRUE(hashtable_bucket_count(t) >= 1);
    hashtable_destroy(t);
}

TEST(test_create_without_functions_fails)
{
    ASSERT_NULL(hashtable_create(NULL, equal_int));
    ASSERT_NULL(hashtable_create(hash_int, NULL));
    ASSERT_NULL(hashtable_create(NULL, NULL));
}

TEST(test_destroy_null_does_nothing)
{
    hashtable_destroy(NULL);
}

TEST(test_destroy_non_empty_table)
{
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    ASSERT_TRUE(put_first(t, ARRAY_LEN(keys)));
    hashtable_destroy(t); /* must not leak; check with `make test SANITIZE=1` */
}

/* ---- put and get -------------------------------------------------------- */

TEST(test_put_then_get)
{
    HashTable *t = hashtable_create(hash_int, equal_int);
    void *out = NULL;
    size_t i;
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_put(t, &keys[0], &values[0], NULL));
    ASSERT_EQ_INT(1, hashtable_size(t));
    ASSERT_FALSE(hashtable_is_empty(t));
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_get(t, &keys[0], &out));
    ASSERT_EQ_PTR(&values[0], out);
    for (i = 1; i < ARRAY_LEN(keys); i++) {
        ASSERT_EQ_INT(HASHTABLE_OK,
                      hashtable_put(t, &keys[i], &values[i], NULL));
    }
    ASSERT_EQ_INT(ARRAY_LEN(keys), hashtable_size(t));
    for (i = 0; i < ARRAY_LEN(keys); i++) {
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_get(t, &keys[i], &out));
        ASSERT_EQ_PTR(&values[i], out);
    }
    hashtable_destroy(t);
}

TEST(test_get_with_an_equal_key_at_another_address)
{
    int probe = 3; /* equal to keys[2], a different object */
    void *out = NULL;
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    ASSERT_TRUE(put_first(t, 4));
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_get(t, &probe, &out));
    ASSERT_EQ_PTR(&values[2], out);
    ASSERT_TRUE(hashtable_contains(t, &probe));
    hashtable_destroy(t);
}

TEST(test_get_missing_fails_and_leaves_value_unchanged)
{
    int missing = 99;
    void *out = &values[7];
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(HASHTABLE_ERR_NOT_FOUND, hashtable_get(t, &missing, &out));
    ASSERT_TRUE(put_first(t, 4));
    ASSERT_EQ_INT(HASHTABLE_ERR_NOT_FOUND, hashtable_get(t, &missing, &out));
    ASSERT_EQ_PTR(&values[7], out);
    ASSERT_FALSE(hashtable_contains(t, &missing));
    hashtable_destroy(t);
}

TEST(test_put_existing_key_replaces_value)
{
    int probe = 2;            /* equal to keys[1] */
    int new_value = 200;
    void *old = NULL;
    void *out = NULL;
    void *stored_key = NULL;
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    ASSERT_TRUE(put_first(t, 3));
    ASSERT_EQ_INT(HASHTABLE_REPLACED,
                  hashtable_put(t, &probe, &new_value, &old));
    ASSERT_EQ_PTR(&values[1], old);
    ASSERT_EQ_INT(3, hashtable_size(t));
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_get(t, &keys[1], &out));
    ASSERT_EQ_PTR(&new_value, out);
    /* The stored key is still the one first put, not the probe. */
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_remove(t, &probe, &stored_key, NULL));
    ASSERT_EQ_PTR(&keys[1], stored_key);
    hashtable_destroy(t);
}

TEST(test_replace_without_asking_for_old_value)
{
    int new_value = 100;
    void *out = NULL;
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    ASSERT_TRUE(put_first(t, 1));
    ASSERT_EQ_INT(HASHTABLE_REPLACED,
                  hashtable_put(t, &keys[0], &new_value, NULL));
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_get(t, &keys[0], &out));
    ASSERT_EQ_PTR(&new_value, out);
    hashtable_destroy(t);
}

TEST(test_put_new_key_leaves_old_value_unchanged)
{
    void *old = &values[7];
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_put(t, &keys[0], &values[0], &old));
    ASSERT_EQ_PTR(&values[7], old);
    hashtable_destroy(t);
}

TEST(test_null_value_is_allowed)
{
    void *out = &values[0];
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_put(t, &keys[0], NULL, NULL));
    ASSERT_TRUE(hashtable_contains(t, &keys[0]));
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_get(t, &keys[0], &out));
    ASSERT_NULL(out);
    hashtable_destroy(t);
}

/* ---- remove ------------------------------------------------------------- */

TEST(test_remove_returns_stored_key_and_value)
{
    int probe = 3;
    void *key_out = NULL;
    void *value_out = NULL;
    void *out = NULL;
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    ASSERT_TRUE(put_first(t, 5));
    ASSERT_EQ_INT(HASHTABLE_OK,
                  hashtable_remove(t, &probe, &key_out, &value_out));
    ASSERT_EQ_PTR(&keys[2], key_out);
    ASSERT_EQ_PTR(&values[2], value_out);
    ASSERT_EQ_INT(4, hashtable_size(t));
    ASSERT_FALSE(hashtable_contains(t, &probe));
    ASSERT_EQ_INT(HASHTABLE_ERR_NOT_FOUND, hashtable_get(t, &probe, &out));
    /* The others are still there. */
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_get(t, &keys[3], &out));
    ASSERT_EQ_PTR(&values[3], out);
    hashtable_destroy(t);
}

TEST(test_remove_with_null_outputs)
{
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    ASSERT_TRUE(put_first(t, 2));
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_remove(t, &keys[0], NULL, NULL));
    ASSERT_EQ_INT(1, hashtable_size(t));
    hashtable_destroy(t);
}

TEST(test_remove_missing_fails_and_leaves_outputs_unchanged)
{
    int missing = 99;
    void *key_out = &keys[7];
    void *value_out = &values[7];
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    ASSERT_EQ_INT(HASHTABLE_ERR_NOT_FOUND,
                  hashtable_remove(t, &missing, &key_out, &value_out));
    ASSERT_TRUE(put_first(t, 3));
    ASSERT_EQ_INT(HASHTABLE_ERR_NOT_FOUND,
                  hashtable_remove(t, &missing, &key_out, &value_out));
    ASSERT_EQ_PTR(&keys[7], key_out);
    ASSERT_EQ_PTR(&values[7], value_out);
    ASSERT_EQ_INT(3, hashtable_size(t));
    hashtable_destroy(t);
}

TEST(test_remove_twice_fails_the_second_time)
{
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    ASSERT_TRUE(put_first(t, 2));
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_remove(t, &keys[0], NULL, NULL));
    ASSERT_EQ_INT(HASHTABLE_ERR_NOT_FOUND,
                  hashtable_remove(t, &keys[0], NULL, NULL));
    ASSERT_EQ_INT(1, hashtable_size(t));
    hashtable_destroy(t);
}

TEST(test_remove_every_entry_then_reuse)
{
    void *out = NULL;
    size_t i;
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    ASSERT_TRUE(put_first(t, ARRAY_LEN(keys)));
    for (i = 0; i < ARRAY_LEN(keys); i++) {
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_remove(t, &keys[i], NULL, NULL));
    }
    ASSERT_TRUE(hashtable_is_empty(t));
    ASSERT_TRUE(put_first(t, ARRAY_LEN(keys)));
    ASSERT_EQ_INT(ARRAY_LEN(keys), hashtable_size(t));
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_get(t, &keys[5], &out));
    ASSERT_EQ_PTR(&values[5], out);
    hashtable_destroy(t);
}

/* ---- collisions --------------------------------------------------------- */

TEST(test_all_keys_colliding)
{
    /*
     * With hash_zero, every key lands in the same bucket (or probes from
     * the same slot), so this checks that keys are told apart by equality,
     * not by hash.
     */
    enum { N = 200 };
    static int k[N], v[N];
    void *out = NULL;
    size_t i;
    HashTable *t = hashtable_create(hash_zero, equal_int);
    ASSERT_NOT_NULL(t);
    for (i = 0; i < N; i++) {
        k[i] = (int)i;
        v[i] = (int)(10 * i);
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_put(t, &k[i], &v[i], NULL));
    }
    ASSERT_EQ_INT(N, hashtable_size(t));
    for (i = 0; i < N; i++) {
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_get(t, &k[i], &out));
        ASSERT_EQ_PTR(&v[i], out);
    }
    for (i = 0; i < N; i += 3) {
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_remove(t, &k[i], NULL, NULL));
    }
    for (i = 0; i < N; i++) {
        ASSERT_EQ_INT(i % 3 != 0, hashtable_contains(t, &k[i]));
    }
    for (i = 0; i < N; i += 3) { /* and put them back */
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_put(t, &k[i], &v[i], NULL));
    }
    ASSERT_EQ_INT(N, hashtable_size(t));
    for (i = 0; i < N; i++) {
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_get(t, &k[i], &out));
        ASSERT_EQ_PTR(&v[i], out);
    }
    hashtable_destroy(t);
}

TEST(test_removing_a_collided_key_keeps_later_ones_findable)
{
    /*
     * 1, 2 and 3 collide. In open addressing they sit in consecutive
     * slots; removing 2 must leave a tombstone, or the search for 3 stops
     * at the gap and misses it.
     */
    void *out = NULL;
    HashTable *t = hashtable_create(hash_zero, equal_int);
    ASSERT_NOT_NULL(t);
    ASSERT_TRUE(put_first(t, 3));
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_remove(t, &keys[1], NULL, NULL));
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_get(t, &keys[2], &out));
    ASSERT_EQ_PTR(&values[2], out);
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_get(t, &keys[0], &out));
    ASSERT_EQ_PTR(&values[0], out);
    /* Putting 3 again must replace it, not add a second copy. */
    ASSERT_EQ_INT(HASHTABLE_REPLACED,
                  hashtable_put(t, &keys[2], &values[2], NULL));
    ASSERT_EQ_INT(2, hashtable_size(t));
    hashtable_destroy(t);
}

TEST(test_hashes_near_size_max)
{
    enum { N = 100 };
    static int k[N], v[N];
    void *out = NULL;
    size_t i;
    HashTable *t = hashtable_create(hash_huge, equal_int);
    ASSERT_NOT_NULL(t);
    for (i = 0; i < N; i++) {
        k[i] = (int)i;
        v[i] = (int)i;
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_put(t, &k[i], &v[i], NULL));
    }
    for (i = 0; i < N; i++) {
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_get(t, &k[i], &out));
        ASSERT_EQ_PTR(&v[i], out);
    }
    hashtable_destroy(t);
}

/* ---- growing ------------------------------------------------------------ */

TEST(test_load_factor_stays_at_most_three_quarters)
{
    enum { N = 1000 };
    static int k[N], v[N];
    void *out = NULL;
    size_t i, first_buckets;
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    first_buckets = hashtable_bucket_count(t);
    for (i = 0; i < N; i++) {
        k[i] = (int)i;
        v[i] = (int)i;
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_put(t, &k[i], &v[i], NULL));
        /* size <= 0.75 * buckets, in integers */
        ASSERT_TRUE(4 * hashtable_size(t) <= 3 * hashtable_bucket_count(t));
    }
    ASSERT_TRUE(hashtable_bucket_count(t) > first_buckets);
    for (i = 0; i < N; i++) { /* every entry survived the moves */
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_get(t, &k[i], &out));
        ASSERT_EQ_PTR(&v[i], out);
    }
    hashtable_destroy(t);
}

TEST(test_replacing_does_not_grow_the_table)
{
    size_t i, buckets;
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    ASSERT_TRUE(put_first(t, 2));
    buckets = hashtable_bucket_count(t);
    for (i = 0; i < 1000; i++) {
        ASSERT_EQ_INT(HASHTABLE_REPLACED,
                      hashtable_put(t, &keys[0], &values[i % 8], NULL));
    }
    ASSERT_EQ_INT(2, hashtable_size(t));
    ASSERT_EQ_INT(buckets, hashtable_bucket_count(t));
    hashtable_destroy(t);
}

TEST(test_churn_does_not_keep_growing_the_table)
{
    /*
     * Keeps WINDOW entries while N different keys pass through (each step
     * removes the oldest key and puts a new one). The size never exceeds
     * WINDOW, so the table needs about WINDOW / 0.75 buckets and should
     * stay near that. An open-addressing table that counts tombstones but
     * never clears them would keep doubling here.
     */
    enum { N = 10000, WINDOW = 100 };
    static int k[N], v[N];
    void *out = NULL;
    size_t i;
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    for (i = 0; i < N; i++) {
        k[i] = (int)i;
        v[i] = (int)i;
    }
    for (i = 0; i < WINDOW; i++) {
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_put(t, &k[i], &v[i], NULL));
    }
    for (i = WINDOW; i < N; i++) {
        ASSERT_EQ_INT(HASHTABLE_OK,
                      hashtable_remove(t, &k[i - WINDOW], NULL, NULL));
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_put(t, &k[i], &v[i], NULL));
        ASSERT_EQ_INT(WINDOW, hashtable_size(t));
    }
    for (i = N - WINDOW; i < N; i++) {
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_get(t, &k[i], &out));
        ASSERT_EQ_PTR(&v[i], out);
    }
    for (i = 0; i < N - WINDOW; i += 97) {
        ASSERT_FALSE(hashtable_contains(t, &k[i]));
    }
    /* Generous: 16 times what WINDOW entries need. */
    ASSERT_TRUE(hashtable_bucket_count(t) <= 16 * WINDOW);
    hashtable_destroy(t);
}

TEST(test_many_entries)
{
    enum { N = 10000 };
    static int k[N], v[N];
    void *out = NULL;
    size_t i;
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    for (i = 0; i < N; i++) {
        k[i] = (int)(i * 7919); /* spread-out keys */
        v[i] = (int)i;
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_put(t, &k[i], &v[i], NULL));
    }
    ASSERT_EQ_INT(N, hashtable_size(t));
    for (i = 0; i < N; i++) {
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_get(t, &k[i], &out));
        ASSERT_EQ_PTR(&v[i], out);
    }
    for (i = 0; i < N; i += 2) {
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_remove(t, &k[i], NULL, NULL));
    }
    ASSERT_EQ_INT(N / 2, hashtable_size(t));
    for (i = 0; i < N; i++) {
        ASSERT_EQ_INT(i % 2 == 1, hashtable_contains(t, &k[i]));
    }
    /* Churn: remove and re-add, which fills an open-addressing table with
     * tombstones unless they are reused or cleared when growing. */
    for (i = 1; i < N; i += 2) {
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_remove(t, &k[i], NULL, NULL));
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_put(t, &k[i], &v[i], NULL));
    }
    ASSERT_EQ_INT(N / 2, hashtable_size(t));
    for (i = 1; i < N; i += 2) {
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_get(t, &k[i], &out));
        ASSERT_EQ_PTR(&v[i], out);
    }
    hashtable_destroy(t);
}

/* ---- clear -------------------------------------------------------------- */

TEST(test_clear_empties_table_and_keeps_it_usable)
{
    void *out = NULL;
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    ASSERT_TRUE(put_first(t, ARRAY_LEN(keys)));
    hashtable_clear(t);
    ASSERT_EQ_INT(0, hashtable_size(t));
    ASSERT_TRUE(hashtable_is_empty(t));
    ASSERT_TRUE(hashtable_bucket_count(t) >= 1);
    ASSERT_FALSE(hashtable_contains(t, &keys[0]));
    ASSERT_TRUE(put_first(t, 2));
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_get(t, &keys[1], &out));
    ASSERT_EQ_PTR(&values[1], out);
    ASSERT_EQ_INT(2, hashtable_size(t));
    hashtable_destroy(t);
}

TEST(test_clear_null_does_nothing)
{
    hashtable_clear(NULL);
}

/* ---- foreach ------------------------------------------------------------ */

TEST(test_foreach_visits_every_entry_once)
{
    enum { N = 300 };
    static int k[N], v[N];
    static Census c;
    size_t i;
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    for (i = 0; i < N; i++) {
        k[i] = (int)i;
        v[i] = (int)(10 * i);
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_put(t, &k[i], &v[i], NULL));
    }
    memset(&c, 0, sizeof c);
    c.values_match = 1;
    c.keys_in_range = 1;
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_foreach(t, count_entry, &c));
    ASSERT_EQ_INT(N, c.total);
    ASSERT_TRUE(c.keys_in_range);
    ASSERT_TRUE(c.values_match); /* each key came with its own value */
    for (i = 0; i < N; i++) {
        ASSERT_EQ_INT(1, c.visits[i]);
    }
    hashtable_destroy(t);
}

TEST(test_foreach_on_empty_table_visits_nothing)
{
    static Census c;
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    memset(&c, 0, sizeof c);
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_foreach(t, count_entry, &c));
    ASSERT_EQ_INT(0, c.total);
    hashtable_destroy(t);
}

TEST(test_foreach_skips_removed_entries)
{
    static Census c;
    int k[] = {1, 2, 3, 4};
    int v[] = {10, 20, 30, 40};
    size_t i;
    HashTable *t = hashtable_create(hash_zero, equal_int);
    ASSERT_NOT_NULL(t);
    for (i = 0; i < 4; i++) {
        ASSERT_EQ_INT(HASHTABLE_OK, hashtable_put(t, &k[i], &v[i], NULL));
    }
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_remove(t, &k[1], NULL, NULL));
    memset(&c, 0, sizeof c);
    c.values_match = 1;
    c.keys_in_range = 1;
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_foreach(t, count_entry, &c));
    ASSERT_EQ_INT(3, c.total);
    ASSERT_EQ_INT(0, c.visits[2]);
    ASSERT_EQ_INT(1, c.visits[3]);
    hashtable_destroy(t);
}

/* ---- string keys -------------------------------------------------------- */

TEST(test_hash_string_depends_on_characters_not_address)
{
    char a[] = "hello"; /* two arrays: same characters, different memory */
    char b[] = "hello";
    ASSERT_EQ_INT(hashtable_hash_string(a), hashtable_hash_string(b));
    ASSERT_EQ_INT(hashtable_hash_string(""), hashtable_hash_string(""));
    ASSERT_TRUE(hashtable_hash_string("ab") != hashtable_hash_string("ba"));
    ASSERT_TRUE(hashtable_hash_string("a") != hashtable_hash_string("b"));
}

static int compare_size(const void *a, const void *b)
{
    size_t x = *(const size_t *)a;
    size_t y = *(const size_t *)b;
    return (x > y) - (x < y);
}

TEST(test_hash_string_rarely_collides)
{
    /* "key0" .. "key999": a good hash gives (almost) all distinct values. */
    enum { N = 1000 };
    static size_t hashes[N];
    char buf[16];
    size_t i, distinct = 1;
    for (i = 0; i < N; i++) {
        snprintf(buf, sizeof buf, "key%u", (unsigned)i);
        hashes[i] = hashtable_hash_string(buf);
    }
    qsort(hashes, N, sizeof hashes[0], compare_size);
    for (i = 1; i < N; i++) {
        if (hashes[i] != hashes[i - 1]) {
            distinct++;
        }
    }
    ASSERT_TRUE(distinct >= 990);
}

TEST(test_equal_string_compares_characters)
{
    char a[] = "apple";
    char b[] = "apple";
    ASSERT_TRUE(hashtable_equal_string(a, b));
    ASSERT_TRUE(hashtable_equal_string("", ""));
    ASSERT_FALSE(hashtable_equal_string("apple", "apples"));
    ASSERT_FALSE(hashtable_equal_string("apple", "Apple"));
    ASSERT_FALSE(hashtable_equal_string("", "a"));
}

TEST(test_table_with_string_keys)
{
    char *fruits[] = {"apple", "banana", "cherry", "date", "elderberry"};
    int counts[]   = {3, 5, 7, 11, 13};
    char probe[16];
    void *out = NULL;
    size_t i;
    HashTable *t = hashtable_create(hashtable_hash_string,
                                    hashtable_equal_string);
    ASSERT_NOT_NULL(t);
    for (i = 0; i < ARRAY_LEN(fruits); i++) {
        ASSERT_EQ_INT(HASHTABLE_OK,
                      hashtable_put(t, fruits[i], &counts[i], NULL));
    }
    strcpy(probe, "cherry"); /* same characters, different memory */
    ASSERT_EQ_INT(HASHTABLE_OK, hashtable_get(t, probe, &out));
    ASSERT_EQ_PTR(&counts[2], out);
    strcpy(probe, "cherr");
    ASSERT_FALSE(hashtable_contains(t, probe));
    strcpy(probe, "banana");
    ASSERT_EQ_INT(HASHTABLE_REPLACED,
                  hashtable_put(t, probe, &counts[0], NULL));
    ASSERT_EQ_INT(ARRAY_LEN(fruits), hashtable_size(t));
    hashtable_destroy(t);
}

/* ---- error cases -------------------------------------------------------- */

TEST(test_null_table_arguments)
{
    void *out = &values[0];
    void *key_out = &keys[0];
    static Census c;
    memset(&c, 0, sizeof c);
    ASSERT_EQ_INT(HASHTABLE_ERR_NULL,
                  hashtable_put(NULL, &keys[0], &values[0], &out));
    ASSERT_EQ_INT(HASHTABLE_ERR_NULL,
                  hashtable_remove(NULL, &keys[0], &key_out, &out));
    ASSERT_EQ_INT(HASHTABLE_ERR_NULL, hashtable_get(NULL, &keys[0], &out));
    ASSERT_EQ_INT(HASHTABLE_ERR_NULL,
                  hashtable_foreach(NULL, count_entry, &c));
    ASSERT_EQ_PTR(&values[0], out);
    ASSERT_EQ_PTR(&keys[0], key_out);
    ASSERT_EQ_INT(0, c.total);
    ASSERT_FALSE(hashtable_contains(NULL, &keys[0]));
    ASSERT_EQ_INT(0, hashtable_size(NULL));
    ASSERT_TRUE(hashtable_is_empty(NULL));
    ASSERT_EQ_INT(0, hashtable_bucket_count(NULL));
}

TEST(test_null_out_and_callback_arguments)
{
    HashTable *t = hashtable_create(hash_int, equal_int);
    ASSERT_NOT_NULL(t);
    ASSERT_TRUE(put_first(t, 1));
    ASSERT_EQ_INT(HASHTABLE_ERR_NULL, hashtable_get(t, &keys[0], NULL));
    ASSERT_EQ_INT(HASHTABLE_ERR_NULL, hashtable_foreach(t, NULL, NULL));
    ASSERT_EQ_INT(1, hashtable_size(t));
    hashtable_destroy(t);
}

int main(void)
{
    /* lifecycle */
    RUN_TEST(test_create_returns_empty_table);
    RUN_TEST(test_create_without_functions_fails);
    RUN_TEST(test_destroy_null_does_nothing);
    RUN_TEST(test_destroy_non_empty_table);
    /* put and get */
    RUN_TEST(test_put_then_get);
    RUN_TEST(test_get_with_an_equal_key_at_another_address);
    RUN_TEST(test_get_missing_fails_and_leaves_value_unchanged);
    RUN_TEST(test_put_existing_key_replaces_value);
    RUN_TEST(test_replace_without_asking_for_old_value);
    RUN_TEST(test_put_new_key_leaves_old_value_unchanged);
    RUN_TEST(test_null_value_is_allowed);
    /* remove */
    RUN_TEST(test_remove_returns_stored_key_and_value);
    RUN_TEST(test_remove_with_null_outputs);
    RUN_TEST(test_remove_missing_fails_and_leaves_outputs_unchanged);
    RUN_TEST(test_remove_twice_fails_the_second_time);
    RUN_TEST(test_remove_every_entry_then_reuse);
    /* collisions */
    RUN_TEST(test_all_keys_colliding);
    RUN_TEST(test_removing_a_collided_key_keeps_later_ones_findable);
    RUN_TEST(test_hashes_near_size_max);
    /* growing */
    RUN_TEST(test_load_factor_stays_at_most_three_quarters);
    RUN_TEST(test_replacing_does_not_grow_the_table);
    RUN_TEST(test_churn_does_not_keep_growing_the_table);
    RUN_TEST(test_many_entries);
    /* clear */
    RUN_TEST(test_clear_empties_table_and_keeps_it_usable);
    RUN_TEST(test_clear_null_does_nothing);
    /* foreach */
    RUN_TEST(test_foreach_visits_every_entry_once);
    RUN_TEST(test_foreach_on_empty_table_visits_nothing);
    RUN_TEST(test_foreach_skips_removed_entries);
    /* string keys */
    RUN_TEST(test_hash_string_depends_on_characters_not_address);
    RUN_TEST(test_hash_string_rarely_collides);
    RUN_TEST(test_equal_string_compares_characters);
    RUN_TEST(test_table_with_string_keys);
    /* error cases */
    RUN_TEST(test_null_table_arguments);
    RUN_TEST(test_null_out_and_callback_arguments);
    return TEST_SUMMARY();
}
