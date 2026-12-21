/*
 * bst.h - Bst ADT: a binary search tree.
 *
 * A set of items kept in sorted order by a compare function given at
 * creation. For every node, the items in its left subtree order before it
 * and the items in its right subtree order after it. Each item is stored at
 * most once: inserting an item equal to one already in the tree fails.
 *
 * Items are generic pointers (void *). The tree stores the pointers only:
 * it never copies or frees the items, and reads them only through the
 * compare function. The caller owns the items and must keep them valid,
 * and must not change how they compare, while they are in the tree.
 *
 * The representation is hidden: callers get an opaque Bst * from
 * bst_create() and never see a node.
 *
 * This is a plain BST, not a self-balancing one. Its height depends on the
 * order of insertion: about log2(n) for random order, but n for items
 * inserted in sorted order, where the tree degenerates into a list. Costs
 * below are given in terms of the height h.
 */
#ifndef BST_H
#define BST_H

#include <stdbool.h>
#include <stddef.h>

/* Opaque tree type. Its definition and the node type are private to bst.c. */
typedef struct Bst Bst;

/* Result of an operation that can fail. */
typedef enum {
    BST_OK = 0,              /* success */
    BST_ERR_NULL,            /* a required pointer argument was NULL */
    BST_ERR_EMPTY,           /* min or max on an empty tree */
    BST_ERR_NOT_FOUND,       /* no item equal to the key */
    BST_ERR_DUPLICATE,       /* insert of an item equal to one in the tree */
    BST_ERR_NOMEM,           /* memory allocation failed */
    BST_ERR_NOT_IMPLEMENTED  /* returned only by unfinished stubs */
} BstStatus;

/*
 * Orders two items. Returns a negative value if a orders before b, 0 if
 * they are equal, and a positive value if a orders after b. It must be a
 * consistent total order. Searches call it as cmp(key, item).
 */
typedef int (*BstCompare)(const void *a, const void *b);

/*
 * Called once per item by the traversal functions. ctx is the pointer
 * passed to the traversal, for the caller's own state.
 */
typedef void (*BstVisit)(void *item, void *ctx);

/* ---- lifecycle ---------------------------------------------------------- */

/*
 * Creates an empty tree that orders its items with cmp.
 *
 * Returns: a new tree, or NULL if cmp is NULL or memory allocation fails.
 *          The caller must release it with bst_destroy().
 * Post:    bst_size(result) == 0.
 * Cost:    O(1).
 */
Bst *bst_create(BstCompare cmp);

/*
 * Destroys a tree and frees every node. The items are not freed.
 *
 * Pre:     t is NULL or was returned by bst_create() and not yet destroyed.
 *          Passing NULL does nothing.
 * Post:    t must not be used again.
 * Cost:    O(n).
 */
void bst_destroy(Bst *t);

/* ---- updating ----------------------------------------------------------- */

/*
 * Inserts item as a new leaf, at the place a search for it ends.
 *
 * Returns: BST_OK, BST_ERR_NULL if t is NULL, BST_ERR_DUPLICATE if an equal
 *          item is already in the tree, or BST_ERR_NOMEM. On failure the
 *          tree is unchanged.
 * Cost:    O(h).
 */
BstStatus bst_insert(Bst *t, void *item);

/*
 * Removes the item equal to key and stores the removed item (the pointer
 * that was inserted, not key) in *out.
 *
 * A node with no children is removed. A node with one child is replaced by
 * that child. A node with two children takes the item of its in-order
 * successor (the smallest item in its right subtree), and the successor's
 * node is removed instead.
 *
 * Returns: BST_OK, BST_ERR_NULL if t or out is NULL, or BST_ERR_NOT_FOUND.
 *          On failure *out and the tree are unchanged.
 * Cost:    O(h).
 */
BstStatus bst_remove(Bst *t, const void *key, void **out);

/*
 * Removes every item. The items are not freed. The tree stays usable.
 * Passing NULL does nothing.
 *
 * Post:    bst_size(t) == 0.
 * Cost:    O(n).
 */
void bst_clear(Bst *t);

/* ---- searching ---------------------------------------------------------- */

/*
 * Finds the item equal to key and stores it (the pointer that was
 * inserted) in *out. key may be a different object that compares equal,
 * such as a struct with only its key field filled in.
 *
 * Returns: BST_OK, BST_ERR_NULL if t or out is NULL, or BST_ERR_NOT_FOUND.
 *          On failure *out is left unchanged.
 * Cost:    O(h).
 */
BstStatus bst_find(const Bst *t, const void *key, void **out);

/*
 * Returns true if an item equal to key is in the tree. A NULL tree
 * contains nothing.
 * Cost:    O(h).
 */
bool bst_contains(const Bst *t, const void *key);

/*
 * Stores the smallest item in *out.
 *
 * Returns: BST_OK, BST_ERR_NULL if t or out is NULL, or BST_ERR_EMPTY.
 *          On failure *out is left unchanged.
 * Cost:    O(h): follow left links from the root.
 */
BstStatus bst_min(const Bst *t, void **out);

/*
 * Stores the largest item in *out.
 *
 * Returns: as bst_min().
 * Cost:    O(h): follow right links from the root.
 */
BstStatus bst_max(const Bst *t, void **out);

/* ---- traversal ---------------------------------------------------------- */
/*
 * Each traversal calls visit(item, ctx) once for every item. visit must
 * not change the tree.
 *
 * Returns: BST_OK, or BST_ERR_NULL if t or visit is NULL.
 * Cost:    O(n).
 */

/* Left subtree, node, right subtree: visits the items in sorted order. */
BstStatus bst_inorder(const Bst *t, BstVisit visit, void *ctx);

/* Node, left subtree, right subtree: the root first. */
BstStatus bst_preorder(const Bst *t, BstVisit visit, void *ctx);

/* Left subtree, right subtree, node: the root last. */
BstStatus bst_postorder(const Bst *t, BstVisit visit, void *ctx);

/*
 * Level by level from the root, each level left to right (breadth first).
 * Needs a queue of nodes, so it can also return BST_ERR_NOMEM, in which
 * case visit may already have been called for some items.
 */
BstStatus bst_levelorder(const Bst *t, BstVisit visit, void *ctx);

/* ---- size and shape ----------------------------------------------------- */

/*
 * Returns the number of items, or 0 if t is NULL.
 * Cost:    O(1).
 */
size_t bst_size(const Bst *t);

/*
 * Returns true if the tree holds no items. A NULL tree counts as empty.
 * Cost:    O(1).
 */
bool bst_is_empty(const Bst *t);

/*
 * Returns the height: the number of nodes on the longest path from the
 * root down to a leaf. An empty (or NULL) tree has height 0, a single node
 * height 1.
 * Cost:    O(n).
 */
size_t bst_height(const Bst *t);

#endif /* BST_H */
