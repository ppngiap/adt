// Package dlist_test tests the DList ADT through its exported API only. A
// slice serves as the model the list is checked against. checkList reads the
// list in both directions, so a broken prev link shows as well as a broken
// next link.
package dlist_test

import (
	"math/rand/v2"
	"runtime"
	"slices"
	"testing"

	"github.com/ppngiap/adt/go/common/check"
	"github.com/ppngiap/adt/go/dlist"
)

// ---- helpers ------------------------------------------------------------

func makeList[T any](values ...T) *dlist.List[T] {
	l := dlist.New[T]()
	for _, v := range values {
		l.PushBack(v)
	}
	return l
}

// checkList checks every way of reading the list against want.
func checkList[T comparable](t *testing.T, l *dlist.List[T], want ...T) {
	t.Helper()
	check.Values(t, slices.Collect(l.All()), want)
	backward := slices.Clone(want)
	slices.Reverse(backward)
	check.Values(t, slices.Collect(l.Backward()), backward)
	check.Equal(t, l.Len(), len(want))
	check.Equal(t, l.IsEmpty(), len(want) == 0)
	for i, v := range want {
		check.Got(l.Get(i)).Is(t, v)
	}
	check.Got(l.Get(-1)).IsNone(t)
	check.Got(l.Get(len(want))).IsNone(t)
	if len(want) == 0 {
		check.Got(l.Front()).IsNone(t)
		check.Got(l.Back()).IsNone(t)
	} else {
		check.Got(l.Front()).Is(t, want[0])
		check.Got(l.Back()).Is(t, want[len(want)-1])
	}
}

// ---- lifecycle ----------------------------------------------------------

func TestNewListIsEmpty(t *testing.T) {
	defer check.Recover(t)
	checkList(t, dlist.New[int]())
}

func TestListsAreIndependent(t *testing.T) {
	defer check.Recover(t)
	a, b := dlist.New[int](), dlist.New[int]()
	a.PushBack(1)
	checkList(t, b)
}

// ---- adding -------------------------------------------------------------

func TestPushFront(t *testing.T) {
	defer check.Recover(t)
	l := dlist.New[int]()
	for i := 1; i <= 4; i++ {
		l.PushFront(i)
		check.Got(l.Front()).Is(t, i)
		check.Got(l.Back()).Is(t, 1)
	}
	checkList(t, l, 4, 3, 2, 1)
}

func TestPushBack(t *testing.T) {
	defer check.Recover(t)
	l := dlist.New[int]()
	for i := 1; i <= 4; i++ {
		l.PushBack(i)
		check.Got(l.Back()).Is(t, i)
		check.Got(l.Front()).Is(t, 1)
	}
	checkList(t, l, 1, 2, 3, 4)
}

func TestPushFrontThenPushBack(t *testing.T) {
	defer check.Recover(t)
	// The first PushFront must set the tail too.
	l := dlist.New[int]()
	l.PushFront(2)
	l.PushBack(3)
	l.PushFront(1)
	l.PushBack(4)
	checkList(t, l, 1, 2, 3, 4)
}

func TestInsertAtFrontMiddleAndBack(t *testing.T) {
	defer check.Recover(t)
	l := makeList(2, 4)
	check.ErrorIs(t, l.Insert(0, 1), nil)
	check.ErrorIs(t, l.Insert(2, 3), nil)
	check.ErrorIs(t, l.Insert(4, 5), nil) // index Len(): the back
	checkList(t, l, 1, 2, 3, 4, 5)
	l.PushBack(6) // the tail moved with the insert
	checkList(t, l, 1, 2, 3, 4, 5, 6)
}

func TestInsertIntoEmptyList(t *testing.T) {
	defer check.Recover(t)
	l := dlist.New[int]()
	check.ErrorIs(t, l.Insert(0, 7), nil)
	checkList(t, l, 7)
	l.PushBack(8)
	checkList(t, l, 7, 8)
}

func TestInsertOutOfRange(t *testing.T) {
	defer check.Recover(t)
	l := makeList(1, 2)
	check.ErrorIs(t, l.Insert(3, 9), dlist.ErrOutOfRange)
	check.ErrorIs(t, l.Insert(-1, 9), dlist.ErrOutOfRange)
	checkList(t, l, 1, 2)
	empty := dlist.New[int]()
	check.ErrorIs(t, empty.Insert(1, 9), dlist.ErrOutOfRange)
	checkList(t, empty)
}

// ---- removing -----------------------------------------------------------

func TestPopFront(t *testing.T) {
	defer check.Recover(t)
	l := makeList(1, 2, 3)
	check.Got(l.PopFront()).Is(t, 1)
	checkList(t, l, 2, 3)
	check.Got(l.PopFront()).Is(t, 2)
	check.Got(l.PopFront()).Is(t, 3)
	check.Got(l.PopFront()).IsNone(t)
	checkList(t, l)
}

func TestPopBack(t *testing.T) {
	defer check.Recover(t)
	l := makeList(1, 2, 3)
	check.Got(l.PopBack()).Is(t, 3)
	checkList(t, l, 1, 2)
	l.PushBack(4) // links after the new tail
	checkList(t, l, 1, 2, 4)
	check.Got(l.PopBack()).Is(t, 4)
	check.Got(l.PopBack()).Is(t, 2)
	check.Got(l.PopBack()).Is(t, 1)
	check.Got(l.PopBack()).IsNone(t)
	checkList(t, l)
}

func TestEmptiedListIsUsableAgain(t *testing.T) {
	defer check.Recover(t)
	// However the last value goes, a stale head or tail must not be used.
	empty := map[string]func(l *dlist.List[int]){
		"PopFront": func(l *dlist.List[int]) { l.PopFront() },
		"PopBack":  func(l *dlist.List[int]) { l.PopBack() },
		"Remove":   func(l *dlist.List[int]) { l.Remove(0) },
		"Clear":    func(l *dlist.List[int]) { l.Clear() },
	}
	for name, f := range empty {
		t.Run(name, func(t *testing.T) {
			defer check.Recover(t)
			l := makeList(1)
			f(l)
			checkList(t, l)
			l.PushBack(2)
			l.PushBack(3)
			checkList(t, l, 2, 3)
			l.Clear()
			l.PushFront(4)
			checkList(t, l, 4)
		})
	}
}

func TestRemoveFirstMiddleAndLast(t *testing.T) {
	defer check.Recover(t)
	l := makeList(1, 2, 3, 4, 5)
	check.Got(l.Remove(0)).Is(t, 1)
	checkList(t, l, 2, 3, 4, 5)
	check.Got(l.Remove(1)).Is(t, 3)
	checkList(t, l, 2, 4, 5)
	check.Got(l.Remove(2)).Is(t, 5)
	checkList(t, l, 2, 4)
	l.PushBack(6) // the tail moved with the remove
	checkList(t, l, 2, 4, 6)
}

func TestRemoveOutOfRange(t *testing.T) {
	defer check.Recover(t)
	l := makeList(1, 2)
	check.Got(l.Remove(2)).IsNone(t)
	check.Got(l.Remove(-1)).IsNone(t)
	checkList(t, l, 1, 2)
	check.Got(dlist.New[int]().Remove(0)).IsNone(t)
}

// ---- reading and changing in place --------------------------------------

func TestSet(t *testing.T) {
	defer check.Recover(t)
	l := makeList(1, 2, 3)
	check.ErrorIs(t, l.Set(0, 10), nil)
	check.ErrorIs(t, l.Set(2, 30), nil)
	check.ErrorIs(t, l.Set(3, 40), dlist.ErrOutOfRange)
	check.ErrorIs(t, l.Set(-1, 40), dlist.ErrOutOfRange)
	checkList(t, l, 10, 2, 30)
}

func TestFindReturnsTheFirstMatch(t *testing.T) {
	defer check.Recover(t)
	l := makeList("a", "b", "c", "b")
	check.Got(dlist.Find(l, "a")).Is(t, 0)
	check.Got(dlist.Find(l, "b")).Is(t, 1) // not 3
	check.Got(dlist.Find(l, "c")).Is(t, 2)
	check.Got(dlist.Find(l, "d")).IsNone(t)
	check.Got(dlist.Find(dlist.New[string](), "a")).IsNone(t)
}

func TestZeroValuesAreValues(t *testing.T) {
	defer check.Recover(t)
	l := makeList[*int](nil, nil)
	checkList(t, l, nil, nil)
	check.Got(l.PopFront()).Is(t, nil)
	check.Got(l.PopBack()).Is(t, nil)
	check.Got(l.PopBack()).IsNone(t)
}

func TestAllCanRunTwice(t *testing.T) {
	defer check.Recover(t)
	l := makeList(1, 2, 3)
	seq := l.All()
	check.Values(t, slices.Collect(seq), []int{1, 2, 3})
	check.Values(t, slices.Collect(seq), []int{1, 2, 3}) // from the front again
	back := l.Backward()
	check.Values(t, slices.Collect(back), []int{3, 2, 1})
	check.Values(t, slices.Collect(back), []int{3, 2, 1})
}

func TestAllStopsWhenTheLoopDoes(t *testing.T) {
	defer check.Recover(t)
	l := makeList(1, 2, 3, 4)
	for stop := 1; stop <= 4; stop++ {
		var seen []int
		for v := range l.All() {
			seen = append(seen, v)
			if v == stop {
				break
			}
		}
		check.Equal(t, len(seen), stop)
	}
}

func TestBackwardStopsWhenTheLoopDoes(t *testing.T) {
	defer check.Recover(t)
	l := makeList(1, 2, 3, 4)
	for stop := 1; stop <= 4; stop++ {
		var seen []int
		for v := range l.Backward() {
			seen = append(seen, v)
			if v == stop {
				break
			}
		}
		check.Equal(t, len(seen), 5-stop)
	}
}

func TestEveryPosition(t *testing.T) {
	defer check.Recover(t)
	// Positions in the back half are reached from the tail.
	for n := range 11 {
		var values []int
		for i := range n {
			values = append(values, i)
		}
		for i := range n + 1 {
			l := makeList(values...)
			check.ErrorIs(t, l.Insert(i, -1), nil)
			checkList(t, l, slices.Insert(slices.Clone(values), i, -1)...)
			check.ErrorIs(t, l.Set(i, -2), nil)
			check.Got(l.Remove(i)).Is(t, -2)
			checkList(t, l, values...)
		}
	}
}

func TestNestedLoops(t *testing.T) {
	defer check.Recover(t)
	l := makeList(1, 2, 3)
	sum := 0
	for a := range l.All() {
		for b := range l.All() {
			sum += a * b
		}
	}
	check.Equal(t, sum, 36)
}

// ---- the whole list -----------------------------------------------------

func TestPopBackMany(t *testing.T) {
	defer check.Recover(t)
	const n = 100_000
	l := dlist.New[int]()
	for i := range n {
		l.PushFront(i)
	}
	for i := range n {
		check.Got(l.PopBack()).Is(t, i) // O(1) each
	}
	checkList(t, l)
}

func TestReverse(t *testing.T) {
	defer check.Recover(t)
	empty := dlist.New[int]()
	empty.Reverse()
	checkList(t, empty)
	one := makeList(1)
	one.Reverse()
	checkList(t, one, 1)
	many := makeList(1, 2, 3, 4, 5)
	many.Reverse()
	checkList(t, many, 5, 4, 3, 2, 1)
	many.PushBack(0) // the tail is now the old head
	many.PushFront(6)
	checkList(t, many, 6, 5, 4, 3, 2, 1, 0)
	many.Reverse()
	checkList(t, many, 0, 1, 2, 3, 4, 5, 6)
}

func TestClearTwice(t *testing.T) {
	defer check.Recover(t)
	l := makeList(1, 2, 3)
	l.Clear()
	l.Clear() // clearing an empty list is fine
	checkList(t, l)
}

func TestManyValues(t *testing.T) {
	defer check.Recover(t)
	const n = 100_000
	l := dlist.New[int]()
	for i := range n {
		l.PushBack(i) // O(1) each: this would take minutes if it walked
	}
	check.Equal(t, l.Len(), n)
	i := 0
	for v := range l.All() {
		check.Equal(t, v, i)
		i++
	}
	for i := range n {
		check.Got(l.PopFront()).Is(t, i)
	}
	checkList(t, l)
}

func TestRandomOperationsMatchASlice(t *testing.T) {
	defer check.Recover(t)
	l := dlist.New[int]()
	var model []int
	rng := rand.New(rand.NewPCG(2024, 0)) // fixed seed: every run is the same
	for range 10_000 {
		v := rng.IntN(100)
		i := rng.IntN(len(model)+3) - 1 // -1 .. len+1: sometimes out of range
		inside := i >= 0 && i < len(model)
		switch op := rng.IntN(9); {
		case op == 0:
			l.PushFront(v)
			model = slices.Insert(model, 0, v)
		case op == 1:
			l.PushBack(v)
			model = append(model, v)
		case op == 2 && (inside || i == len(model)):
			check.ErrorIs(t, l.Insert(i, v), nil)
			model = slices.Insert(model, i, v)
		case op == 2:
			check.ErrorIs(t, l.Insert(i, v), dlist.ErrOutOfRange)
		case op == 3 && len(model) > 0:
			check.Got(l.PopFront()).Is(t, model[0])
			model = slices.Delete(model, 0, 1)
		case op == 4 && len(model) > 0:
			check.Got(l.PopBack()).Is(t, model[len(model)-1])
			model = model[:len(model)-1]
		case op == 5 && inside:
			check.Got(l.Remove(i)).Is(t, model[i])
			model = slices.Delete(model, i, i+1)
		case op == 5:
			check.Got(l.Remove(i)).IsNone(t)
		case op == 6 && inside:
			check.ErrorIs(t, l.Set(i, v), nil)
			model[i] = v
		case op == 7:
			l.Reverse()
			slices.Reverse(model)
		case op == 8 && slices.Contains(model, v):
			check.Got(dlist.Find(l, v)).Is(t, slices.Index(model, v))
		case op == 8:
			check.Got(dlist.Find(l, v)).IsNone(t)
		}
		checkList(t, l, model...)
	}
}

// ---- memory -------------------------------------------------------------

func TestRemovedValuesAreLetGo(t *testing.T) {
	defer check.Recover(t)
	l := dlist.New[*check.Tracked]()
	var refs []check.Ref
	for i := range 6 {
		v, ref := check.Track(i)
		l.PushBack(v)
		refs = append(refs, ref)
	}
	l.PopFront()
	l.PopBack()
	l.Remove(1)
	check.Released(t, refs[0], refs[5], refs[2])
	check.True(t, refs[1].Value() != nil, "the values still in the list to stay alive")
	l.Clear()
	check.Released(t, refs...)
	runtime.KeepAlive(l)
}

func TestTheLastValueIsLetGo(t *testing.T) {
	defer check.Recover(t)
	// A tail pointer left behind would keep the node, and its value, alive.
	l := dlist.New[*check.Tracked]()
	v, front := check.Track(1)
	l.PushBack(v)
	l.PopFront()
	check.Released(t, front)
	v, back := check.Track(2)
	l.PushFront(v)
	l.PopBack()
	check.Released(t, back)
	runtime.KeepAlive(l)
}

// ---- clone --------------------------------------------------------------

func TestCloneIsIndependent(t *testing.T) {
	defer check.Recover(t)
	a := makeList(1, 2, 3)
	b := a.Clone()
	checkList(t, b, 1, 2, 3)
	b.PushBack(4) // the clone has its own tail
	b.PushFront(0)
	check.ErrorIs(t, b.Set(1, 10), nil)
	checkList(t, a, 1, 2, 3)
	checkList(t, b, 0, 10, 2, 3, 4)
	a.Clear()
	checkList(t, b, 0, 10, 2, 3, 4)
}

func TestCloneOfEmptyList(t *testing.T) {
	defer check.Recover(t)
	a := dlist.New[int]()
	b := a.Clone()
	checkList(t, b)
	b.PushBack(1)
	checkList(t, b, 1)
	checkList(t, a)
}
