/*
 * bst.c - Bst ADT implementation (STUB).
 *
 * Every function below compiles but does no real work, so the test harness
 * builds and then fails. Replace each stub body with a real implementation
 * until `make test` passes.
 *
 * Define the node and tree types here. A common choice:
 *
 *     typedef struct Node {
 *         void        *item;
 *         struct Node *left;    items that order before item
 *         struct Node *right;   items that order after item
 *     } Node;
 *
 *     struct Bst {
 *         Node      *root;   NULL when empty
 *         size_t     size;   so size is O(1)
 *         BstCompare cmp;    the order, given to bst_create()
 *     };
 *
 * Invariant to keep after every operation, for every node n:
 *   every item in n->left orders before n->item, and every item in
 *   n->right orders after it.
 *
 * Hints:
 *   - Most operations are short as recursive helpers on a Node *, e.g.
 *     static size_t height(const Node *n). Keep helpers static, so they
 *     stay private to this file.
 *   - Insert and remove change a parent's link. Passing a Node ** (the
 *     address of the link to change) avoids special-casing the root.
 *   - destroy and clear must free children before their parent
 *     (a postorder walk).
 *   - Level order needs a queue of Node *. Don't include another ADT for
 *     it (keep this ADT self-contained): an array of size nodes, used
 *     front to back, is enough, since each node is enqueued exactly once.
 *
 * Callers never see these definitions, so you can change them without
 * changing bst.h or the tests.
 */
#include "bst.h"

#include <stdlib.h>

/* TODO: define Node and struct Bst. */

/* ---- lifecycle ---------------------------------------------------------- */

Bst *bst_create(BstCompare cmp)
{
    /* TODO: return NULL if cmp is NULL. */
    (void)cmp;
    return NULL;
}

void bst_destroy(Bst *t)
{
    /* TODO: free every node (children first), then the tree. */
    (void)t;
}

/* ---- updating ----------------------------------------------------------- */

BstStatus bst_insert(Bst *t, void *item)
{
    /* TODO */
    (void)t;
    (void)item;
    return BST_ERR_NOT_IMPLEMENTED;
}

BstStatus bst_remove(Bst *t, const void *key, void **out)
{
    /* TODO: handle the three cases: no child, one child, two children. */
    (void)t;
    (void)key;
    (void)out;
    return BST_ERR_NOT_IMPLEMENTED;
}

void bst_clear(Bst *t)
{
    /* TODO */
    (void)t;
}

/* ---- searching ---------------------------------------------------------- */

BstStatus bst_find(const Bst *t, const void *key, void **out)
{
    /* TODO */
    (void)t;
    (void)key;
    (void)out;
    return BST_ERR_NOT_IMPLEMENTED;
}

bool bst_contains(const Bst *t, const void *key)
{
    /* TODO */
    (void)t;
    (void)key;
    return false;
}

BstStatus bst_min(const Bst *t, void **out)
{
    /* TODO */
    (void)t;
    (void)out;
    return BST_ERR_NOT_IMPLEMENTED;
}

BstStatus bst_max(const Bst *t, void **out)
{
    /* TODO */
    (void)t;
    (void)out;
    return BST_ERR_NOT_IMPLEMENTED;
}

/* ---- traversal ---------------------------------------------------------- */

BstStatus bst_inorder(const Bst *t, BstVisit visit, void *ctx)
{
    /* TODO */
    (void)t;
    (void)visit;
    (void)ctx;
    return BST_ERR_NOT_IMPLEMENTED;
}

BstStatus bst_preorder(const Bst *t, BstVisit visit, void *ctx)
{
    /* TODO */
    (void)t;
    (void)visit;
    (void)ctx;
    return BST_ERR_NOT_IMPLEMENTED;
}

BstStatus bst_postorder(const Bst *t, BstVisit visit, void *ctx)
{
    /* TODO */
    (void)t;
    (void)visit;
    (void)ctx;
    return BST_ERR_NOT_IMPLEMENTED;
}

BstStatus bst_levelorder(const Bst *t, BstVisit visit, void *ctx)
{
    /* TODO */
    (void)t;
    (void)visit;
    (void)ctx;
    return BST_ERR_NOT_IMPLEMENTED;
}

/* ---- size and shape ----------------------------------------------------- */

size_t bst_size(const Bst *t)
{
    /* TODO */
    (void)t;
    return 0;
}

bool bst_is_empty(const Bst *t)
{
    /* TODO */
    (void)t;
    return false;
}

size_t bst_height(const Bst *t)
{
    /* TODO */
    (void)t;
    return 0;
}
