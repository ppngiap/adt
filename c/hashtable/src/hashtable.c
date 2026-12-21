/*
 * hashtable.c - HashTable ADT implementation (STUB).
 *
 * Every function below compiles but does no real work, so the test harness
 * builds and then fails. Replace each stub body with a real implementation
 * until `make test` passes.
 *
 * Choose a representation and define struct HashTable here. Two common
 * ones, both hidden behind the same interface:
 *
 * 1. Separate chaining: an array of buckets, each a linked list of the
 *    entries whose hash lands there.
 *
 *        typedef struct Entry {
 *            void         *key;
 *            void         *value;
 *            struct Entry *next;
 *        } Entry;
 *
 *        struct HashTable {
 *            Entry        **buckets;       array of bucket_count lists
 *            size_t         bucket_count;
 *            size_t         size;
 *            HashTableHash  hash;
 *            HashTableEqual equal;
 *        };
 *
 *    The bucket of a key is hash(key) % bucket_count.
 *
 * 2. Open addressing (linear probing): one array of slots. A key goes in
 *    the first free slot at or after hash(key) % bucket_count, wrapping
 *    around at the end. A removed slot must become a "tombstone", not
 *    empty: a search stops at an empty slot, so emptying it would hide
 *    keys stored after it. Count tombstones when deciding to grow.
 *
 * Growing: when a put would make size > 0.75 * bucket_count, allocate a
 * bigger array (say twice the size) and insert every entry again. Each
 * entry's bucket depends on bucket_count, so the entries cannot be copied
 * across as they are. Save each key's hash in its entry if you don't want
 * to call hash() again.
 *
 * hashtable_hash_string: FNV-1a is short and good. Start with an offset
 * basis, and for each character XOR it in, then multiply by a prime:
 *     h = 2166136261; for each byte c: h ^= c; h *= 16777619;
 * (These are the 32-bit constants; 64-bit ones exist too.)
 *
 * Callers never see these definitions, so you can switch representation
 * later without changing hashtable.h or the tests. Try both.
 */
#include "hashtable.h"

#include <stdlib.h>
#include <string.h>

/* TODO: define the representation. */

/* ---- lifecycle ---------------------------------------------------------- */

HashTable *hashtable_create(HashTableHash hash, HashTableEqual equal)
{
    /* TODO: return NULL if hash or equal is NULL. */
    (void)hash;
    (void)equal;
    return NULL;
}

void hashtable_destroy(HashTable *t)
{
    /* TODO: free every entry and the bucket array (not keys or values). */
    (void)t;
}

/* ---- updating ----------------------------------------------------------- */

HashTableStatus hashtable_put(HashTable *t, void *key, void *value,
                              void **old_value)
{
    /* TODO: replace if the key is there; otherwise grow if needed, add. */
    (void)t;
    (void)key;
    (void)value;
    (void)old_value;
    return HASHTABLE_ERR_NOT_IMPLEMENTED;
}

HashTableStatus hashtable_remove(HashTable *t, const void *key,
                                 void **key_out, void **value_out)
{
    /* TODO */
    (void)t;
    (void)key;
    (void)key_out;
    (void)value_out;
    return HASHTABLE_ERR_NOT_IMPLEMENTED;
}

void hashtable_clear(HashTable *t)
{
    /* TODO */
    (void)t;
}

/* ---- looking up --------------------------------------------------------- */

HashTableStatus hashtable_get(const HashTable *t, const void *key,
                              void **value)
{
    /* TODO */
    (void)t;
    (void)key;
    (void)value;
    return HASHTABLE_ERR_NOT_IMPLEMENTED;
}

bool hashtable_contains(const HashTable *t, const void *key)
{
    /* TODO */
    (void)t;
    (void)key;
    return false;
}

HashTableStatus hashtable_foreach(const HashTable *t, HashTableVisit visit,
                                  void *ctx)
{
    /* TODO */
    (void)t;
    (void)visit;
    (void)ctx;
    return HASHTABLE_ERR_NOT_IMPLEMENTED;
}

/* ---- size --------------------------------------------------------------- */

size_t hashtable_size(const HashTable *t)
{
    /* TODO */
    (void)t;
    return 0;
}

bool hashtable_is_empty(const HashTable *t)
{
    /* TODO */
    (void)t;
    return false;
}

size_t hashtable_bucket_count(const HashTable *t)
{
    /* TODO */
    (void)t;
    return 0;
}

/* ---- helpers for string keys -------------------------------------------- */

size_t hashtable_hash_string(const void *key)
{
    /* TODO: see the FNV-1a note at the top of this file. */
    (void)key;
    return 0;
}

bool hashtable_equal_string(const void *a, const void *b)
{
    /* TODO */
    (void)a;
    (void)b;
    return false;
}
