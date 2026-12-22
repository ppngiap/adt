// Package check holds the small assertions the ADT tests share, on top of
// the standard testing package. A failed check stops that test only.
//
// Every test starts with
//
//	defer check.Recover(t)
//
// because a panic that escapes a Go test ends the whole test program:
// without it, the first stub (or nil dereference) would hide the results of
// all the other tests.
package check

import (
	"errors"
	"fmt"
	"runtime"
	"runtime/debug"
	"testing"
	"weak"
)

// NotImplemented is the value the stubs panic with.
const NotImplemented = "not implemented"

// Recover turns a panic into a failure of this test only. Use it directly
// in a defer statement: recover works nowhere else.
func Recover(t testing.TB) {
	t.Helper()
	switch r := recover(); r {
	case nil:
	case NotImplemented:
		t.Error(NotImplemented)
	default:
		t.Errorf("panic: %v\n%s", r, debug.Stack())
	}
}

// Equal checks that got == want.
func Equal[T comparable](t testing.TB, got, want T) {
	t.Helper()
	if got != want {
		t.Fatalf("got %#v, want %#v", got, want)
	}
}

// True checks that ok holds; format and args say what should have been so.
func True(t testing.TB, ok bool, format string, args ...any) {
	t.Helper()
	if !ok {
		t.Fatalf("want "+format, args...)
	}
}

// ErrorIs checks that errors.Is(err, want); want is nil for "no error".
func ErrorIs(t testing.TB, err, want error) {
	t.Helper()
	if !errors.Is(err, want) {
		t.Fatalf("got error %v, want %v", err, want)
	}
}

// Values checks that got and want hold the same values in the same order.
// A nil slice and an empty one are the same.
func Values[T comparable](t testing.TB, got, want []T) {
	t.Helper()
	for i := range min(len(got), len(want)) {
		if got[i] != want[i] {
			t.Fatalf("at index %d: got %#v, want %#v%s", i, got[i], want[i], both(got, want))
		}
	}
	if len(got) != len(want) {
		t.Fatalf("got %d values, want %d%s", len(got), len(want), both(got, want))
	}
}

// both shows the two slices, if they are short enough to read.
func both[T any](got, want []T) string {
	if len(got) > 40 || len(want) > 40 {
		return ""
	}
	return fmt.Sprintf("\n  got  %v\n  want %v", got, want)
}

// Result is what an operation of the form (value, ok) returned.
type Result[T comparable] struct {
	value T
	ok    bool
}

// Got wraps the two results of such an operation, so they can be checked in
// one line: check.Got(s.Pop()).Is(t, 42).
func Got[T comparable](value T, ok bool) Result[T] {
	return Result[T]{value, ok}
}

// Is checks that the operation returned (want, true).
func (r Result[T]) Is(t testing.TB, want T) {
	t.Helper()
	if !r.ok || r.value != want {
		t.Fatalf("got (%#v, %v), want (%#v, true)", r.value, r.ok, want)
	}
}

// IsNone checks that the operation returned the zero value and false.
func (r Result[T]) IsNone(t testing.TB) {
	t.Helper()
	var zero T
	if r.ok || r.value != zero {
		t.Fatalf("got (%#v, %v), want (%#v, false)", r.value, r.ok, zero)
	}
}

// Tracked is a value whose memory the tests can watch: see Track.
type Tracked struct {
	ID int
	_  [64]byte // too big to share a block with other small values
}

// Ref is a weak pointer: it does not keep its Tracked value alive.
type Ref = weak.Pointer[Tracked]

// Track makes a new value and a weak pointer to it.
func Track(id int) (*Tracked, Ref) {
	v := &Tracked{ID: id}
	return v, weak.Make(v)
}

// Released checks that nothing refers to the values any more, so the
// garbage collector could free them. A container that still holds a removed
// value in an unused slot of its array fails here.
//
// Call runtime.KeepAlive(container) after it: otherwise the container itself
// may be collected, and its values with it.
func Released(t testing.TB, refs ...Ref) {
	t.Helper()
	for _, ref := range refs {
		for range 5 {
			if ref.Value() == nil {
				break
			}
			runtime.GC()
		}
		if v := ref.Value(); v != nil {
			t.Fatalf("value %d was removed, but the container still refers to it, so its memory can't be freed", v.ID)
		}
	}
}
