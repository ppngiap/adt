/*
 * slist.c - SList ADT implementation (STUB).
 *
 * Every function below compiles but does no real work, so the test harness
 * builds and then fails. Replace each stub body with a real implementation
 * until `make test` passes.
 *
 * Define the node and list types here. A common choice:
 *
 *     typedef struct Node {
 *         void        *item;
 *         struct Node *next;
 *     } Node;
 *
 *     struct SList {
 *         Node  *head;   first node, or NULL when empty
 *         Node  *tail;   last node, so push_back and back are O(1)
 *         size_t size;   so size is O(1)
 *     };
 *
 * Invariants to keep after every operation:
 *   - size == 0  <=>  head == NULL  <=>  tail == NULL
 *   - tail->next == NULL
 *   - following next from head reaches tail after size - 1 steps
 *
 * Callers never see these definitions, so you can change them without
 * changing slist.h or the tests.
 */
#include "slist.h"

#include <stdlib.h>

/* TODO: define Node and struct SList. */

/* ---- lifecycle ---------------------------------------------------------- */

SList *slist_create(void)
{
    /* TODO */
    return NULL;
}

void slist_destroy(SList *l)
{
    /* TODO: free every node, then the list (not the items). */
    (void)l;
}

/* ---- adding ------------------------------------------------------------- */

SListStatus slist_push_front(SList *l, void *item)
{
    /* TODO */
    (void)l;
    (void)item;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

SListStatus slist_push_back(SList *l, void *item)
{
    /* TODO */
    (void)l;
    (void)item;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

SListStatus slist_insert(SList *l, size_t index, void *item)
{
    /* TODO */
    (void)l;
    (void)index;
    (void)item;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

/* ---- removing ----------------------------------------------------------- */

SListStatus slist_pop_front(SList *l, void **out)
{
    /* TODO */
    (void)l;
    (void)out;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

SListStatus slist_pop_back(SList *l, void **out)
{
    /* TODO */
    (void)l;
    (void)out;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

SListStatus slist_remove(SList *l, size_t index, void **out)
{
    /* TODO */
    (void)l;
    (void)index;
    (void)out;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

void slist_clear(SList *l)
{
    /* TODO */
    (void)l;
}

/* ---- reading and replacing ---------------------------------------------- */

SListStatus slist_front(const SList *l, void **out)
{
    /* TODO */
    (void)l;
    (void)out;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

SListStatus slist_back(const SList *l, void **out)
{
    /* TODO */
    (void)l;
    (void)out;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

SListStatus slist_get(const SList *l, size_t index, void **out)
{
    /* TODO */
    (void)l;
    (void)index;
    (void)out;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

SListStatus slist_set(SList *l, size_t index, void *item)
{
    /* TODO */
    (void)l;
    (void)index;
    (void)item;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

/* ---- searching and traversal -------------------------------------------- */

SListStatus slist_find(const SList *l, const void *key, SListCompare cmp,
                       size_t *index)
{
    /* TODO */
    (void)l;
    (void)key;
    (void)cmp;
    (void)index;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

SListStatus slist_foreach(const SList *l, SListVisit visit, void *ctx)
{
    /* TODO */
    (void)l;
    (void)visit;
    (void)ctx;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

void slist_reverse(SList *l)
{
    /* TODO: reverse the links in place; remember to update head and tail. */
    (void)l;
}

/* ---- size --------------------------------------------------------------- */

size_t slist_size(const SList *l)
{
    /* TODO */
    (void)l;
    return 0;
}

bool slist_is_empty(const SList *l)
{
    /* TODO */
    (void)l;
    return false;
}
