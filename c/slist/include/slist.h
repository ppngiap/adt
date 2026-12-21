/*
 * slist.h - SList ADT: a singly linked list.
 *
 * A sequence of items, each reachable by position (index 0 is the front).
 * Items are generic pointers (void *). The list stores the pointers only:
 * it never copies, frees or dereferences the items (except through a
 * callback you pass in). The caller owns the items and must keep them valid
 * while they are in the list. NULL is a valid item.
 *
 * The representation is hidden: callers get an opaque SList * from
 * slist_create() and never see a node. The costs below assume the list keeps
 * a head pointer, a tail pointer and a count, with one link per node.
 */
#ifndef SLIST_H
#define SLIST_H

#include <stdbool.h>
#include <stddef.h>

/* Opaque list type. Its definition (and the node type) is private to slist.c. */
typedef struct SList SList;

/* Result of an operation that can fail. */
typedef enum {
    SLIST_OK = 0,              /* success */
    SLIST_ERR_NULL,            /* a required pointer argument was NULL */
    SLIST_ERR_EMPTY,           /* front, back or pop on an empty list */
    SLIST_ERR_INDEX,           /* index out of range */
    SLIST_ERR_NOT_FOUND,       /* slist_find found no matching item */
    SLIST_ERR_NOMEM,           /* memory allocation failed */
    SLIST_ERR_NOT_IMPLEMENTED  /* returned only by unfinished stubs */
} SListStatus;

/*
 * Compares two items. Returns 0 when they are equal (any other value
 * otherwise; only equality is used).
 */
typedef int (*SListCompare)(const void *a, const void *b);

/*
 * Called once per item by slist_foreach(), in order from front to back.
 * ctx is the pointer passed to slist_foreach(), for the caller's own state.
 */
typedef void (*SListVisit)(void *item, void *ctx);

/* ---- lifecycle ---------------------------------------------------------- */

/*
 * Creates an empty list.
 *
 * Returns: a new list, or NULL if memory allocation fails.
 *          The caller must release it with slist_destroy().
 * Post:    slist_size(result) == 0.
 * Cost:    O(1).
 */
SList *slist_create(void);

/*
 * Destroys a list and frees every node. The items are not freed.
 *
 * Pre:     l is NULL or was returned by slist_create() and not yet
 *          destroyed. Passing NULL does nothing.
 * Post:    l must not be used again.
 * Cost:    O(n).
 */
void slist_destroy(SList *l);

/* ---- adding ------------------------------------------------------------- */

/*
 * Inserts item at the front (it becomes index 0).
 *
 * Returns: SLIST_OK, SLIST_ERR_NULL if l is NULL, or SLIST_ERR_NOMEM (the
 *          list is then unchanged).
 * Cost:    O(1).
 */
SListStatus slist_push_front(SList *l, void *item);

/*
 * Appends item at the back (it becomes index size - 1).
 *
 * Returns: SLIST_OK, SLIST_ERR_NULL if l is NULL, or SLIST_ERR_NOMEM (the
 *          list is then unchanged).
 * Cost:    O(1).
 */
SListStatus slist_push_back(SList *l, void *item);

/*
 * Inserts item so that it ends up at position index. Items from index on
 * move back by one. index == size appends.
 *
 * Returns: SLIST_OK, SLIST_ERR_NULL if l is NULL, SLIST_ERR_INDEX if
 *          index > size, or SLIST_ERR_NOMEM. On failure the list is
 *          unchanged.
 * Cost:    O(index); O(1) at the front or the back.
 */
SListStatus slist_insert(SList *l, size_t index, void *item);

/* ---- removing ----------------------------------------------------------- */

/*
 * Removes the front item and stores it in *out.
 *
 * Returns: SLIST_OK, SLIST_ERR_NULL if l or out is NULL, or SLIST_ERR_EMPTY.
 *          On failure *out is left unchanged.
 * Cost:    O(1).
 */
SListStatus slist_pop_front(SList *l, void **out);

/*
 * Removes the back item and stores it in *out.
 *
 * Returns: as slist_pop_front().
 * Cost:    O(n): with one link per node, the node before the tail has to be
 *          found by walking from the head.
 */
SListStatus slist_pop_back(SList *l, void **out);

/*
 * Removes the item at position index and stores it in *out. Items after
 * index move forward by one.
 *
 * Returns: SLIST_OK, SLIST_ERR_NULL if l or out is NULL, or SLIST_ERR_INDEX
 *          if index >= size. On failure *out and the list are unchanged.
 * Cost:    O(index).
 */
SListStatus slist_remove(SList *l, size_t index, void **out);

/*
 * Removes every item. The items are not freed. The list stays usable.
 * Passing NULL does nothing.
 *
 * Post:    slist_size(l) == 0.
 * Cost:    O(n).
 */
void slist_clear(SList *l);

/* ---- reading and replacing ---------------------------------------------- */

/*
 * Stores the front item in *out, without removing it.
 *
 * Returns: SLIST_OK, SLIST_ERR_NULL if l or out is NULL, or SLIST_ERR_EMPTY.
 *          On failure *out is left unchanged.
 * Cost:    O(1).
 */
SListStatus slist_front(const SList *l, void **out);

/*
 * Stores the back item in *out, without removing it.
 *
 * Returns: as slist_front().
 * Cost:    O(1).
 */
SListStatus slist_back(const SList *l, void **out);

/*
 * Stores the item at position index in *out.
 *
 * Returns: SLIST_OK, SLIST_ERR_NULL if l or out is NULL, or SLIST_ERR_INDEX
 *          if index >= size. On failure *out is left unchanged.
 * Cost:    O(index).
 */
SListStatus slist_get(const SList *l, size_t index, void **out);

/*
 * Replaces the item at position index with item. The old item is not freed.
 *
 * Returns: SLIST_OK, SLIST_ERR_NULL if l is NULL, or SLIST_ERR_INDEX if
 *          index >= size (the list is then unchanged).
 * Cost:    O(index).
 */
SListStatus slist_set(SList *l, size_t index, void *item);

/* ---- searching and traversal -------------------------------------------- */

/*
 * Finds the first item, from the front, that equals key, and stores its
 * position in *index. If cmp is NULL, items are compared by pointer
 * identity; otherwise cmp(item, key) == 0 means equal.
 *
 * Returns: SLIST_OK, SLIST_ERR_NULL if l or index is NULL, or
 *          SLIST_ERR_NOT_FOUND. On failure *index is left unchanged.
 * Cost:    O(n).
 */
SListStatus slist_find(const SList *l, const void *key, SListCompare cmp,
                       size_t *index);

/*
 * Calls visit(item, ctx) for every item, front to back. visit must not
 * add to or remove from the list.
 *
 * Returns: SLIST_OK, or SLIST_ERR_NULL if l or visit is NULL.
 * Cost:    O(n).
 */
SListStatus slist_foreach(const SList *l, SListVisit visit, void *ctx);

/*
 * Reverses the order of the items in place, without allocating.
 * Passing NULL does nothing.
 *
 * Cost:    O(n).
 */
void slist_reverse(SList *l);

/* ---- size --------------------------------------------------------------- */

/*
 * Returns the number of items, or 0 if l is NULL.
 * Cost:    O(1).
 */
size_t slist_size(const SList *l);

/*
 * Returns true if the list holds no items. A NULL list counts as empty.
 * Cost:    O(1).
 */
bool slist_is_empty(const SList *l);

#endif /* SLIST_H */
