// Package bst_test tests the BST ADT through its exported API only. A sorted
// slice serves as the model the tree is checked against. The shape is
// checked through the traversals (in-order and pre-order together fix it).
package bst_test

import (
	"cmp"
	"iter"
	"math/rand/v2"
	"runtime"
	"slices"
	"testing"

	"github.com/ppngiap/adt/go/bst"
	"github.com/ppngiap/adt/go/common/check"
)

// ---- helpers ------------------------------------------------------------

// makeTree inserts the values in order into a tree in natural order.
func makeTree[T cmp.Ordered](values ...T) *bst.Tree[T] {
	tree := bst.New[T]()
	for _, v := range values {
		tree.Insert(v)
	}
	return tree
}

// balanced returns this tree:
//
//	      50
//	  30      70
//	20  40  60  80
func balanced() *bst.Tree[int] {
	return makeTree(50, 30, 70, 20, 40, 60, 80)
}

func checkSeq[T comparable](t *testing.T, seq iter.Seq[T], want ...T) {
	t.Helper()
	check.Values(t, slices.Collect(seq), want)
}

// ---- lifecycle ----------------------------------------------------------

func TestNewTreeIsEmpty(t *testing.T) {
	defer check.Recover(t)
	tree := bst.New[int]()
	check.Equal(t, tree.Len(), 0)
	check.True(t, tree.IsEmpty(), "an empty tree")
	check.Equal(t, tree.Height(), 0)
	check.Got(tree.Min()).IsNone(t)
	check.Got(tree.Max()).IsNone(t)
	check.Got(tree.Get(1)).IsNone(t)
	check.True(t, !tree.Contains(0), "an empty tree not to contain 0")
	checkSeq(t, tree.InOrder())
	checkSeq(t, tree.PreOrder())
	checkSeq(t, tree.PostOrder())
	checkSeq(t, tree.LevelOrder())
}

// ---- insert and look up -------------------------------------------------

func TestInsertOne(t *testing.T) {
	defer check.Recover(t)
	tree := bst.New[int]()
	check.True(t, tree.Insert(42), "Insert of a new value to return true")
	check.Equal(t, tree.Len(), 1)
	check.True(t, !tree.IsEmpty(), "a tree that is not empty")
	check.Equal(t, tree.Height(), 1)
	check.True(t, tree.Contains(42), "the tree to contain 42")
	check.Got(tree.Min()).Is(t, 42)
	check.Got(tree.Max()).Is(t, 42)
}

func TestInsertRejectsTheSameValue(t *testing.T) {
	defer check.Recover(t)
	tree := balanced()
	check.True(t, !tree.Insert(40), "Insert of 40 again to return false")
	check.True(t, !tree.Insert(50), "Insert of 50 again to return false")
	check.Equal(t, tree.Len(), 7)
	checkSeq(t, tree.PreOrder(), 50, 30, 20, 40, 70, 60, 80)
}

func TestContainsAndGet(t *testing.T) {
	defer check.Recover(t)
	tree := balanced()
	for _, v := range []int{50, 30, 70, 20, 40, 60, 80} {
		check.True(t, tree.Contains(v), "the tree to contain %d", v)
		check.Got(tree.Get(v)).Is(t, v)
	}
	for _, v := range []int{0, 25, 55, 90} {
		check.True(t, !tree.Contains(v), "the tree not to contain %d", v)
		check.Got(tree.Get(v)).IsNone(t)
	}
}

func TestMinAndMax(t *testing.T) {
	defer check.Recover(t)
	tree := balanced()
	check.Got(tree.Min()).Is(t, 20)
	check.Got(tree.Max()).Is(t, 80)
	chain := makeTree(3, 2, 1)
	check.Got(chain.Min()).Is(t, 1)
	check.Got(chain.Max()).Is(t, 3) // the root has no right child
}

func TestZeroIsAValue(t *testing.T) {
	defer check.Recover(t)
	tree := makeTree(1, 0, -1)
	check.Got(tree.Get(0)).Is(t, 0)
	check.Got(tree.Remove(0)).Is(t, 0)
	check.Got(tree.Remove(0)).IsNone(t)
}

func TestStrings(t *testing.T) {
	defer check.Recover(t)
	tree := makeTree("pear", "apple", "fig", "kiwi")
	checkSeq(t, tree.InOrder(), "apple", "fig", "kiwi", "pear")
	check.Got(tree.Remove("apple")).Is(t, "apple")
	check.Got(tree.Min()).Is(t, "fig")
}

func TestNewFuncUsesItsOrder(t *testing.T) {
	defer check.Recover(t)
	tree := bst.NewFunc(func(a, b int) int { return cmp.Compare(b, a) })
	for _, v := range []int{50, 30, 70, 20, 40, 60, 80} {
		tree.Insert(v)
	}
	checkSeq(t, tree.InOrder(), 80, 70, 60, 50, 40, 30, 20)
	checkSeq(t, tree.PreOrder(), 50, 70, 80, 60, 30, 40, 20)
	check.Got(tree.Min()).Is(t, 80) // the one that orders first
	check.Got(tree.Max()).Is(t, 20)
}

func TestCompareDecidesWhatIsTheSame(t *testing.T) {
	defer check.Recover(t)
	// Orders by id only, so two users with one id are the same value.
	type user struct {
		id   int
		name string
	}
	tree := bst.NewFunc(func(a, b user) int { return cmp.Compare(a.id, b.id) })
	check.True(t, tree.Insert(user{1, "ann"}), "Insert of id 1 to return true")
	check.True(t, tree.Insert(user{2, "bob"}), "Insert of id 2 to return true")
	check.True(t, !tree.Insert(user{1, "eve"}), "Insert of id 1 again to return false")
	check.Got(tree.Get(user{id: 1})).Is(t, user{1, "ann"}) // the stored one
	check.Got(tree.Remove(user{id: 1})).Is(t, user{1, "ann"})
	check.Equal(t, tree.Len(), 1)
}

func TestCompareMayReturnAnySize(t *testing.T) {
	defer check.Recover(t)
	// Only the sign counts: compare need not return -1 or 1.
	tree := bst.NewFunc(func(a, b int) int { return a - b })
	for _, v := range []int{50, 30, 70, 20, 40, 60, 80} {
		check.True(t, tree.Insert(v), "Insert(%d) to return true", v)
	}
	checkSeq(t, tree.InOrder(), 20, 30, 40, 50, 60, 70, 80)
	check.Got(tree.Remove(30)).Is(t, 30)
}

// ---- traversals and height ----------------------------------------------

func TestTraversalsOfABalancedTree(t *testing.T) {
	defer check.Recover(t)
	tree := balanced()
	checkSeq(t, tree.InOrder(), 20, 30, 40, 50, 60, 70, 80)
	checkSeq(t, tree.PreOrder(), 50, 30, 20, 40, 70, 60, 80)
	checkSeq(t, tree.PostOrder(), 20, 40, 30, 60, 80, 70, 50)
	checkSeq(t, tree.LevelOrder(), 50, 30, 70, 20, 40, 60, 80)
	check.Equal(t, tree.Height(), 3)
}

func TestTraversalsOfAnUnevenTree(t *testing.T) {
	defer check.Recover(t)
	//        50
	//      30  70
	//    20      80
	//  10
	tree := makeTree(50, 30, 70, 20, 80, 10)
	checkSeq(t, tree.LevelOrder(), 50, 30, 70, 20, 80, 10)
	checkSeq(t, tree.PreOrder(), 50, 30, 20, 10, 70, 80)
	checkSeq(t, tree.PostOrder(), 10, 20, 30, 80, 70, 50)
	check.Equal(t, tree.Height(), 4)
}

func TestTraversalsStopWhenTheLoopDoes(t *testing.T) {
	defer check.Recover(t)
	// Stops after each possible number of values. If any level of a
	// recursion goes on after yield returned false, the loop panics.
	tree := balanced()
	for name, order := range map[string]func() iter.Seq[int]{
		"InOrder":    tree.InOrder,
		"PreOrder":   tree.PreOrder,
		"PostOrder":  tree.PostOrder,
		"LevelOrder": tree.LevelOrder,
	} {
		t.Run(name, func(t *testing.T) {
			defer check.Recover(t)
			all := slices.Collect(order())
			check.Equal(t, len(all), 7)
			for n := 1; n <= 7; n++ {
				var seen []int
				for v := range order() {
					seen = append(seen, v)
					if len(seen) == n {
						break
					}
				}
				check.Values(t, seen, all[:n])
			}
		})
	}
}

func TestSortedInsertsMakeAChain(t *testing.T) {
	defer check.Recover(t)
	const n = 1000
	var values []int
	for i := range n {
		values = append(values, i)
	}
	tree := makeTree(values...)
	check.Equal(t, tree.Height(), n)
	checkSeq(t, tree.InOrder(), values...)
	checkSeq(t, tree.LevelOrder(), values...)
	for _, v := range values {
		check.Got(tree.Remove(v)).Is(t, v) // always the root
	}
	check.True(t, tree.IsEmpty(), "an empty tree")
	check.Equal(t, tree.Height(), 0)
}

// ---- remove -------------------------------------------------------------

func TestRemoveShapes(t *testing.T) {
	defer check.Recover(t)
	cases := []struct {
		name     string
		insert   []int
		remove   int
		preOrder []int
	}{
		{"leaf", []int{50, 30, 70, 20, 40, 60, 80}, 20, []int{50, 30, 40, 70, 60, 80}},
		{"only a left child", []int{50, 30, 70, 20}, 30, []int{50, 20, 70}},
		{"only a right child", []int{50, 30, 70, 40}, 30, []int{50, 40, 70}},
		{"root with only a left child", []int{50, 30, 20, 40}, 50, []int{30, 20, 40}},
		{"root with only a right child", []int{50, 70, 60, 80}, 50, []int{70, 60, 80}},
		{"two children", []int{50, 30, 70, 20, 40, 60, 80}, 50, []int{60, 30, 20, 40, 70, 80}},
		{"two children, below the root", []int{50, 30, 70, 20, 40, 60, 80}, 30, []int{50, 40, 20, 70, 60, 80}},
		{"successor is the right child", []int{50, 30, 70, 80}, 50, []int{70, 30, 80}},
		{"successor has a right child", []int{50, 30, 70, 60, 80, 65}, 50, []int{60, 30, 70, 65, 80}},
	}
	for _, c := range cases {
		t.Run(c.name, func(t *testing.T) {
			defer check.Recover(t)
			tree := makeTree(c.insert...)
			check.Got(tree.Remove(c.remove)).Is(t, c.remove)
			check.True(t, !tree.Contains(c.remove), "%d to be gone", c.remove)
			check.Equal(t, tree.Len(), len(c.insert)-1)
			checkSeq(t, tree.PreOrder(), c.preOrder...)
		})
	}
}

func TestRemoveTheRootUntilEmpty(t *testing.T) {
	defer check.Recover(t)
	tree := balanced()
	left := []int{20, 30, 40, 50, 60, 70, 80}
	for len(left) > 0 {
		root := slices.Collect(tree.PreOrder())[0]
		check.Got(tree.Remove(root)).Is(t, root)
		i := slices.Index(left, root)
		left = slices.Delete(left, i, i+1)
		checkSeq(t, tree.InOrder(), left...)
	}
	check.True(t, tree.IsEmpty(), "an empty tree")
	check.True(t, tree.Insert(1), "the emptied tree to be usable")
}

func TestRemoveAMissingValue(t *testing.T) {
	defer check.Recover(t)
	tree := balanced()
	check.Got(tree.Remove(55)).IsNone(t)
	check.Got(tree.Remove(10)).IsNone(t)
	check.Equal(t, tree.Len(), 7)
	checkSeq(t, tree.PreOrder(), 50, 30, 20, 40, 70, 60, 80)
	check.Got(bst.New[int]().Remove(1)).IsNone(t)
}

func TestRandomOperationsMatchASortedSlice(t *testing.T) {
	defer check.Recover(t)
	tree := bst.New[int]()
	var model []int
	rng := rand.New(rand.NewPCG(2024, 0)) // fixed seed: every run is the same
	for range 10_000 {
		v := rng.IntN(200)
		i, found := slices.BinarySearch(model, v)
		switch op := rng.IntN(5); {
		case op < 2:
			check.Equal(t, tree.Insert(v), !found)
			if !found {
				model = slices.Insert(model, i, v)
			}
		case op < 4 && found:
			check.Got(tree.Remove(v)).Is(t, v)
			model = slices.Delete(model, i, i+1)
		case op < 4:
			check.Got(tree.Remove(v)).IsNone(t)
		default:
			check.Equal(t, tree.Contains(v), found)
		}
		check.Equal(t, tree.Len(), len(model))
		checkSeq(t, tree.InOrder(), model...)
		if len(model) > 0 {
			check.Got(tree.Min()).Is(t, model[0])
			check.Got(tree.Max()).Is(t, model[len(model)-1])
		}
	}
}

// ---- clear and memory ---------------------------------------------------

func TestClearKeepsTheTreeUsable(t *testing.T) {
	defer check.Recover(t)
	tree := bst.NewFunc(func(a, b int) int { return cmp.Compare(b, a) })
	tree.Insert(1)
	tree.Insert(2)
	tree.Clear()
	check.True(t, tree.IsEmpty(), "an empty tree")
	check.Equal(t, tree.Height(), 0)
	tree.Clear() // clearing an empty tree is fine
	tree.Insert(5)
	tree.Insert(6)
	checkSeq(t, tree.InOrder(), 6, 5) // still in its own order
}

func TestRemovedValuesAreLetGo(t *testing.T) {
	defer check.Recover(t)
	tree := bst.NewFunc(func(a, b *check.Tracked) int { return cmp.Compare(a.ID, b.ID) })
	refs := map[int]check.Ref{}
	for _, id := range []int{50, 30, 70, 20, 40, 60, 80} {
		v, ref := check.Track(id)
		tree.Insert(v)
		refs[id] = ref
	}
	for _, id := range []int{20, 50} { // a leaf, and a node with two children
		_, ok := tree.Remove(&check.Tracked{ID: id})
		check.True(t, ok, "Remove(%d) to find it", id)
		check.Released(t, refs[id])
	}
	check.True(t, refs[60].Value() != nil, "the values still in the tree to stay alive")
	tree.Clear()
	for _, ref := range refs {
		check.Released(t, ref)
	}
	runtime.KeepAlive(tree)
}

// ---- clone --------------------------------------------------------------

func TestCloneKeepsTheShape(t *testing.T) {
	defer check.Recover(t)
	c := makeTree(50, 30, 70, 20, 80, 10).Clone()
	check.Equal(t, c.Len(), 6)
	check.Equal(t, c.Height(), 4)
	checkSeq(t, c.PreOrder(), 50, 30, 20, 10, 70, 80)
	checkSeq(t, c.InOrder(), 10, 20, 30, 50, 70, 80)
}

func TestCloneIsIndependent(t *testing.T) {
	defer check.Recover(t)
	a := balanced()
	b := a.Clone()
	b.Insert(65)
	b.Remove(50)
	b.Remove(20)
	checkSeq(t, a.PreOrder(), 50, 30, 20, 40, 70, 60, 80)
	check.Equal(t, a.Len(), 7)
	a.Clear()
	checkSeq(t, b.InOrder(), 30, 40, 60, 65, 70, 80)
}

func TestCloneKeepsTheOrder(t *testing.T) {
	defer check.Recover(t)
	a := bst.NewFunc(func(a, b int) int { return cmp.Compare(b, a) })
	a.Insert(1)
	b := a.Clone()
	b.Insert(2)
	b.Insert(0)
	checkSeq(t, b.InOrder(), 2, 1, 0)
}

func TestCloneOfEmptyTree(t *testing.T) {
	defer check.Recover(t)
	a := bst.New[int]()
	b := a.Clone()
	check.True(t, b.IsEmpty(), "an empty clone")
	b.Insert(1)
	check.True(t, a.IsEmpty(), "the original to stay empty")
}
