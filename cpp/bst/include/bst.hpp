// bst.hpp - interface of the Bst ADT (binary search tree, a sorted set).
//
// adt::Bst<T, Compare> holds distinct values of type T, ordered by Compare
// (std::less<T>, so smallest first, by default). Two values a and b are
// *equivalent* when neither cmp(a, b) nor cmp(b, a) holds; the tree never
// holds two equivalent values. Every value in a node's left subtree orders
// before the node's value, and every value in its right subtree after it.
//
// The tree is not self-balancing: its shape depends on the order of
// insertion. Inserting values in sorted order makes it a chain, and then
// height() == size() and every operation is O(n). The costs below are
// given in terms of h = height().
//
// Representation: hidden. The class holds only a pointer to an Impl struct
// that src/bst.cpp defines (the pimpl idiom), so the representation can
// change without changing this header or any caller.
//
// Element types: the member functions are defined in src/bst.cpp, which
// instantiates Bst<int>, Bst<std::string>, Bst<int, std::greater<int>> and
// Bst<int, IntOrder> explicitly. IntOrder, a std::function, lets a program
// pick the order at run time. To use another type, add a line for it at
// the end of that file.
//
// Errors: min() and max() throw std::out_of_range on an empty tree.
// Allocation failure throws std::bad_alloc. Every operation that throws
// leaves the tree unchanged (strong exception guarantee), unless T's own
// copy or move, or Compare, throws.
//
// Ownership: the tree owns copies of the values inserted and destroys them
// when they are removed or cleared, or when the tree is destroyed.
#ifndef ADT_BST_HPP
#define ADT_BST_HPP

#include <cstddef>
#include <functional>
#include <memory>

namespace adt {

// A comparator chosen at run time, e.g. Bst<int, IntOrder> by_last_digit(
//     [](const int &a, const int &b) { return a % 10 < b % 10; });
using IntOrder = std::function<bool(const int &, const int &)>;

template <typename T, typename Compare = std::less<T>>
class Bst {
public:
    // Creates an empty tree that orders values with cmp.
    // Post: empty(). Cost: O(1). Throws: std::bad_alloc.
    explicit Bst(Compare cmp = Compare());

    // Destroys every element. Cost: O(n).
    ~Bst();

    // Deep copy: the new tree holds copies of other's values, *in the same
    // shape* (the same preorder), with a copy of other's comparator, and is
    // independent of other.
    // Cost: O(n). Throws: std::bad_alloc, or whatever T's copy throws.
    Bst(const Bst &other);

    // Replaces this tree's values (and comparator) with copies of other's.
    // Post: *this equals other, in the same shape; other is unchanged.
    // Self-assignment is safe. Cost: O(n + m). Throws: as the copy
    // constructor; on a throw, *this is unchanged.
    Bst &operator=(const Bst &other);

    // Moves other's values into the new tree, without copying them.
    // Post: other may only be destroyed or assigned to.
    // Cost: O(1). Never throws.
    Bst(Bst &&other) noexcept;

    // Destroys this tree's values and takes other's.
    // Post: other may only be destroyed or assigned to.
    // Cost: O(n) for the values destroyed. Never throws.
    Bst &operator=(Bst &&other) noexcept;

    // ---- changing -------------------------------------------------------

    // Inserts value as a new leaf, unless the tree already holds a value
    // equivalent to it. Pass an rvalue (std::move) to avoid a copy.
    // Returns: true if value was inserted; false (tree unchanged) if an
    // equivalent value was already there.
    // Cost: O(h). Throws: std::bad_alloc.
    bool insert(T value);

    // Removes the value equivalent to value, if there is one.
    // A node with two children is replaced by its in-order successor (the
    // smallest value of its right subtree), which is then removed from
    // where it was. This rule is part of the contract: the tests check the
    // shape of the tree after removal.
    // Returns: true if a value was removed; false (tree unchanged) if none
    // was equivalent. Cost: O(h). Never throws, unless T's move or
    // Compare throws.
    bool remove(const T &value);

    // Destroys every value. Post: empty(). The tree stays usable.
    // Cost: O(n). Never throws.
    void clear();

    // ---- looking up -----------------------------------------------------

    // True if the tree holds a value equivalent to value. Cost: O(h).
    bool contains(const T &value) const;

    // A pointer to the stored value equivalent to value, or nullptr if
    // there is none. The pointer stays valid until that value is removed,
    // or the tree is cleared or destroyed. Cost: O(h).
    const T *find(const T &value) const;

    // The value that orders first (min) or last (max).
    // Pre: !empty(), otherwise throws std::out_of_range. Cost: O(h).
    const T &min() const;
    const T &max() const;

    // ---- traversals -----------------------------------------------------
    // Each calls visit(value) once per value. visit must not change the
    // tree. Cost: O(n) calls.

    // Left subtree, node, right subtree: values in sorted order.
    void inorder(const std::function<void(const T &)> &visit) const;

    // Node, left subtree, right subtree: shows the shape of the tree.
    void preorder(const std::function<void(const T &)> &visit) const;

    // Left subtree, right subtree, node: children before parents.
    void postorder(const std::function<void(const T &)> &visit) const;

    // Breadth first: the root, then each level left to right.
    // Throws: std::bad_alloc (the traversal may need a queue).
    void levelorder(const std::function<void(const T &)> &visit) const;

    // ---- size and shape -------------------------------------------------

    // Number of values. Cost: O(1). Never throws.
    std::size_t size() const;

    // True if the tree holds no values. Cost: O(1). Never throws.
    bool empty() const;

    // Number of nodes on the longest path from the root to a leaf: 0 for
    // an empty tree, 1 for a single node. Cost: O(n). Never throws.
    std::size_t height() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace adt

#endif // ADT_BST_HPP
