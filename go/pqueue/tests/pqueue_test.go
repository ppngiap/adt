// Package pqueue_test tests the PQueue ADT through its exported API only. A
// sorted slice serves as the model the queue is checked against. Equal
// values may come out in any order, so the tests never ask which of them
// came first.
package pqueue_test

import (
	"cmp"
	"math/rand/v2"
	"runtime"
	"slices"
	"testing"

	"github.com/ppngiap/adt/go/common/check"
	"github.com/ppngiap/adt/go/pqueue"
)

// ---- helpers ------------------------------------------------------------

// drain pops every value and returns them in the order they came out.
func drain[T any](q *pqueue.Queue[T]) []T {
	var out []T
	for {
		v, ok := q.Pop()
		if !ok {
			return out
		}
		out = append(out, v)
	}
}

func largestFirst(a, b int) int { return cmp.Compare(b, a) }

func randomValues(rng *rand.Rand, n, bound int) []int {
	out := make([]int, n)
	for i := range out {
		out[i] = rng.IntN(bound)
	}
	return out
}

// ---- lifecycle ----------------------------------------------------------

func TestNewQueueIsEmpty(t *testing.T) {
	defer check.Recover(t)
	q := pqueue.New[int]()
	check.Equal(t, q.Len(), 0)
	check.True(t, q.IsEmpty(), "an empty queue")
	check.Got(q.Peek()).IsNone(t)
	check.Got(q.Pop()).IsNone(t)
	check.Equal(t, q.Len(), 0)
}

// ---- push, peek, pop ----------------------------------------------------

func TestPushOneThenPeekAndPop(t *testing.T) {
	defer check.Recover(t)
	q := pqueue.New[int]()
	q.Push(42)
	check.Equal(t, q.Len(), 1)
	check.True(t, !q.IsEmpty(), "a queue that is not empty")
	check.Got(q.Peek()).Is(t, 42)
	check.Equal(t, q.Len(), 1) // Peek does not remove
	check.Got(q.Pop()).Is(t, 42)
	check.True(t, q.IsEmpty(), "an empty queue")
}

func TestPopReturnsSmallestFirst(t *testing.T) {
	defer check.Recover(t)
	q := pqueue.New[int]()
	for _, v := range []int{50, 30, 70, 20, 40, 60, 10} {
		q.Push(v)
	}
	check.Equal(t, q.Len(), 7)
	check.Values(t, drain(q), []int{10, 20, 30, 40, 50, 60, 70})
}

func TestPeekFollowsEachPush(t *testing.T) {
	defer check.Recover(t)
	q := pqueue.New[int]()
	first := []int{50, 30, 30, 10, 10, 10}
	for i, v := range []int{50, 30, 40, 10, 20, 90} {
		q.Push(v)
		check.Got(q.Peek()).Is(t, first[i])
	}
}

func TestEqualValuesAllComeOut(t *testing.T) {
	defer check.Recover(t)
	q := pqueue.New[int]()
	for _, v := range []int{5, 5, 5, 1, 1, 9, 9, 5} {
		q.Push(v)
	}
	check.Values(t, drain(q), []int{1, 1, 5, 5, 5, 5, 9, 9})
}

func TestZeroValuesAreValues(t *testing.T) {
	defer check.Recover(t)
	q := pqueue.New[int]()
	q.Push(0)
	q.Push(0)
	check.Got(q.Pop()).Is(t, 0)
	check.Got(q.Pop()).Is(t, 0)
	check.Got(q.Pop()).IsNone(t)
}

func TestStrings(t *testing.T) {
	defer check.Recover(t)
	q := pqueue.New("pear", "apple", "fig")
	q.Push("banana")
	check.Values(t, drain(q), []string{"apple", "banana", "fig", "pear"})
}

func TestInterleavedPushAndPop(t *testing.T) {
	defer check.Recover(t)
	q := pqueue.New(5, 3)
	check.Got(q.Pop()).Is(t, 3)
	q.Push(1)
	q.Push(4)
	check.Got(q.Pop()).Is(t, 1)
	q.Push(2)
	check.Values(t, drain(q), []int{2, 4, 5})
	q.Push(6)
	check.Got(q.Peek()).Is(t, 6)
}

func TestPushEverySize(t *testing.T) {
	defer check.Recover(t)
	rng := rand.New(rand.NewPCG(7, 0))
	for n := range 65 {
		values := randomValues(rng, n, 20)
		q := pqueue.New[int]()
		for _, v := range values {
			q.Push(v)
		}
		check.Equal(t, q.Len(), n)
		slices.Sort(values)
		check.Values(t, drain(q), values)
	}
}

func TestManyValues(t *testing.T) {
	defer check.Recover(t)
	values := randomValues(rand.New(rand.NewPCG(99, 0)), 100_000, 1_000_000)
	q := pqueue.New[int]()
	for _, v := range values {
		q.Push(v)
	}
	slices.Sort(values)
	check.Values(t, drain(q), values)
}

// ---- a compare function -------------------------------------------------

func TestNewFuncUsesItsOrder(t *testing.T) {
	defer check.Recover(t)
	q := pqueue.NewFunc(largestFirst, 3, 9, 1)
	q.Push(7)
	q.Push(5)
	check.Got(q.Peek()).Is(t, 9)
	check.Values(t, drain(q), []int{9, 7, 5, 3, 1})
}

func TestTasksByPriority(t *testing.T) {
	defer check.Recover(t)
	type task struct {
		priority int
		name     string
	}
	// Only the sign counts: compare need not return -1 or 1.
	q := pqueue.NewFunc(func(a, b task) int { return a.priority - b.priority })
	q.Push(task{30, "sweep"})
	q.Push(task{10, "fire"})
	q.Push(task{20, "phone"})
	check.Values(t, drain(q), []task{{10, "fire"}, {20, "phone"}, {30, "sweep"}})
}

// ---- building from items ------------------------------------------------

func TestNewWithItems(t *testing.T) {
	defer check.Recover(t)
	q := pqueue.New(50, 30, 70, 20, 40, 60, 10)
	check.Equal(t, q.Len(), 7)
	check.Got(q.Peek()).Is(t, 10)
	check.Values(t, drain(q), []int{10, 20, 30, 40, 50, 60, 70})
}

func TestNewWithItemsEverySize(t *testing.T) {
	defer check.Recover(t)
	rng := rand.New(rand.NewPCG(11, 0))
	for n := range 65 {
		values := randomValues(rng, n, 20)
		q := pqueue.New(values...)
		check.Equal(t, q.Len(), n)
		slices.Sort(values)
		check.Values(t, drain(q), values)
	}
}

func TestNewCopiesTheItems(t *testing.T) {
	defer check.Recover(t)
	// New(items...) receives the caller's own slice, not a copy of it.
	items := []int{5, 4, 3, 2, 1}
	q := pqueue.New(items...)
	check.Values(t, items, []int{5, 4, 3, 2, 1}) // not rearranged
	items[0] = -100
	items[4] = 100
	q.Push(0)
	check.Values(t, drain(q), []int{0, 1, 2, 3, 4, 5})
	check.Values(t, items, []int{-100, 4, 3, 2, 100})
}

// ---- random operations --------------------------------------------------

func TestRandomOperationsMatchASortedSlice(t *testing.T) {
	defer check.Recover(t)
	q := pqueue.New[int]()
	var model []int
	rng := rand.New(rand.NewPCG(2024, 0)) // fixed seed: every run is the same
	for range 20_000 {
		if len(model) == 0 || rng.IntN(20) < 11 {
			v := rng.IntN(100)
			q.Push(v)
			i, _ := slices.BinarySearch(model, v)
			model = slices.Insert(model, i, v)
		} else {
			check.Got(q.Peek()).Is(t, model[0])
			check.Got(q.Pop()).Is(t, model[0])
			model = slices.Delete(model, 0, 1)
		}
		check.Equal(t, q.Len(), len(model))
	}
	check.Values(t, drain(q), model)
}

// ---- clear and memory ---------------------------------------------------

func TestClearKeepsTheQueueUsable(t *testing.T) {
	defer check.Recover(t)
	q := pqueue.NewFunc(largestFirst, 3, 1, 2)
	q.Clear()
	check.True(t, q.IsEmpty(), "an empty queue")
	check.Got(q.Peek()).IsNone(t)
	q.Clear() // clearing an empty queue is fine
	q.Push(8)
	q.Push(9)
	check.Values(t, drain(q), []int{9, 8}) // still in its own order
}

func TestRemovedValuesAreLetGo(t *testing.T) {
	defer check.Recover(t)
	q := pqueue.NewFunc(func(a, b *check.Tracked) int { return cmp.Compare(a.ID, b.ID) })
	var refs []check.Ref
	for i := range 6 {
		v, ref := check.Track(i)
		q.Push(v)
		refs = append(refs, ref)
	}
	q.Pop()
	q.Pop()
	q.Pop()
	check.Released(t, refs[:3]...)
	check.True(t, refs[5].Value() != nil, "the values still in the queue to stay alive")
	q.Clear()
	check.Released(t, refs...)
	runtime.KeepAlive(q)
}

func TestAnEmptiedQueueHoldsNoReferences(t *testing.T) {
	defer check.Recover(t)
	// Pop moves the last value to the front. Its old slot, past the end of
	// the slice now, must not go on referring to it.
	q := pqueue.NewFunc(func(a, b *check.Tracked) int { return cmp.Compare(a.ID, b.ID) })
	var refs []check.Ref
	for i := range 6 {
		v, ref := check.Track(i)
		q.Push(v)
		refs = append(refs, ref)
	}
	for !q.IsEmpty() {
		q.Pop()
	}
	check.Released(t, refs...)
	runtime.KeepAlive(q)
}

// ---- clone --------------------------------------------------------------

func TestCloneIsIndependent(t *testing.T) {
	defer check.Recover(t)
	a := pqueue.NewFunc(largestFirst, 5, 3, 8)
	b := a.Clone()
	b.Push(10)
	a.Push(1)
	check.Equal(t, a.Len(), 4)
	check.Values(t, drain(b), []int{10, 8, 5, 3}) // the clone keeps the order
	check.Values(t, drain(a), []int{8, 5, 3, 1})
}

func TestPopOnACloneLeavesTheOriginal(t *testing.T) {
	defer check.Recover(t)
	// Pop rearranges the array in place: it must be the clone's own array.
	for n := range 20 {
		a := pqueue.New[int]()
		var want []int
		for i := range n {
			a.Push(n - 1 - i)
			want = append(want, i)
		}
		b := a.Clone()
		check.Values(t, drain(b), want)
		check.Values(t, drain(a), want)
	}
}

func TestCloneOfEmptyQueue(t *testing.T) {
	defer check.Recover(t)
	a := pqueue.New[int]()
	b := a.Clone()
	check.True(t, b.IsEmpty(), "an empty clone")
	b.Push(1)
	check.True(t, a.IsEmpty(), "the original to stay empty")
}
