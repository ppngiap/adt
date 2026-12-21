/*
 * heap.c - Heap ADT implementation (STUB).
 *
 * Every function below compiles but does no real work, so the test harness
 * builds and then fails. Replace each stub body with a real implementation
 * until `make test` passes.
 *
 * Representation: a binary heap in a dynamic array.
 *
 *     struct Heap {
 *         void      **data;      data[0] is the top
 *         size_t      size;
 *         size_t      capacity;
 *         HeapKind    kind;
 *         HeapCompare cmp;
 *     };
 *
 * For the node at index i:
 *     parent = (i - 1) / 2,   children = 2 * i + 1 and 2 * i + 2
 *
 * Heap property: no item belongs above its parent. "Belongs above" depends
 * on the kind, so put that in one place, for example:
 *
 *     static bool above(HeapKind kind, HeapCompare cmp,
 *                       const void *a, const void *b)
 *     {
 *         int c = cmp(a, b);
 *         return kind == HEAP_MIN ? c < 0 : c > 0;
 *     }
 *
 * Suggested structure: write sift_up, sift_down and heapify as static
 * helpers that work on a plain array (void **a, size_t n, kind, cmp), not
 * on a Heap. The Heap functions then call them on h->data, and heap_sort
 * calls the same helpers on the caller's array. One heap algorithm, used
 * twice.
 *
 *   heap_replace:  out = data[0]; data[0] = item; sift down from 0.
 *   heap_pushpop:  if the heap is empty, or data[0] is not above item,
 *                  item comes straight back. Otherwise out = data[0];
 *                  data[0] = item; sift down from 0.
 *   heap_merge:    check kind, cmp and h != other first; grow h to hold
 *                  both, append other's items, heapify the whole array
 *                  (O(n + m)); then empty other. Pushing other's items one
 *                  by one also works, at O(m log(n + m)).
 *   heap_sort:     heapify the array as a MAX-heap; then, for the end of
 *                  the array moving left, swap the top (the largest) into
 *                  the last place and sift down the rest. The sorted part
 *                  grows from the right.
 *
 * Callers never see this definition, so you can change it without changing
 * heap.h or the tests.
 */
#include "heap.h"

#include <stdlib.h>

/* TODO: define struct Heap. */

/* ---- lifecycle ---------------------------------------------------------- */

Heap *heap_create(HeapKind kind, HeapCompare cmp)
{
    /* TODO: return NULL if kind is not HEAP_MIN or HEAP_MAX, or cmp is NULL. */
    (void)kind;
    (void)cmp;
    return NULL;
}

Heap *heap_from_array(HeapKind kind, HeapCompare cmp, void *const items[],
                      size_t n)
{
    /* TODO: copy items[0..n-1], then heapify. */
    (void)kind;
    (void)cmp;
    (void)items;
    (void)n;
    return NULL;
}

void heap_destroy(Heap *h)
{
    /* TODO */
    (void)h;
}

/* ---- the usual heap operations ------------------------------------------ */

HeapStatus heap_push(Heap *h, void *item)
{
    /* TODO */
    (void)h;
    (void)item;
    return HEAP_ERR_NOT_IMPLEMENTED;
}

HeapStatus heap_pop(Heap *h, void **out)
{
    /* TODO */
    (void)h;
    (void)out;
    return HEAP_ERR_NOT_IMPLEMENTED;
}

HeapStatus heap_peek(const Heap *h, void **out)
{
    /* TODO */
    (void)h;
    (void)out;
    return HEAP_ERR_NOT_IMPLEMENTED;
}

/* ---- heap-only operations ----------------------------------------------- */

HeapStatus heap_replace(Heap *h, void *item, void **out)
{
    /* TODO */
    (void)h;
    (void)item;
    (void)out;
    return HEAP_ERR_NOT_IMPLEMENTED;
}

HeapStatus heap_pushpop(Heap *h, void *item, void **out)
{
    /* TODO */
    (void)h;
    (void)item;
    (void)out;
    return HEAP_ERR_NOT_IMPLEMENTED;
}

HeapStatus heap_merge(Heap *h, Heap *other)
{
    /* TODO */
    (void)h;
    (void)other;
    return HEAP_ERR_NOT_IMPLEMENTED;
}

void heap_clear(Heap *h)
{
    /* TODO */
    (void)h;
}

/* ---- size --------------------------------------------------------------- */

size_t heap_size(const Heap *h)
{
    /* TODO */
    (void)h;
    return 0;
}

bool heap_is_empty(const Heap *h)
{
    /* TODO */
    (void)h;
    return false;
}

/* ---- heap sort ---------------------------------------------------------- */

HeapStatus heap_sort(void *items[], size_t n, HeapCompare cmp)
{
    /* TODO */
    (void)items;
    (void)n;
    (void)cmp;
    return HEAP_ERR_NOT_IMPLEMENTED;
}
