// Package stack_test tests the Stack ADT through its exported API only. A
// slice serves as the model the stack is checked against.
package stack_test

import (
	"math/rand/v2"
	"runtime"
	"testing"

	"github.com/ppngiap/adt/go/common/check"
	"github.com/ppngiap/adt/go/stack"
)

// ---- helpers ------------------------------------------------------------

// makeStack pushes the values in order: the last one ends up on top.
func makeStack[T any](values ...T) *stack.Stack[T] {
	s := stack.New[T]()
	for _, v := range values {
		s.Push(v)
	}
	return s
}

// drain pops every value and returns them in the order they came out.
func drain[T any](s *stack.Stack[T]) []T {
	var out []T
	for {
		v, ok := s.Pop()
		if !ok {
			return out
		}
		out = append(out, v)
	}
}

// ---- lifecycle ----------------------------------------------------------

func TestNewStackIsEmpty(t *testing.T) {
	defer check.Recover(t)
	s := stack.New[int]()
	check.Equal(t, s.Len(), 0)
	check.True(t, s.IsEmpty(), "an empty stack")
	check.Got(s.Peek()).IsNone(t)
}

func TestStacksAreIndependent(t *testing.T) {
	defer check.Recover(t)
	a, b := stack.New[int](), stack.New[int]()
	a.Push(1)
	check.True(t, b.IsEmpty(), "no state shared between two stacks")
}

// ---- push, peek, pop ----------------------------------------------------

func TestPushOneThenPeekAndPop(t *testing.T) {
	defer check.Recover(t)
	s := makeStack(42)
	check.Equal(t, s.Len(), 1)
	check.True(t, !s.IsEmpty(), "a stack that is not empty")
	check.Got(s.Peek()).Is(t, 42)
	check.Equal(t, s.Len(), 1) // Peek does not remove
	check.Got(s.Pop()).Is(t, 42)
	check.True(t, s.IsEmpty(), "an empty stack")
}

func TestPopReturnsLastInFirstOut(t *testing.T) {
	defer check.Recover(t)
	s := stack.New[int]()
	for i := 1; i <= 5; i++ {
		s.Push(i)
		check.Got(s.Peek()).Is(t, i)
	}
	check.Equal(t, s.Len(), 5)
	check.Values(t, drain(s), []int{5, 4, 3, 2, 1})
}

func TestPopAndPeekOnEmptyStack(t *testing.T) {
	defer check.Recover(t)
	s := stack.New[string]()
	check.Got(s.Pop()).IsNone(t)
	check.Got(s.Peek()).IsNone(t)
	check.Equal(t, s.Len(), 0)
}

func TestPopUntilEmptyThenPushAgain(t *testing.T) {
	defer check.Recover(t)
	s := makeStack(1, 2)
	check.Values(t, drain(s), []int{2, 1})
	check.Got(s.Pop()).IsNone(t)
	s.Push(3)
	check.Got(s.Peek()).Is(t, 3)
	check.Equal(t, s.Len(), 1)
}

func TestZeroValuesAreValues(t *testing.T) {
	defer check.Recover(t)
	// Only ok tells a stored nil from an empty stack.
	s := makeStack[*int](nil, nil)
	check.Equal(t, s.Len(), 2)
	check.Got(s.Peek()).Is(t, nil)
	check.Got(s.Pop()).Is(t, nil)
	check.Got(s.Pop()).Is(t, nil)
	check.Got(s.Pop()).IsNone(t)
}

func TestStructValues(t *testing.T) {
	defer check.Recover(t)
	type point struct{ x, y int }
	s := makeStack(point{1, 2}, point{3, 4})
	check.Values(t, drain(s), []point{{3, 4}, {1, 2}})
}

func TestManyValues(t *testing.T) {
	defer check.Recover(t)
	const n = 100_000
	s := stack.New[int]()
	for i := range n {
		s.Push(i)
	}
	check.Equal(t, s.Len(), n)
	for i := n - 1; i >= 0; i-- {
		check.Got(s.Pop()).Is(t, i)
	}
	check.True(t, s.IsEmpty(), "an empty stack")
}

func TestRandomOperationsMatchASlice(t *testing.T) {
	defer check.Recover(t)
	s := stack.New[int]()
	var model []int
	rng := rand.New(rand.NewPCG(2024, 0)) // fixed seed: every run is the same
	for range 20_000 {
		if len(model) == 0 || rng.IntN(3) != 0 {
			v := rng.IntN(1000)
			s.Push(v)
			model = append(model, v)
		} else {
			top := model[len(model)-1]
			check.Got(s.Peek()).Is(t, top)
			check.Got(s.Pop()).Is(t, top)
			model = model[:len(model)-1]
		}
		check.Equal(t, s.Len(), len(model))
		check.Equal(t, s.IsEmpty(), len(model) == 0)
	}
}

// ---- clear --------------------------------------------------------------

func TestClearKeepsTheStackUsable(t *testing.T) {
	defer check.Recover(t)
	s := makeStack(1, 2, 3)
	s.Clear()
	check.True(t, s.IsEmpty(), "an empty stack")
	check.Got(s.Peek()).IsNone(t)
	s.Clear() // clearing an empty stack is fine
	s.Push(8)
	s.Push(9)
	check.Values(t, drain(s), []int{9, 8})
}

// ---- memory -------------------------------------------------------------

func TestPopLetsGoOfTheValue(t *testing.T) {
	defer check.Recover(t)
	s := stack.New[*check.Tracked]()
	var refs []check.Ref
	for i := range 4 {
		v, ref := check.Track(i)
		s.Push(v)
		refs = append(refs, ref)
	}
	s.Pop()
	s.Pop()
	check.Released(t, refs[2:]...)
	check.True(t, refs[0].Value() != nil, "the values still on the stack to stay alive")
	runtime.KeepAlive(s)
}

func TestClearLetsGoOfTheValues(t *testing.T) {
	defer check.Recover(t)
	s := stack.New[*check.Tracked]()
	var refs []check.Ref
	for i := range 4 {
		v, ref := check.Track(i)
		s.Push(v)
		refs = append(refs, ref)
	}
	s.Clear()
	check.Released(t, refs...)
	runtime.KeepAlive(s)
}

// ---- clone --------------------------------------------------------------

func TestCloneIsIndependent(t *testing.T) {
	defer check.Recover(t)
	a := makeStack(1, 2)
	b := a.Clone()
	check.Equal(t, b.Len(), 2)
	b.Push(3)
	check.Got(a.Pop()).Is(t, 2)
	check.Values(t, drain(b), []int{3, 2, 1})
	check.Values(t, drain(a), []int{1})
}

func TestCloneSharesNoSpareCapacity(t *testing.T) {
	defer check.Recover(t)
	// If the clone copied only the slice header, both stacks would append
	// into the same array and overwrite each other's values.
	for n := range 20 {
		a := stack.New[int]()
		for i := range n {
			a.Push(i)
		}
		b := a.Clone()
		a.Push(100)
		b.Push(200)
		check.Got(a.Pop()).Is(t, 100)
		check.Got(b.Pop()).Is(t, 200)
	}
}

func TestCloneOfEmptyStack(t *testing.T) {
	defer check.Recover(t)
	a := stack.New[int]()
	b := a.Clone()
	check.True(t, b.IsEmpty(), "an empty clone")
	b.Push(1)
	check.True(t, a.IsEmpty(), "the original to stay empty")
}
