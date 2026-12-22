// Package heap_test tests the Heap ADT through its exported API only. A
// sorted slice serves as the model the heap is checked against. Equal values
// may come out in any order, so the tests never ask which came first.
package heap_test

import (
	"cmp"
	"math/rand/v2"
	"runtime"
	"slices"
	"testing"

	"github.com/ppngiap/adt/go/common/check"
	"github.com/ppngiap/adt/go/heap"
)

var bothKinds = []heap.Kind{heap.Min, heap.Max}

// ---- helpers ------------------------------------------------------------

// drain pops every value and returns them in the order they came out.
func drain[T any](h *heap.Heap[T]) []T {
	var out []T
	for {
		v, ok := h.Pop()
		if !ok {
			return out
		}
		out = append(out, v)
	}
}

// pushAll makes a heap by pushing the values one by one.
func pushAll(kind heap.Kind, values ...int) *heap.Heap[int] {
	h := heap.New[int](kind)
	for _, v := range values {
		h.Push(v)
	}
	return h
}

// inHeapOrder returns values in the order a heap of this kind hands them out.
func inHeapOrder(kind heap.Kind, values []int) []int {
	out := slices.Sorted(slices.Values(values))
	if kind == heap.Max {
		slices.Reverse(out)
	}
	return out
}

func byLastDigit(a, b int) int { return cmp.Compare(a%10, b%10) }

func randomValues(rng *rand.Rand, n, bound int) []int {
	out := make([]int, n)
	for i := range out {
		out[i] = rng.IntN(bound)
	}
	return out
}

// ---- lifecycle ----------------------------------------------------------

func TestNewHeapsAreEmpty(t *testing.T) {
	defer check.Recover(t)
	for _, kind := range bothKinds {
		h := heap.New[int](kind)
		check.Equal(t, h.Len(), 0)
		check.True(t, h.IsEmpty(), "an empty heap")
		check.Equal(t, h.Kind(), kind)
	}
}

func TestEmptyHeap(t *testing.T) {
	defer check.Recover(t)
	h := heap.New[int](heap.Max)
	check.Got(h.Pop()).IsNone(t)
	check.Got(h.Peek()).IsNone(t)
	check.Got(h.Replace(5)).IsNone(t)
	check.True(t, h.IsEmpty(), "Replace not to add to an empty heap")
}

// ---- push, peek, pop ----------------------------------------------------

func TestMinHeapPutsTheSmallestOnTop(t *testing.T) {
	defer check.Recover(t)
	h := pushAll(heap.Min, 50, 30, 70, 20, 40, 60, 10)
	check.Equal(t, h.Len(), 7)
	check.Got(h.Peek()).Is(t, 10)
	check.Equal(t, h.Len(), 7) // Peek does not remove
	check.Values(t, drain(h), []int{10, 20, 30, 40, 50, 60, 70})
}

func TestMaxHeapPutsTheLargestOnTop(t *testing.T) {
	defer check.Recover(t)
	h := pushAll(heap.Max, 50, 30, 70, 20, 40, 60, 10)
	check.Got(h.Peek()).Is(t, 70)
	check.Values(t, drain(h), []int{70, 60, 50, 40, 30, 20, 10})
}

func TestTopFollowsEachPush(t *testing.T) {
	defer check.Recover(t)
	smallest, largest := heap.New[int](heap.Min), heap.New[int](heap.Max)
	minTop := []int{50, 30, 30, 10, 10, 10}
	maxTop := []int{50, 50, 50, 50, 50, 90}
	for i, v := range []int{50, 30, 40, 10, 20, 90} {
		smallest.Push(v)
		largest.Push(v)
		check.Got(smallest.Peek()).Is(t, minTop[i])
		check.Got(largest.Peek()).Is(t, maxTop[i])
	}
}

func TestEqualValuesAllComeOut(t *testing.T) {
	defer check.Recover(t)
	values := []int{5, 5, 5, 1, 1, 9, 9, 5}
	for _, kind := range bothKinds {
		check.Values(t, drain(pushAll(kind, values...)), inHeapOrder(kind, values))
	}
}

func TestStrings(t *testing.T) {
	defer check.Recover(t)
	words := []string{"pear", "apple", "fig", "banana", "kiwi"}
	check.Values(t, drain(heap.New(heap.Min, words...)), []string{"apple", "banana", "fig", "kiwi", "pear"})
	check.Values(t, drain(heap.New(heap.Max, words...)), []string{"pear", "kiwi", "fig", "banana", "apple"})
}

func TestNewFuncUsesItsOrder(t *testing.T) {
	defer check.Recover(t)
	smallest := heap.NewFunc(heap.Min, byLastDigit, 13, 41)
	largest := heap.NewFunc(heap.Max, byLastDigit, 13, 41)
	smallest.Push(32)
	largest.Push(32)
	check.Values(t, drain(smallest), []int{41, 32, 13})
	check.Values(t, drain(largest), []int{13, 32, 41})
}

func TestPushEverySize(t *testing.T) {
	defer check.Recover(t)
	rng := rand.New(rand.NewPCG(7, 0))
	for _, kind := range bothKinds {
		for n := range 65 {
			values := randomValues(rng, n, 20)
			h := pushAll(kind, values...)
			check.Equal(t, h.Len(), n)
			check.Values(t, drain(h), inHeapOrder(kind, values))
		}
	}
}

func TestManyValues(t *testing.T) {
	defer check.Recover(t)
	values := randomValues(rand.New(rand.NewPCG(99, 0)), 100_000, 1_000_000)
	check.Values(t, drain(pushAll(heap.Max, values...)), inHeapOrder(heap.Max, values))
}

// ---- building from items ------------------------------------------------

func TestNewWithItems(t *testing.T) {
	defer check.Recover(t)
	h := heap.New(heap.Max, 50, 30, 70, 20, 40, 60, 10)
	check.Equal(t, h.Len(), 7)
	check.Equal(t, h.Kind(), heap.Max)
	check.Got(h.Peek()).Is(t, 70)
	check.Values(t, drain(h), []int{70, 60, 50, 40, 30, 20, 10})
}

func TestNewWithItemsEverySize(t *testing.T) {
	defer check.Recover(t)
	rng := rand.New(rand.NewPCG(11, 0))
	for _, kind := range bothKinds {
		for n := range 65 {
			values := randomValues(rng, n, 20)
			check.Values(t, drain(heap.New(kind, values...)), inHeapOrder(kind, values))
		}
	}
}

func TestNewCopiesTheItems(t *testing.T) {
	defer check.Recover(t)
	// New(kind, items...) receives the caller's own slice, not a copy of it.
	items := []int{5, 4, 3, 2, 1}
	h := heap.New(heap.Min, items...)
	check.Values(t, items, []int{5, 4, 3, 2, 1}) // not rearranged
	items[0] = -100
	items[4] = 100
	check.Values(t, drain(h), []int{1, 2, 3, 4, 5})
	check.Values(t, items, []int{-100, 4, 3, 2, 100})
}

// ---- replace ------------------------------------------------------------

func TestReplaceReturnsTheOldTopAndAddsTheValue(t *testing.T) {
	defer check.Recover(t)
	h := heap.New(heap.Min, 20, 50, 30)
	check.Got(h.Replace(40)).Is(t, 20)
	check.Equal(t, h.Len(), 3)
	check.Values(t, drain(h), []int{30, 40, 50})
}

func TestReplaceWithANewTop(t *testing.T) {
	defer check.Recover(t)
	// Unlike PushPop, Replace returns the old top even if value is better.
	h := heap.New(heap.Min, 20, 50, 30)
	check.Got(h.Replace(5)).Is(t, 20)
	check.Got(h.Peek()).Is(t, 5)
	check.Values(t, drain(h), []int{5, 30, 50})
}

func TestReplaceOnMaxHeap(t *testing.T) {
	defer check.Recover(t)
	h := heap.New(heap.Max, 20, 50, 30)
	check.Got(h.Replace(10)).Is(t, 50)
	check.Values(t, drain(h), []int{30, 20, 10})
}

// ---- pushpop ------------------------------------------------------------

func TestPushPopReturnsTheOldTopWhenValueIsWorse(t *testing.T) {
	defer check.Recover(t)
	h := heap.New(heap.Min, 20, 50, 30)
	check.Equal(t, h.PushPop(40), 20)
	check.Equal(t, h.Len(), 3)
	check.Got(h.Peek()).Is(t, 30)
	check.Values(t, drain(h), []int{30, 40, 50})
}

func TestPushPopReturnsTheValueWhenItWouldBeOnTop(t *testing.T) {
	defer check.Recover(t)
	h := heap.New(heap.Min, 20, 50, 30)
	check.Equal(t, h.PushPop(5), 5) // straight back out
	check.Values(t, drain(h), []int{20, 30, 50})
}

func TestPushPopOnEmptyHeap(t *testing.T) {
	defer check.Recover(t)
	h := heap.New[int](heap.Max)
	check.Equal(t, h.PushPop(5), 5)
	check.True(t, h.IsEmpty(), "the heap to stay empty")
}

func TestPushPopOnMaxHeap(t *testing.T) {
	defer check.Recover(t)
	h := heap.New(heap.Max, 20, 50, 30)
	check.Equal(t, h.PushPop(60), 60)
	check.Equal(t, h.PushPop(40), 50)
	check.Got(h.Peek()).Is(t, 40)
	check.Values(t, drain(h), []int{40, 30, 20})
}

func TestPushPopWithATie(t *testing.T) {
	defer check.Recover(t)
	h := heap.New(heap.Min, 20, 50)
	check.Equal(t, h.PushPop(20), 20) // either 20 may come out
	check.Values(t, drain(h), []int{20, 50})
}

// ---- random operations --------------------------------------------------

func TestRandomOperationsMatchASortedSlice(t *testing.T) {
	defer check.Recover(t)
	for _, kind := range bothKinds {
		h := heap.New[int](kind)
		var model []int // kept in the order the heap hands them out
		add := func(v int) {
			model = inHeapOrder(kind, append(model, v))
		}
		takeTop := func() int {
			top := model[0]
			model = model[1:]
			return top
		}
		rng := rand.New(rand.NewPCG(2024, 0)) // fixed seed
		for range 10_000 {
			v := rng.IntN(100)
			op := rng.IntN(10)
			switch {
			case len(model) == 0 || op < 4:
				h.Push(v)
				add(v)
			case op < 7:
				check.Got(h.Pop()).Is(t, takeTop())
			case op < 9:
				check.Got(h.Replace(v)).Is(t, takeTop())
				add(v)
			default:
				add(v)
				check.Equal(t, h.PushPop(v), takeTop())
			}
			check.Equal(t, h.Len(), len(model))
			if len(model) > 0 {
				check.Got(h.Peek()).Is(t, model[0])
			}
		}
	}
}

// ---- merge --------------------------------------------------------------

func TestMergeMovesEveryValue(t *testing.T) {
	defer check.Recover(t)
	h := heap.New(heap.Min, 50, 30, 70)
	other := heap.New(heap.Min, 20, 40, 60, 10, 80)
	check.ErrorIs(t, h.Merge(other), nil)
	check.Equal(t, h.Len(), 8)
	check.True(t, other.IsEmpty(), "other to be empty")
	other.Push(5) // other still works, and shares nothing with h
	other.Push(6)
	check.Values(t, drain(h), []int{10, 20, 30, 40, 50, 60, 70, 80})
	check.Values(t, drain(other), []int{5, 6})
}

func TestMergeWithEmptyHeaps(t *testing.T) {
	defer check.Recover(t)
	h := heap.New(heap.Max, 3, 1, 2)
	check.ErrorIs(t, h.Merge(heap.New[int](heap.Max)), nil) // nothing to move
	check.Equal(t, h.Len(), 3)
	target := heap.New[int](heap.Max)
	check.ErrorIs(t, target.Merge(h), nil) // into an empty heap
	check.True(t, h.IsEmpty(), "h to be empty")
	h.Push(100) // must not write into the array target now has
	h.Push(200)
	h.Push(300)
	check.Values(t, drain(target), []int{3, 2, 1})
	check.Values(t, drain(h), []int{300, 200, 100})
}

func TestMergeLargeHeaps(t *testing.T) {
	defer check.Recover(t)
	values := randomValues(rand.New(rand.NewPCG(31, 0)), 10_000, 1_000_000)
	h := heap.New(heap.Max, values[:3000]...)
	check.ErrorIs(t, h.Merge(heap.New(heap.Max, values[3000:]...)), nil)
	check.Values(t, drain(h), inHeapOrder(heap.Max, values))
}

func TestMergeUsesTheOrderOfTheReceiver(t *testing.T) {
	defer check.Recover(t)
	h := heap.NewFunc(heap.Min, byLastDigit, 15, 21)
	check.ErrorIs(t, h.Merge(heap.New(heap.Min, 9, 33, 40)), nil)
	check.Values(t, drain(h), []int{40, 21, 33, 15, 9})
}

func TestBadMergesChangeNothing(t *testing.T) {
	defer check.Recover(t)
	smallest := heap.New(heap.Min, 1, 2)
	largest := heap.New(heap.Max, 3, 4)
	check.ErrorIs(t, smallest.Merge(largest), heap.ErrKindMismatch)
	check.ErrorIs(t, largest.Merge(smallest), heap.ErrKindMismatch)
	check.ErrorIs(t, smallest.Merge(smallest), heap.ErrSameHeap)
	check.Values(t, drain(smallest), []int{1, 2})
	check.Values(t, drain(largest), []int{4, 3})
}

// ---- clear and memory ---------------------------------------------------

func TestClearKeepsTheHeapUsable(t *testing.T) {
	defer check.Recover(t)
	h := heap.New(heap.Max, 3, 1, 2)
	h.Clear()
	check.True(t, h.IsEmpty(), "an empty heap")
	check.Equal(t, h.Kind(), heap.Max)
	check.Got(h.Peek()).IsNone(t)
	h.Clear() // clearing an empty heap is fine
	h.Push(8)
	h.Push(9)
	check.Values(t, drain(h), []int{9, 8})
}

func TestRemovedValuesAreLetGo(t *testing.T) {
	defer check.Recover(t)
	byID := func(a, b *check.Tracked) int { return cmp.Compare(a.ID, b.ID) }
	h := heap.NewFunc(heap.Min, byID)
	other := heap.NewFunc(heap.Min, byID)
	var refs []check.Ref
	for i := range 8 {
		v, ref := check.Track(i)
		if i < 5 {
			h.Push(v)
		} else {
			other.Push(v)
		}
		refs = append(refs, ref)
	}
	h.Pop()
	h.Pop()
	h.Replace(&check.Tracked{ID: 100})
	check.Released(t, refs[:3]...)
	check.True(t, refs[4].Value() != nil, "the values still in the heap to stay alive")
	check.ErrorIs(t, h.Merge(other), nil)
	h.Clear()
	check.Released(t, refs...) // other must have let go of its values too
	runtime.KeepAlive(h)
	runtime.KeepAlive(other)
}

func TestAnEmptiedHeapHoldsNoReferences(t *testing.T) {
	defer check.Recover(t)
	// Pop moves the last value to the top. Its old slot, past the end of the
	// slice now, must not go on referring to it.
	h := heap.NewFunc(heap.Max, func(a, b *check.Tracked) int { return cmp.Compare(a.ID, b.ID) })
	var refs []check.Ref
	for i := range 6 {
		v, ref := check.Track(i)
		h.Push(v)
		refs = append(refs, ref)
	}
	for !h.IsEmpty() {
		h.Pop()
	}
	check.Released(t, refs...)
	runtime.KeepAlive(h)
}

// ---- clone --------------------------------------------------------------

func TestCloneIsIndependent(t *testing.T) {
	defer check.Recover(t)
	a := heap.New(heap.Max, 5, 3, 8)
	b := a.Clone()
	check.Equal(t, b.Kind(), heap.Max)
	b.Push(10)
	a.Push(1)
	check.Values(t, drain(b), []int{10, 8, 5, 3})
	check.Values(t, drain(a), []int{8, 5, 3, 1})
}

func TestCloneKeepsTheOrder(t *testing.T) {
	defer check.Recover(t)
	b := heap.NewFunc(heap.Max, byLastDigit, 13, 41).Clone()
	b.Push(32)
	check.Values(t, drain(b), []int{13, 32, 41})
}

func TestPopOnACloneLeavesTheOriginal(t *testing.T) {
	defer check.Recover(t)
	// Pop rearranges the array in place: it must be the clone's own array.
	for n := range 20 {
		var values []int
		for i := range n {
			values = append(values, i)
		}
		a := pushAll(heap.Min, values...)
		b := a.Clone()
		check.Values(t, drain(b), values)
		check.Values(t, drain(a), values)
	}
}

func TestCloneOfEmptyHeap(t *testing.T) {
	defer check.Recover(t)
	a := heap.New[int](heap.Max)
	b := a.Clone()
	check.True(t, b.IsEmpty(), "an empty clone")
	b.Push(1)
	check.True(t, a.IsEmpty(), "the original to stay empty")
}

// ---- heap sort ----------------------------------------------------------

func TestSort(t *testing.T) {
	defer check.Recover(t)
	values := []int{50, 30, 70, 20, 40, 60, 10}
	heap.Sort(values)
	check.Values(t, values, []int{10, 20, 30, 40, 50, 60, 70})
	words := []string{"pear", "apple", "fig"}
	heap.Sort(words)
	check.Values(t, words, []string{"apple", "fig", "pear"})
}

func TestSortEverySize(t *testing.T) {
	defer check.Recover(t)
	heap.Sort[int](nil)
	rng := rand.New(rand.NewPCG(3, 0))
	for n := range 65 {
		values := randomValues(rng, n, 20)
		want := inHeapOrder(heap.Min, values)
		heap.Sort(values)
		check.Values(t, values, want)
	}
}

func TestSortSpecialOrders(t *testing.T) {
	defer check.Recover(t)
	const n = 200
	orders := map[string]func(i int) int{
		"sorted":   func(i int) int { return i },
		"reversed": func(i int) int { return n - i },
		"equal":    func(int) int { return 7 },
	}
	for name, order := range orders {
		t.Run(name, func(t *testing.T) {
			defer check.Recover(t)
			values := make([]int, n)
			for i := range values {
				values[i] = order(i)
			}
			want := inHeapOrder(heap.Min, values)
			heap.Sort(values)
			check.Values(t, values, want)
		})
	}
}

func TestSortPartOfASlice(t *testing.T) {
	defer check.Recover(t)
	values := []int{9, 8, 7, 6, 5, 4, 3}
	heap.Sort(values[2:5])
	check.Values(t, values, []int{9, 8, 5, 6, 7, 4, 3})
}

func TestSortFunc(t *testing.T) {
	defer check.Recover(t)
	values := []int{3, 9, 1, 7, 5}
	heap.SortFunc(values, func(a, b int) int { return cmp.Compare(b, a) })
	check.Values(t, values, []int{9, 7, 5, 3, 1})
	values = []int{13, 41, 32, 20}
	heap.SortFunc(values, byLastDigit)
	check.Values(t, values, []int{20, 41, 32, 13})
}

func TestSortManyValues(t *testing.T) {
	defer check.Recover(t)
	values := randomValues(rand.New(rand.NewPCG(77, 0)), 100_000, 1_000_000)
	want := inHeapOrder(heap.Min, values)
	heap.Sort(values)
	check.Values(t, values, want)
}
