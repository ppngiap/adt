// Package queue_test tests the Queue ADT through its exported API only. A
// slice serves as the model the queue is checked against.
package queue_test

import (
	"math/rand/v2"
	"runtime"
	"testing"

	"github.com/ppngiap/adt/go/common/check"
	"github.com/ppngiap/adt/go/queue"
)

// ---- helpers ------------------------------------------------------------

func makeQueue[T any](values ...T) *queue.Queue[T] {
	q := queue.New[T]()
	for _, v := range values {
		q.Enqueue(v)
	}
	return q
}

// drain dequeues every value and returns them in the order they came out.
func drain[T any](q *queue.Queue[T]) []T {
	var out []T
	for {
		v, ok := q.Dequeue()
		if !ok {
			return out
		}
		out = append(out, v)
	}
}

// ---- lifecycle ----------------------------------------------------------

func TestNewQueueIsEmpty(t *testing.T) {
	defer check.Recover(t)
	q := queue.New[int]()
	check.Equal(t, q.Len(), 0)
	check.True(t, q.IsEmpty(), "an empty queue")
	check.Got(q.Peek()).IsNone(t)
}

func TestQueuesAreIndependent(t *testing.T) {
	defer check.Recover(t)
	a, b := queue.New[int](), queue.New[int]()
	a.Enqueue(1)
	check.True(t, b.IsEmpty(), "no state shared between two queues")
}

// ---- enqueue, peek, dequeue ---------------------------------------------

func TestEnqueueOneThenPeekAndDequeue(t *testing.T) {
	defer check.Recover(t)
	q := makeQueue(42)
	check.Equal(t, q.Len(), 1)
	check.True(t, !q.IsEmpty(), "a queue that is not empty")
	check.Got(q.Peek()).Is(t, 42)
	check.Equal(t, q.Len(), 1) // Peek does not remove
	check.Got(q.Dequeue()).Is(t, 42)
	check.True(t, q.IsEmpty(), "an empty queue")
}

func TestDequeueReturnsFirstInFirstOut(t *testing.T) {
	defer check.Recover(t)
	q := queue.New[int]()
	for i := 1; i <= 5; i++ {
		q.Enqueue(i)
		check.Got(q.Peek()).Is(t, 1) // the front stays the first
	}
	check.Equal(t, q.Len(), 5)
	check.Values(t, drain(q), []int{1, 2, 3, 4, 5})
}

func TestDequeueAndPeekOnEmptyQueue(t *testing.T) {
	defer check.Recover(t)
	q := queue.New[string]()
	check.Got(q.Dequeue()).IsNone(t)
	check.Got(q.Peek()).IsNone(t)
	check.Equal(t, q.Len(), 0)
}

func TestInterleavedOperationsKeepOrder(t *testing.T) {
	defer check.Recover(t)
	q := makeQueue(1, 2)
	check.Got(q.Dequeue()).Is(t, 1)
	q.Enqueue(3)
	check.Got(q.Peek()).Is(t, 2)
	check.Got(q.Dequeue()).Is(t, 2)
	check.Got(q.Dequeue()).Is(t, 3)
	check.Got(q.Dequeue()).IsNone(t)
	q.Enqueue(4) // a linked list must have reset its last pointer
	q.Enqueue(5)
	check.Values(t, drain(q), []int{4, 5})
}

func TestZeroValuesAreValues(t *testing.T) {
	defer check.Recover(t)
	// Only ok tells a stored nil from an empty queue.
	q := makeQueue[*int](nil, nil)
	check.Equal(t, q.Len(), 2)
	check.Got(q.Peek()).Is(t, nil)
	check.Got(q.Dequeue()).Is(t, nil)
	check.Got(q.Dequeue()).Is(t, nil)
	check.Got(q.Dequeue()).IsNone(t)
}

func TestSteadyStateKeepsOrder(t *testing.T) {
	defer check.Recover(t)
	// Two in, one out, many times: a ring buffer wraps around again and
	// again while it grows.
	q := queue.New[int]()
	in, out := 0, 0
	for range 1000 {
		q.Enqueue(in)
		q.Enqueue(in + 1)
		in += 2
		check.Got(q.Dequeue()).Is(t, out)
		out++
		check.Got(q.Peek()).Is(t, out)
	}
	check.Equal(t, q.Len(), 1000)
}

func TestEveryOffsetAndFill(t *testing.T) {
	defer check.Recover(t)
	// Moves the front to each offset, then adds 1..40 values, so a ring
	// buffer grows while it is wrapped at every possible point.
	for offset := range 40 {
		for fill := 1; fill <= 40; fill++ {
			q := queue.New[int]()
			for i := range offset {
				q.Enqueue(i)
			}
			for i := range offset {
				check.Got(q.Dequeue()).Is(t, i)
			}
			var want []int
			for i := range fill {
				q.Enqueue(100 + i)
				want = append(want, 100+i)
			}
			check.Equal(t, q.Len(), fill)
			check.Values(t, drain(q), want)
		}
	}
}

func TestManyValues(t *testing.T) {
	defer check.Recover(t)
	const n = 100_000
	q := queue.New[int]()
	for i := range n {
		q.Enqueue(i)
	}
	check.Equal(t, q.Len(), n)
	for i := range n {
		check.Got(q.Dequeue()).Is(t, i)
	}
	check.True(t, q.IsEmpty(), "an empty queue")
}

func TestRandomOperationsMatchASlice(t *testing.T) {
	defer check.Recover(t)
	q := queue.New[int]()
	var model []int
	rng := rand.New(rand.NewPCG(2024, 0)) // fixed seed: every run is the same
	for range 20_000 {
		if len(model) == 0 || rng.IntN(20) < 11 {
			v := rng.IntN(1000)
			q.Enqueue(v)
			model = append(model, v)
		} else {
			check.Got(q.Peek()).Is(t, model[0])
			check.Got(q.Dequeue()).Is(t, model[0])
			model = model[1:]
		}
		check.Equal(t, q.Len(), len(model))
		check.Equal(t, q.IsEmpty(), len(model) == 0)
	}
	check.Values(t, drain(q), model)
}

// ---- clear --------------------------------------------------------------

func TestClearKeepsTheQueueUsable(t *testing.T) {
	defer check.Recover(t)
	q := queue.New[int]()
	for i := range 10 {
		q.Enqueue(i)
	}
	for range 7 {
		q.Dequeue()
	}
	q.Clear()
	check.True(t, q.IsEmpty(), "an empty queue")
	check.Got(q.Peek()).IsNone(t)
	q.Clear() // clearing an empty queue is fine
	for i := 20; i < 25; i++ {
		q.Enqueue(i)
	}
	check.Values(t, drain(q), []int{20, 21, 22, 23, 24})
}

// ---- memory -------------------------------------------------------------

func TestDequeueLetsGoOfTheValue(t *testing.T) {
	defer check.Recover(t)
	q := queue.New[*check.Tracked]()
	var refs []check.Ref
	for i := range 4 {
		v, ref := check.Track(i)
		q.Enqueue(v)
		refs = append(refs, ref)
	}
	q.Dequeue()
	q.Dequeue()
	check.Released(t, refs[:2]...)
	check.True(t, refs[3].Value() != nil, "the values still in the queue to stay alive")
	runtime.KeepAlive(q)
}

func TestClearLetsGoOfTheValues(t *testing.T) {
	defer check.Recover(t)
	q := queue.New[*check.Tracked]()
	var refs []check.Ref
	for i := range 4 {
		v, ref := check.Track(i)
		q.Enqueue(v)
		refs = append(refs, ref)
	}
	q.Clear()
	check.Released(t, refs...)
	runtime.KeepAlive(q)
}

// ---- clone --------------------------------------------------------------

func TestCloneIsIndependent(t *testing.T) {
	defer check.Recover(t)
	a := makeQueue(1, 2)
	b := a.Clone()
	check.Equal(t, b.Len(), 2)
	b.Enqueue(3)
	a.Enqueue(4)
	check.Values(t, drain(b), []int{1, 2, 3})
	check.Values(t, drain(a), []int{1, 2, 4})
}

func TestCloneOfAWrappedQueue(t *testing.T) {
	defer check.Recover(t)
	// Clones at every offset and size, so a ring buffer has its front in the
	// middle of the array, and is wrapped, in many of them.
	for offset := range 20 {
		for n := range 20 {
			a := queue.New[int]()
			for i := range offset {
				a.Enqueue(i)
				a.Dequeue()
			}
			var want []int
			for i := range n {
				a.Enqueue(i)
				want = append(want, i)
			}
			b := a.Clone()
			a.Enqueue(100)
			b.Enqueue(200)
			check.Values(t, drain(a), append(want, 100))
			check.Values(t, drain(b), append(want, 200))
		}
	}
}

func TestCloneOfEmptyQueue(t *testing.T) {
	defer check.Recover(t)
	a := queue.New[int]()
	b := a.Clone()
	check.True(t, b.IsEmpty(), "an empty clone")
	b.Enqueue(1)
	check.True(t, a.IsEmpty(), "the original to stay empty")
}
