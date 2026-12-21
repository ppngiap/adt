/*
 * heap.h - Heap ADT: a binary heap, min or max.
 *
 * A collection that always knows its top item: the smallest (a min-heap)
 * or the largest (a max-heap), chosen at creation. Items are compared with
 * an ordinary compare function, smallest first; the heap kind decides
 * which end is on top, so the same function serves both kinds.
 *
 * Compared with the priority queue (pqueue.h), which is usually built on
 * a heap, this ADT offers the operations that depend on it being a heap:
 * replacing the top in one step (heap_replace, heap_pushpop), merging two
 * heaps (heap_merge), and sorting an array with a heap (heap_sort).
 *
 * Items with equal order come out in an unspecified order.
 *
 * Items are generic pointers (void *). The heap stores the pointers only:
 * it never copies or frees the items, and reads them only through the
 * compare function. The caller owns the items, must keep them valid, and
 * must not change how they compare while they are in the heap.
 *
 * The representation is hidden: callers get an opaque Heap * and use only
 * the functions below. The heap has no fixed capacity.
 */
#ifndef HEAP_H
#define HEAP_H

#include <stdbool.h>
#include <stddef.h>

/* Opaque heap type. Its definition is private to heap.c. */
typedef struct Heap Heap;

/* Which item is on top. */
typedef enum {
    HEAP_MIN,  /* the smallest item by the compare function */
    HEAP_MAX   /* the largest item by the compare function */
} HeapKind;

/* Result of an operation that can fail. */
typedef enum {
    HEAP_OK = 0,              /* success */
    HEAP_ERR_NULL,            /* a required pointer argument was NULL */
    HEAP_ERR_EMPTY,           /* pop, peek or replace on an empty heap */
    HEAP_ERR_MISMATCH,        /* merge of heaps with different kinds or
                                 compare functions */
    HEAP_ERR_SAME,            /* merge of a heap with itself */
    HEAP_ERR_NOMEM,           /* memory allocation failed */
    HEAP_ERR_NOT_IMPLEMENTED  /* returned only by unfinished stubs */
} HeapStatus;

/*
 * Orders two items. Returns a negative value if a is smaller than b, 0 if
 * they are equal, and a positive value if a is larger. It must be a
 * consistent total order.
 */
typedef int (*HeapCompare)(const void *a, const void *b);

/* ---- lifecycle ---------------------------------------------------------- */

/*
 * Creates an empty heap of the given kind, ordered by cmp.
 *
 * Returns: a new heap, or NULL if kind is not HEAP_MIN or HEAP_MAX, cmp is
 *          NULL, or memory allocation fails. The caller must release it
 *          with heap_destroy().
 * Post:    heap_size(result) == 0.
 * Cost:    O(1).
 */
Heap *heap_create(HeapKind kind, HeapCompare cmp);

/*
 * Creates a heap of the given kind, ordered by cmp, holding items[0..n-1].
 * The array of pointers is copied: the caller may change or free it
 * afterwards. items may be NULL when n is 0.
 *
 * Returns: a new heap, or NULL if kind or cmp is invalid (as for
 *          heap_create), items is NULL with n > 0, or memory allocation
 *          fails.
 * Cost:    O(n), by heapifying bottom-up.
 */
Heap *heap_from_array(HeapKind kind, HeapCompare cmp, void *const items[],
                      size_t n);

/*
 * Destroys a heap and frees the memory the heap itself uses. The items
 * are not freed. Passing NULL does nothing.
 *
 * Post:    h must not be used again.
 * Cost:    O(1).
 */
void heap_destroy(Heap *h);

/* ---- the usual heap operations ------------------------------------------ */

/*
 * Adds item.
 *
 * Returns: HEAP_OK, HEAP_ERR_NULL if h is NULL, or HEAP_ERR_NOMEM (the heap
 *          is then unchanged).
 * Cost:    O(log n) amortized.
 */
HeapStatus heap_push(Heap *h, void *item);

/*
 * Removes the top item and stores it in *out.
 *
 * Returns: HEAP_OK, HEAP_ERR_NULL if h or out is NULL, or HEAP_ERR_EMPTY.
 *          On failure *out is left unchanged.
 * Cost:    O(log n).
 */
HeapStatus heap_pop(Heap *h, void **out);

/*
 * Stores the top item in *out without removing it.
 *
 * Returns: HEAP_OK, HEAP_ERR_NULL if h or out is NULL, or HEAP_ERR_EMPTY.
 *          On failure *out is left unchanged.
 * Cost:    O(1).
 */
HeapStatus heap_peek(const Heap *h, void **out);

/* ---- heap-only operations ----------------------------------------------- */

/*
 * Removes the top item, storing it in *out, and adds item: a pop followed
 * by a push, in one sift instead of two. The item that comes out is the
 * old top, even if item would have been on top instead.
 *
 * Returns: HEAP_OK, HEAP_ERR_NULL if h or out is NULL, or HEAP_ERR_EMPTY
 *          (the heap and *out are then unchanged, and item is not added).
 * Post:    on success, the size is unchanged.
 * Cost:    O(log n), and no allocation.
 */
HeapStatus heap_replace(Heap *h, void *item, void **out);

/*
 * Adds item and then removes the top item, storing it in *out: a push
 * followed by a pop, in one sift instead of two. If item would itself be
 * on top (or the heap is empty), item comes straight back out and the heap
 * is not changed. If item ties with the top, either may come out.
 *
 * Returns: HEAP_OK, or HEAP_ERR_NULL if h or out is NULL.
 * Post:    the size is unchanged.
 * Cost:    O(log n), O(1) when item comes straight back; no allocation.
 */
HeapStatus heap_pushpop(Heap *h, void *item, void **out);

/*
 * Moves every item of other into h. Afterwards other is empty, and still
 * usable. Both heaps must be of the same kind and use the same compare
 * function.
 *
 * Returns: HEAP_OK, HEAP_ERR_NULL if h or other is NULL,
 *          HEAP_ERR_MISMATCH if the kinds or compare functions differ,
 *          HEAP_ERR_SAME if h and other are the same heap, or
 *          HEAP_ERR_NOMEM. On failure both heaps are unchanged.
 * Cost:    O(n + m) by appending and heapifying again, where n and m are
 *          the two sizes.
 */
HeapStatus heap_merge(Heap *h, Heap *other);

/*
 * Removes every item. The items are not freed. The heap stays usable.
 * Passing NULL does nothing.
 * Cost:    O(1).
 */
void heap_clear(Heap *h);

/* ---- size --------------------------------------------------------------- */

/*
 * Returns the number of items, or 0 if h is NULL.
 * Cost:    O(1).
 */
size_t heap_size(const Heap *h);

/*
 * Returns true if the heap holds no items. A NULL heap counts as empty.
 * Cost:    O(1).
 */
bool heap_is_empty(const Heap *h);

/* ---- heap sort ---------------------------------------------------------- */

/*
 * Sorts items[0..n-1] in place into ascending order by cmp (smallest
 * first), using a heap built inside the array itself. Not stable: equal
 * items may change their relative order. items may be NULL when n is 0.
 *
 * Returns: HEAP_OK, or HEAP_ERR_NULL if cmp is NULL or items is NULL with
 *          n > 0 (the array is then unchanged).
 * Cost:    O(n log n) in every case, and no allocation.
 */
HeapStatus heap_sort(void *items[], size_t n, HeapCompare cmp);

#endif /* HEAP_H */
