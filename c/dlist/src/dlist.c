/*
 * dlist.c - DList ADT implementation (STUB).
 *
 * Every function below compiles but does no real work, so the test harness
 * builds and then fails. Replace each stub body with a real implementation
 * until `make test` passes.
 *
 * Define the node and list types here. A common choice:
 *
 *     typedef struct Node {
 *         void        *item;
 *         struct Node *prev;
 *         struct Node *next;
 *     } Node;
 *
 *     struct DList {
 *         Node  *head;   first node, or NULL when empty
 *         Node  *tail;   last node, so push_back, back and pop_back are O(1)
 *         size_t size;   so size is O(1)
 *     };
 *
 * Invariants to keep after every operation:
 *   - size == 0  <=>  head == NULL  <=>  tail == NULL
 *   - head->prev == NULL and tail->next == NULL
 *   - for every node n: n->next == NULL or n->next->prev == n
 *   - following next from head reaches tail after size - 1 steps, and
 *     following prev from tail reaches head the same way
 *
 * Every insert or remove changes up to four links; draw the nodes before
 * and after on paper, and update each link.
 *
 * Positional operations (get, set, insert, remove) can walk from the head
 * when index < size / 2 and from the tail otherwise.
 *
 * (A sentinel node, a dummy node whose next is the head and whose prev is
 * the tail, removes most of the special cases for an empty list. It is a
 * good second implementation to try once the tests pass.)
 *
 * Callers never see these definitions, so you can change them without
 * changing dlist.h or the tests.
 */
#include "dlist.h"

#include <stdlib.h>

/* TODO: define Node and struct DList. */

/* ---- lifecycle ---------------------------------------------------------- */

DList *dlist_create(void)
{
    /* TODO */
    return NULL;
}

void dlist_destroy(DList *l)
{
    /* TODO: free every node, then the list (not the items). */
    (void)l;
}

/* ---- adding ------------------------------------------------------------- */

DListStatus dlist_push_front(DList *l, void *item)
{
    /* TODO */
    (void)l;
    (void)item;
    return DLIST_ERR_NOT_IMPLEMENTED;
}

DListStatus dlist_push_back(DList *l, void *item)
{
    /* TODO */
    (void)l;
    (void)item;
    return DLIST_ERR_NOT_IMPLEMENTED;
}

DListStatus dlist_insert(DList *l, size_t index, void *item)
{
    /* TODO */
    (void)l;
    (void)index;
    (void)item;
    return DLIST_ERR_NOT_IMPLEMENTED;
}

/* ---- removing ----------------------------------------------------------- */

DListStatus dlist_pop_front(DList *l, void **out)
{
    /* TODO */
    (void)l;
    (void)out;
    return DLIST_ERR_NOT_IMPLEMENTED;
}

DListStatus dlist_pop_back(DList *l, void **out)
{
    /* TODO */
    (void)l;
    (void)out;
    return DLIST_ERR_NOT_IMPLEMENTED;
}

DListStatus dlist_remove(DList *l, size_t index, void **out)
{
    /* TODO */
    (void)l;
    (void)index;
    (void)out;
    return DLIST_ERR_NOT_IMPLEMENTED;
}

void dlist_clear(DList *l)
{
    /* TODO */
    (void)l;
}

/* ---- reading and replacing ---------------------------------------------- */

DListStatus dlist_front(const DList *l, void **out)
{
    /* TODO */
    (void)l;
    (void)out;
    return DLIST_ERR_NOT_IMPLEMENTED;
}

DListStatus dlist_back(const DList *l, void **out)
{
    /* TODO */
    (void)l;
    (void)out;
    return DLIST_ERR_NOT_IMPLEMENTED;
}

DListStatus dlist_get(const DList *l, size_t index, void **out)
{
    /* TODO */
    (void)l;
    (void)index;
    (void)out;
    return DLIST_ERR_NOT_IMPLEMENTED;
}

DListStatus dlist_set(DList *l, size_t index, void *item)
{
    /* TODO */
    (void)l;
    (void)index;
    (void)item;
    return DLIST_ERR_NOT_IMPLEMENTED;
}

/* ---- searching and traversal -------------------------------------------- */

DListStatus dlist_find(const DList *l, const void *key, DListCompare cmp,
                       size_t *index)
{
    /* TODO */
    (void)l;
    (void)key;
    (void)cmp;
    (void)index;
    return DLIST_ERR_NOT_IMPLEMENTED;
}

DListStatus dlist_foreach(const DList *l, DListVisit visit, void *ctx)
{
    /* TODO */
    (void)l;
    (void)visit;
    (void)ctx;
    return DLIST_ERR_NOT_IMPLEMENTED;
}

DListStatus dlist_foreach_reverse(const DList *l, DListVisit visit, void *ctx)
{
    /* TODO: walk the prev links from the tail. */
    (void)l;
    (void)visit;
    (void)ctx;
    return DLIST_ERR_NOT_IMPLEMENTED;
}

void dlist_reverse(DList *l)
{
    /* TODO: swap next and prev in every node, then swap head and tail. */
    (void)l;
}

/* ---- size --------------------------------------------------------------- */

size_t dlist_size(const DList *l)
{
    /* TODO */
    (void)l;
    return 0;
}

bool dlist_is_empty(const DList *l)
{
    /* TODO */
    (void)l;
    return false;
}
