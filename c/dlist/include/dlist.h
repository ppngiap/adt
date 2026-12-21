/*
 * dlist.h - DList ADT: a doubly linked list.
 *
 * A sequence of items, each reachable by position (index 0 is the front).
 * Items are generic pointers (void *). The list stores the pointers only:
 * it never copies, frees or dereferences the items (except through a
 * callback you pass in). The caller owns the items and must keep them valid
 * while they are in the list. NULL is a valid item.
 *
 * The representation is hidden: callers get an opaque DList * from
 * dlist_create() and never see a node. The costs below assume the list keeps
 * a head pointer, a tail pointer and a count, with two links per node (next
 * and prev).
 *
 * The interface matches slist.h, so the two can be compared, with these
 * differences that the second link makes possible:
 *   - dlist_pop_back() is O(1) (O(n) in a singly linked list);
 *   - positional operations walk from whichever end is nearer;
 *   - dlist_foreach_reverse() visits the items back to front.
 */
#ifndef DLIST_H
#define DLIST_H

#include <stdbool.h>
#include <stddef.h>

/* Opaque list type. Its definition and the node type are private to dlist.c. */
typedef struct DList DList;

/* Result of an operation that can fail. */
typedef enum {
    DLIST_OK = 0,              /* success */
    DLIST_ERR_NULL,            /* a required pointer argument was NULL */
    DLIST_ERR_EMPTY,           /* front, back or pop on an empty list */
    DLIST_ERR_INDEX,           /* index out of range */
    DLIST_ERR_NOT_FOUND,       /* dlist_find found no matching item */
    DLIST_ERR_NOMEM,           /* memory allocation failed */
    DLIST_ERR_NOT_IMPLEMENTED  /* returned only by unfinished stubs */
} DListStatus;

/*
 * Compares two items. Returns 0 when they are equal (any other value
 * otherwise; only equality is used).
 */
typedef int (*DListCompare)(const void *a, const void *b);

/*
 * Called once per item by dlist_foreach() (front to back) or
 * dlist_foreach_reverse() (back to front). ctx is the pointer passed to
 * that function, for the caller's own state.
 */
typedef void (*DListVisit)(void *item, void *ctx);

/* ---- lifecycle ---------------------------------------------------------- */

/*
 * Creates an empty list.
 *
 * Returns: a new list, or NULL if memory allocation fails.
 *          The caller must release it with dlist_destroy().
 * Post:    dlist_size(result) == 0.
 * Cost:    O(1).
 */
DList *dlist_create(void);

/*
 * Destroys a list and frees every node. The items are not freed.
 *
 * Pre:     l is NULL or was returned by dlist_create() and not yet
 *          destroyed. Passing NULL does nothing.
 * Post:    l must not be used again.
 * Cost:    O(n).
 */
void dlist_destroy(DList *l);

/* ---- adding ------------------------------------------------------------- */

/*
 * Inserts item at the front (it becomes index 0).
 *
 * Returns: DLIST_OK, DLIST_ERR_NULL if l is NULL, or DLIST_ERR_NOMEM (the
 *          list is then unchanged).
 * Cost:    O(1).
 */
DListStatus dlist_push_front(DList *l, void *item);

/*
 * Appends item at the back (it becomes index size - 1).
 *
 * Returns: DLIST_OK, DLIST_ERR_NULL if l is NULL, or DLIST_ERR_NOMEM (the
 *          list is then unchanged).
 * Cost:    O(1).
 */
DListStatus dlist_push_back(DList *l, void *item);

/*
 * Inserts item so that it ends up at position index. Items from index on
 * move back by one. index == size appends.
 *
 * Returns: DLIST_OK, DLIST_ERR_NULL if l is NULL, DLIST_ERR_INDEX if
 *          index > size, or DLIST_ERR_NOMEM. On failure the list is
 *          unchanged.
 * Cost:    O(min(index, size - index)); O(1) at the front or the back.
 */
DListStatus dlist_insert(DList *l, size_t index, void *item);

/* ---- removing ----------------------------------------------------------- */

/*
 * Removes the front item and stores it in *out.
 *
 * Returns: DLIST_OK, DLIST_ERR_NULL if l or out is NULL, or DLIST_ERR_EMPTY.
 *          On failure *out is left unchanged.
 * Cost:    O(1).
 */
DListStatus dlist_pop_front(DList *l, void **out);

/*
 * Removes the back item and stores it in *out.
 *
 * Returns: as dlist_pop_front().
 * Cost:    O(1): the tail's prev link gives the new tail directly.
 */
DListStatus dlist_pop_back(DList *l, void **out);

/*
 * Removes the item at position index and stores it in *out. Items after
 * index move forward by one.
 *
 * Returns: DLIST_OK, DLIST_ERR_NULL if l or out is NULL, or DLIST_ERR_INDEX
 *          if index >= size. On failure *out and the list are unchanged.
 * Cost:    O(min(index, size - index)).
 */
DListStatus dlist_remove(DList *l, size_t index, void **out);

/*
 * Removes every item. The items are not freed. The list stays usable.
 * Passing NULL does nothing.
 *
 * Post:    dlist_size(l) == 0.
 * Cost:    O(n).
 */
void dlist_clear(DList *l);

/* ---- reading and replacing ---------------------------------------------- */

/*
 * Stores the front item in *out, without removing it.
 *
 * Returns: DLIST_OK, DLIST_ERR_NULL if l or out is NULL, or DLIST_ERR_EMPTY.
 *          On failure *out is left unchanged.
 * Cost:    O(1).
 */
DListStatus dlist_front(const DList *l, void **out);

/*
 * Stores the back item in *out, without removing it.
 *
 * Returns: as dlist_front().
 * Cost:    O(1).
 */
DListStatus dlist_back(const DList *l, void **out);

/*
 * Stores the item at position index in *out.
 *
 * Returns: DLIST_OK, DLIST_ERR_NULL if l or out is NULL, or DLIST_ERR_INDEX
 *          if index >= size. On failure *out is left unchanged.
 * Cost:    O(min(index, size - index)).
 */
DListStatus dlist_get(const DList *l, size_t index, void **out);

/*
 * Replaces the item at position index with item. The old item is not freed.
 *
 * Returns: DLIST_OK, DLIST_ERR_NULL if l is NULL, or DLIST_ERR_INDEX if
 *          index >= size (the list is then unchanged).
 * Cost:    O(min(index, size - index)).
 */
DListStatus dlist_set(DList *l, size_t index, void *item);

/* ---- searching and traversal -------------------------------------------- */

/*
 * Finds the first item, from the front, that equals key, and stores its
 * position in *index. If cmp is NULL, items are compared by pointer
 * identity; otherwise cmp(item, key) == 0 means equal.
 *
 * Returns: DLIST_OK, DLIST_ERR_NULL if l or index is NULL, or
 *          DLIST_ERR_NOT_FOUND. On failure *index is left unchanged.
 * Cost:    O(n).
 */
DListStatus dlist_find(const DList *l, const void *key, DListCompare cmp,
                       size_t *index);

/*
 * Calls visit(item, ctx) for every item, front to back. visit must not
 * add to or remove from the list.
 *
 * Returns: DLIST_OK, or DLIST_ERR_NULL if l or visit is NULL.
 * Cost:    O(n).
 */
DListStatus dlist_foreach(const DList *l, DListVisit visit, void *ctx);

/*
 * Calls visit(item, ctx) for every item, back to front. visit must not
 * add to or remove from the list.
 *
 * Returns: DLIST_OK, or DLIST_ERR_NULL if l or visit is NULL.
 * Cost:    O(n).
 */
DListStatus dlist_foreach_reverse(const DList *l, DListVisit visit, void *ctx);

/*
 * Reverses the order of the items in place, without allocating.
 * Passing NULL does nothing.
 *
 * Cost:    O(n): swap each node's next and prev, then swap head and tail.
 */
void dlist_reverse(DList *l);

/* ---- size --------------------------------------------------------------- */

/*
 * Returns the number of items, or 0 if l is NULL.
 * Cost:    O(1).
 */
size_t dlist_size(const DList *l);

/*
 * Returns true if the list holds no items. A NULL list counts as empty.
 * Cost:    O(1).
 */
bool dlist_is_empty(const DList *l);

#endif /* DLIST_H */
