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

typedef struct Node {
    void *item;
    struct Node *next;
} Node;

struct SList {
    Node *head;
    Node *tail;
    size_t count;
};



/* ---- lifecycle ---------------------------------------------------------- */

SList *slist_create(void) {
    SList *list = malloc(sizeof *list);

    if (list == NULL) {
        return NULL;
    }

    list->head = NULL;
    list->tail = NULL;
    list->count = 0;

    return list;
}

void slist_destroy(SList *l) {

    if (l == NULL) {
        return;
    }

    Node *current = l->head;
    Node *next = NULL;
    for (size_t i = 0; i < l->count; i++) {
        next = current->next;
        free(current);
        current = next;
    }
    free(l);
}

/* ---- adding ------------------------------------------------------------- */

SListStatus slist_push_front(SList *l, void *item) {
    if (l == NULL) {
        return SLIST_ERR_NULL;
    }

    Node *addition = malloc(sizeof(Node));

    if (addition == NULL) {
        return SLIST_ERR_NOMEM;
    }

    addition->item = item;
    addition->next = l->head;
    l->head = addition;
    l->count++;
    if (l->tail == NULL) {
        l->tail = addition;
    }
    return SLIST_OK;
}

SListStatus slist_push_back(SList *l, void *item)
{
    if (l == NULL) {
        return SLIST_ERR_NULL;
    }

    Node *addition = malloc(sizeof(Node));

    if (addition == NULL) {
        return SLIST_ERR_NOMEM;
    }

    addition->item = item;
    addition->next = NULL;

    if (l->tail == NULL) {
        l->head = addition;
    } 
    else {
        l->tail->next = addition;
    }

    l->count++;
    l->tail = addition;
    return SLIST_OK;
}

SListStatus slist_insert(SList *l, size_t index, void *item)
{
    if (l == NULL) {
        return SLIST_ERR_NULL;
    }

    if (index > l->count) {
        return SLIST_ERR_INDEX;
    }

    if (index == 0) {
        return slist_push_front(l, item);
    }

    if (index == l->count) {
        return slist_push_back(l, item);
    }

    Node *addition = malloc(sizeof(Node));

    if (addition == NULL) {
        return SLIST_ERR_NOMEM;
    }

    addition->item = item;

    Node* current = l->head;
    
    for (size_t i = 0; i < index - 1; i++) {
        current = current->next;
    }

    addition->next = current->next;
    current->next = addition;
    l->count++;

    return SLIST_OK;
}

/* ---- removing ----------------------------------------------------------- */

SListStatus slist_pop_front(SList *l, void **out)
{
    if (l == NULL || out == NULL) {
        return SLIST_ERR_NULL;
    }

    if (l->count == 0) {
        return SLIST_ERR_EMPTY;
    }

    *out = l->head->item;
    Node *temp = l->head;
    l->head = l->head->next;
    free(temp);
    l->count--;

    if (l->head == NULL) {
        l->tail = NULL;
    }

    return SLIST_OK;
}

SListStatus slist_pop_back(SList *l, void **out)
{
    if (l == NULL || out == NULL) {
        return SLIST_ERR_NULL;
    }

    if (l->count == 0) {
        return SLIST_ERR_EMPTY;
    }

    if (l->count == 1) {
        return slist_pop_front(l, out);
    }

    Node *current = l->head;
    while (current->next != l->tail) {
        current = current->next;
    }
    *out = l->tail->item;
    free(l->tail);
    l->tail = current;
    l->tail->next = NULL;
    l->count--;
    return SLIST_OK;
}

SListStatus slist_remove(SList *l, size_t index, void **out)
{
    if (l == NULL || out == NULL) {
        return SLIST_ERR_NULL;
    }

    if (index >= l->count) {
        return SLIST_ERR_INDEX;
    }

    if (l->count == 0) {
        return SLIST_ERR_EMPTY;
    }

    if (index == 0) {
        return slist_pop_front(l, out);
    }

    if (index == l->count - 1) {
        return slist_pop_back(l, out);
    }

    Node *current = l->head;
    for (size_t i = 0; i < index - 1; i++) {
        current = current->next;
    }
    *out = current->next->item;
    Node *temp = current->next;
    current->next = current->next->next;
    free(temp);
    l->count--;
    return SLIST_OK;
}

void slist_clear(SList *l)
{
    if (l == NULL) {
        return;
    }

    Node *current = l->head;
    Node *next = NULL;
    for (size_t i = 0; i < l->count; i++) {
        next = current->next;
        free(current);
        current = next;
    }

    l->head = NULL;
    l->tail = NULL;
    l->count = 0;
}

/* ---- reading and replacing ---------------------------------------------- */

SListStatus slist_front(const SList *l, void **out)
{
    if (l == NULL || out == NULL) {
        return SLIST_ERR_NULL;
    }

    if (l->count == 0) {
        return SLIST_ERR_EMPTY;
    }
    
    *out = l->head->item;
    return SLIST_OK;
}

SListStatus slist_back(const SList *l, void **out)
{
    if (l == NULL || out == NULL) {
        return SLIST_ERR_NULL;
    }

    if (l->count == 0) {
        return SLIST_ERR_EMPTY;
    }
    
    *out = l->tail->item;
    return SLIST_OK;
}

SListStatus slist_get(const SList *l, size_t index, void **out)
{
    if (l == NULL || out == NULL) {
        return SLIST_ERR_NULL;
    }

    if (index >= l->count) {
        return SLIST_ERR_INDEX;
    }

    if (index == 0) {
        return slist_front(l, out);
    }

    if (index == l->count - 1) {
        return slist_back(l, out);
    }

    Node *current = l->head;
    for (size_t i = 0; i < index; i++) {
        current = current->next;
    }
    *out = current->item;
    return SLIST_OK;
}

SListStatus slist_set(SList *l, size_t index, void *item)
{
    if (l == NULL) {
        return SLIST_ERR_NULL;
    }

    if (index >= l->count) {
        return SLIST_ERR_INDEX;
    }

    if (index == l->count - 1) {
        l->tail->item = item;
        return SLIST_OK;
    }

    Node *current = l->head;
    for (size_t i = 0; i < index; i++) {
        current = current->next;
    }
    current->item = item;
    return SLIST_OK;
}

/* ---- searching and traversal -------------------------------------------- */

SListStatus slist_find(const SList *l, const void *key, SListCompare cmp,
                       size_t *index)
{
    if (l == NULL || index == NULL) {
        return SLIST_ERR_NULL;
    }

    Node *current = l->head;
    for (size_t i = 0; i < l->count; i++) {
        if ((cmp == NULL && current->item == key) || (cmp != NULL && cmp(current->item, key) == 0)) {
            *index = i;
            return SLIST_OK;
        }
        current = current->next;
    }

    return SLIST_ERR_NOT_FOUND;
    
}

SListStatus slist_foreach(const SList *l, SListVisit visit, void *ctx)
{
    if (l == NULL || visit == NULL) {
        return SLIST_ERR_NULL;
    }

    Node *current = l->head;
    for (size_t i = 0; i < l->count; i++) {
        visit(current->item, ctx);
        current = current->next;
    }

    return SLIST_OK;
}

void slist_reverse(SList *l)
{
    if (l == NULL || l->count <= 1) {
        return;
    }

    Node *prev = NULL;
    Node *current = l->head;
    Node *next = NULL;
    Node *temp = l->tail; 

    l->tail = l->head;
    l->head = temp; 

    while (current != NULL) {
        next = current->next; 
        current->next = prev;
        prev = current;       
        current = next;       
    }
}

/* ---- size --------------------------------------------------------------- */

size_t slist_size(const SList *l)
{
    if (l == NULL) {
        return 0;
    }
    return l->count;
}

bool slist_is_empty(const SList *l)
{
    if (l == NULL) {
        return true;
    }

    return (l->count == 0);
}
