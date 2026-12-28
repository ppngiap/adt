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
typedef struct Node {
    void *item;
    struct Node *prev;
    struct Node *next;
} Node;
 
struct DList {
    Node  *head;  
    Node  *tail;   
    size_t size; 
};

/* ---- lifecycle ---------------------------------------------------------- */

DList *dlist_create(void)
{
    DList *l = malloc(sizeof *l);
    if (l == NULL)
        return NULL;

    l->head = NULL;
    l->tail = NULL;
    l->size = 0;
    return l;
}

void dlist_destroy(DList *l)
{
    dlist_clear(l); 
    free(l);
}

/* ---- adding ------------------------------------------------------------- */

DListStatus dlist_push_front(DList *l, void *item)
{
    if (l == NULL)
        return DLIST_ERR_NULL;

    Node *n = malloc(sizeof *n);
    if (n == NULL)
        return DLIST_ERR_NOMEM;

    n->item = item;
    n->prev = NULL;
    n->next = l->head;

    if (l->head != NULL)
        l->head->prev = n;
    else
        l->tail = n;     
    l->head = n;

    l->size++;
    return DLIST_OK;
}

DListStatus dlist_push_back(DList *l, void *item)
{
    if (l == NULL)
        return DLIST_ERR_NULL;

    Node *n = malloc(sizeof *n);
    if (n == NULL)
        return DLIST_ERR_NOMEM;

    n->item = item;
    n->prev = l->tail;
    n->next = NULL;

    if (l->tail != NULL)
        l->tail->next = n;
    else
        l->head = n;       
    l->tail = n;

    l->size++;
    return DLIST_OK;
}

DListStatus dlist_insert(DList *l, size_t index, void *item)
{
    if (l == NULL)
        return DLIST_ERR_NULL;
    if (index > l->size)
        return DLIST_ERR_INDEX;

    if (index == 0)
        return dlist_push_front(l, item);
    if (index == l->size)
        return dlist_push_back(l, item);

    Node *n = malloc(sizeof *n);
    if (n == NULL)
        return DLIST_ERR_NOMEM;

    Node *next;
    if (index < l->size / 2) {
        next = l->head;
        for (size_t i = 0; i < index; i++)
            next = next->next;
    } else {
        next = l->tail;
        for (size_t i = l->size - 1; i > index; i--)
            next = next->prev;
    }

    n->item = item;
    n->prev = next->prev;
    n->next = next;
    next->prev->next = n;  
    next->prev = n;

    l->size++;
    return DLIST_OK;
}

/* ---- removing ----------------------------------------------------------- */

DListStatus dlist_pop_front(DList *l, void **out)
{
    if (l == NULL || out == NULL)
        return DLIST_ERR_NULL;
    if (l->size == 0)
        return DLIST_ERR_EMPTY;

    Node *n = l->head;
    *out = n->item;

    l->head = n->next;
    if (l->head != NULL)
        l->head->prev = NULL;
    else
        l->tail = NULL;    

    free(n);
    l->size--;
    return DLIST_OK;
}

DListStatus dlist_pop_back(DList *l, void **out)
{
    if (l == NULL || out == NULL)
        return DLIST_ERR_NULL;
    if (l->size == 0)
        return DLIST_ERR_EMPTY;

    Node *n = l->tail;
    *out = n->item;

    l->tail = n->prev;
    if (l->tail != NULL)
        l->tail->next = NULL;
    else
        l->head = NULL;   

    free(n);
    l->size--;
    return DLIST_OK;
}

DListStatus dlist_remove(DList *l, size_t index, void **out)
{
    if (l == NULL || out == NULL)
        return DLIST_ERR_NULL;
    if (index >= l->size)
        return DLIST_ERR_INDEX;

    if (index == 0)
        return dlist_pop_front(l, out);
    if (index == l->size - 1)
        return dlist_pop_back(l, out);

    Node *n;
    if (index < l->size / 2) {
        n = l->head;
        for (size_t i = 0; i < index; i++)
            n = n->next;
    } else {
        n = l->tail;
        for (size_t i = l->size - 1; i > index; i--)
            n = n->prev;
    }

    *out = n->item;
    n->prev->next = n->next;
    n->next->prev = n->prev;

    free(n);
    l->size--;
    return DLIST_OK;
}

void dlist_clear(DList *l)
{
    if (l == NULL)
        return;

    Node *n = l->head;
    while (n != NULL) {
        Node *next = n->next;   /* read before n is freed */
        free(n);
        n = next;
    }
    l->head = NULL;
    l->tail = NULL;
    l->size = 0;
}

/* ---- reading and replacing ---------------------------------------------- */

DListStatus dlist_front(const DList *l, void **out)
{
    if (l == NULL || out == NULL)
        return DLIST_ERR_NULL;
    if (l->size == 0)
        return DLIST_ERR_EMPTY;

    *out = l->head->item;
    return DLIST_OK;
}

DListStatus dlist_back(const DList *l, void **out)
{
    if (l == NULL || out == NULL)
        return DLIST_ERR_NULL;
    if (l->size == 0)
        return DLIST_ERR_EMPTY;

    *out = l->tail->item;
    return DLIST_OK;
}

DListStatus dlist_get(const DList *l, size_t index, void **out)
{
    if (l == NULL || out == NULL)
        return DLIST_ERR_NULL;
    if (index >= l->size)
        return DLIST_ERR_INDEX;

    Node *n;
    if (index < l->size / 2) {
        n = l->head;
        for (size_t i = 0; i < index; i++)
            n = n->next;
    } else {
        n = l->tail;
        for (size_t i = l->size - 1; i > index; i--)
            n = n->prev;
    }

    *out = n->item;
    return DLIST_OK;
}

DListStatus dlist_set(DList *l, size_t index, void *item)
{
    if (l == NULL)
        return DLIST_ERR_NULL;
    if (index >= l->size)
        return DLIST_ERR_INDEX;

    Node *n;
    if (index < l->size / 2) {
        n = l->head;
        for (size_t i = 0; i < index; i++)
            n = n->next;
    } else {
        n = l->tail;
        for (size_t i = l->size - 1; i > index; i--)
            n = n->prev;
    }

    n->item = item;
    return DLIST_OK;
}

/* ---- searching and traversal -------------------------------------------- */

DListStatus dlist_find(const DList *l, const void *key, DListCompare cmp,
                       size_t *index)
{
    if (l == NULL || index == NULL)
        return DLIST_ERR_NULL;

    size_t i = 0;
    for (const Node *n = l->head; n != NULL; n = n->next, i++) {
        bool equal = (cmp != NULL) ? cmp(n->item, key) == 0 : n->item == key;
        if (equal) {
            *index = i;
            return DLIST_OK;
        }
    }
    return DLIST_ERR_NOT_FOUND;
}

DListStatus dlist_foreach(const DList *l, DListVisit visit, void *ctx)
{
    if (l == NULL || visit == NULL)
        return DLIST_ERR_NULL;

    for (const Node *n = l->head; n != NULL; n = n->next)
        visit(n->item, ctx);
    return DLIST_OK;
}

DListStatus dlist_foreach_reverse(const DList *l, DListVisit visit, void *ctx)
{
    if (l == NULL || visit == NULL)
        return DLIST_ERR_NULL;

    for (const Node *n = l->tail; n != NULL; n = n->prev)
        visit(n->item, ctx);
    return DLIST_OK;
}

void dlist_reverse(DList *l)
{
    if (l == NULL)
        return;

    Node *n = l->head;
    while (n != NULL) {
        Node *next = n->next;   /* the original next, before the swap */
        n->next = n->prev;
        n->prev = next;
        n = next;
    }

    Node *old_head = l->head;
    l->head = l->tail;
    l->tail = old_head;
}

/* ---- size --------------------------------------------------------------- */

size_t dlist_size(const DList *l)
{
    if (l == NULL) 
        return 0;
    else
        return l->size;
}

bool dlist_is_empty(const DList *l)
{
    return (dlist_size(l) == 0);
}
