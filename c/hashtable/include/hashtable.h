/*
 * hashtable.h - HashTable ADT: a map from keys to values, using hashing.
 *
 * Each key appears at most once and maps to one value. Keys are found by a
 * hash function and an equality function given at creation: keys that are
 * equal must have the same hash.
 *
 * Keys and values are generic pointers (void *). The table stores the
 * pointers only: it never copies or frees them, and reads keys only through
 * the hash and equality functions. The caller owns the keys and values,
 * must keep them valid while they are in the table, and must not change a
 * key in a way that changes its hash or equality while it is stored.
 * Values may be NULL. Keys may be NULL only if your functions accept NULL.
 *
 * The representation is hidden: callers get an opaque HashTable * from
 * hashtable_create(). Separate chaining and open addressing both fit this
 * interface.
 *
 * Load factor: the table keeps size <= 0.75 * bucket count, growing (and
 * moving every entry to its new bucket) when a put would exceed that. So
 * put, get and remove cost O(1) on average with a good hash, but O(n) in
 * the worst case, when many keys share a hash. The order of entries is
 * unspecified and changes when the table grows.
 */
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <stdbool.h>
#include <stddef.h>

/* Opaque table type. Its definition is private to hashtable.c. */
typedef struct HashTable HashTable;

/* Result of an operation. */
typedef enum {
    HASHTABLE_OK = 0,              /* success */
    HASHTABLE_REPLACED,            /* success: put replaced an existing value */
    HASHTABLE_ERR_NULL,            /* a required pointer argument was NULL */
    HASHTABLE_ERR_NOT_FOUND,       /* no entry with an equal key */
    HASHTABLE_ERR_NOMEM,           /* memory allocation failed */
    HASHTABLE_ERR_NOT_IMPLEMENTED  /* returned only by unfinished stubs */
} HashTableStatus;

/* Returns the hash of key. Equal keys must have equal hashes. */
typedef size_t (*HashTableHash)(const void *key);

/* Returns true if keys a and b are equal. */
typedef bool (*HashTableEqual)(const void *a, const void *b);

/*
 * Called once per entry by hashtable_foreach(). ctx is the pointer passed
 * to hashtable_foreach(), for the caller's own state.
 */
typedef void (*HashTableVisit)(void *key, void *value, void *ctx);

/* ---- lifecycle ---------------------------------------------------------- */

/*
 * Creates an empty table that uses hash and equal for its keys.
 *
 * Returns: a new table, or NULL if hash or equal is NULL or memory
 *          allocation fails. The caller must release it with
 *          hashtable_destroy().
 * Post:    hashtable_size(result) == 0, hashtable_bucket_count(result) >= 1.
 * Cost:    O(1).
 */
HashTable *hashtable_create(HashTableHash hash, HashTableEqual equal);

/*
 * Destroys a table and frees the memory it uses. Keys and values are not
 * freed.
 *
 * Pre:     t is NULL or was returned by hashtable_create() and not yet
 *          destroyed. Passing NULL does nothing.
 * Post:    t must not be used again.
 * Cost:    O(n + bucket count).
 */
void hashtable_destroy(HashTable *t);

/* ---- updating ----------------------------------------------------------- */

/*
 * Maps key to value.
 *
 * If no entry has a key equal to key, adds one and returns HASHTABLE_OK.
 * If one does, replaces its value, stores the previous value in
 * *old_value (when old_value is not NULL) and returns HASHTABLE_REPLACED;
 * the stored key stays the one first put, and the key passed in is not
 * stored. Both results mean success.
 *
 * Returns: HASHTABLE_OK, HASHTABLE_REPLACED, HASHTABLE_ERR_NULL if t is
 *          NULL, or HASHTABLE_ERR_NOMEM if the table could not grow (the
 *          table is then unchanged).
 * Post:    hashtable_size(t) <= 0.75 * hashtable_bucket_count(t).
 * Cost:    O(1) on average (amortized over growth); O(n) worst case.
 */
HashTableStatus hashtable_put(HashTable *t, void *key, void *value,
                              void **old_value);

/*
 * Removes the entry whose key equals key. Stores its key (the pointer that
 * was put, not the key passed in) in *key_out and its value in *value_out;
 * either may be NULL if you don't need it.
 *
 * Returns: HASHTABLE_OK, HASHTABLE_ERR_NULL if t is NULL, or
 *          HASHTABLE_ERR_NOT_FOUND. On failure *key_out and *value_out are
 *          left unchanged.
 * Cost:    O(1) on average; O(n) worst case.
 */
HashTableStatus hashtable_remove(HashTable *t, const void *key,
                                 void **key_out, void **value_out);

/*
 * Removes every entry. Keys and values are not freed. The table stays
 * usable. Passing NULL does nothing.
 *
 * Post:    hashtable_size(t) == 0.
 * Cost:    O(n + bucket count).
 */
void hashtable_clear(HashTable *t);

/* ---- looking up --------------------------------------------------------- */

/*
 * Stores the value mapped to key in *value. key may be a different object
 * that is equal to the stored key.
 *
 * Returns: HASHTABLE_OK, HASHTABLE_ERR_NULL if t or value is NULL, or
 *          HASHTABLE_ERR_NOT_FOUND. On failure *value is left unchanged.
 * Cost:    O(1) on average; O(n) worst case.
 */
HashTableStatus hashtable_get(const HashTable *t, const void *key,
                              void **value);

/*
 * Returns true if an entry's key equals key. A NULL table contains nothing.
 * Cost:    O(1) on average; O(n) worst case.
 */
bool hashtable_contains(const HashTable *t, const void *key);

/*
 * Calls visit(key, value, ctx) once for every entry, in unspecified order.
 * visit must not add to or remove from the table.
 *
 * Returns: HASHTABLE_OK, or HASHTABLE_ERR_NULL if t or visit is NULL.
 * Cost:    O(n + bucket count).
 */
HashTableStatus hashtable_foreach(const HashTable *t, HashTableVisit visit,
                                  void *ctx);

/* ---- size --------------------------------------------------------------- */

/*
 * Returns the number of entries, or 0 if t is NULL.
 * Cost:    O(1).
 */
size_t hashtable_size(const HashTable *t);

/*
 * Returns true if the table holds no entries. A NULL table counts as empty.
 * Cost:    O(1).
 */
bool hashtable_is_empty(const HashTable *t);

/*
 * Returns the number of buckets (slots) the table has now, or 0 if t is
 * NULL. Exposed so the load factor, size / bucket count, can be checked.
 * Cost:    O(1).
 */
size_t hashtable_bucket_count(const HashTable *t);

/* ---- helpers for string keys -------------------------------------------- */
/*
 * Ready-made hash and equality functions for keys that are NUL-terminated
 * strings (char *), to pass to hashtable_create(). Both compare the
 * characters, not the pointers. Keys must not be NULL.
 */

/*
 * Returns a hash of the string's characters. Strings with the same
 * characters get the same hash, and different strings should rarely
 * collide (a sum of the characters is not good enough: "ab" and "ba"
 * collide).
 * Cost:    O(length).
 */
size_t hashtable_hash_string(const void *key);

/*
 * Returns true if the two strings have the same characters.
 * Cost:    O(length).
 */
bool hashtable_equal_string(const void *a, const void *b);

#endif /* HASHTABLE_H */
