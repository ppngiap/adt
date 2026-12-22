// Package hashtable_test tests the HashTable ADT through its exported API
// only. A Go map serves as the model the table is checked against.
package hashtable_test

import (
	"maps"
	"math"
	"math/rand/v2"
	"runtime"
	"strconv"
	"testing"

	"github.com/ppngiap/adt/go/common/check"
	"github.com/ppngiap/adt/go/hashtable"
)

// ---- helpers ------------------------------------------------------------

// Hash functions that make keys collide on purpose.
func allCollide(int) uint64 { return 0 }
func mod7(key int) uint64   { return uint64(key) % 7 }
func hugeHash(k int) uint64 { return math.MaxUint64 - uint64(k) } // int(hash) is negative

// checkLoad checks the load-factor contract.
func checkLoad[K comparable, V any](t *testing.T, table *hashtable.Table[K, V], peak int) {
	t.Helper()
	n, buckets := table.Len(), table.BucketCount()
	check.True(t, n*4 <= buckets*3, "a load factor <= 0.75, not %d entries in %d buckets", n, buckets)
	check.True(t, buckets <= 16*max(1, peak), "fewer buckets than %d for at most %d entries", buckets, peak)
}

// checkTable checks every way of reading the table against want.
func checkTable[K comparable, V comparable](t *testing.T, table *hashtable.Table[K, V], want map[K]V) {
	t.Helper()
	check.Equal(t, table.Len(), len(want))
	check.Equal(t, table.IsEmpty(), len(want) == 0)
	seen := 0
	for k, v := range table.All() {
		seen++
		w, ok := want[k]
		check.True(t, ok, "no entry for key %v", k)
		check.Equal(t, v, w)
	}
	check.Equal(t, seen, len(want)) // each entry once
	for k, v := range want {
		check.Got(table.Get(k)).Is(t, v)
		check.True(t, table.Contains(k), "the table to contain %v", k)
	}
}

// ---- lifecycle ----------------------------------------------------------

func TestNewTableIsEmpty(t *testing.T) {
	defer check.Recover(t)
	table := hashtable.New[int, string]()
	checkTable(t, table, nil)
	check.Got(table.Get(0)).IsNone(t)
	check.Got(table.Remove(0)).IsNone(t)
	check.True(t, !table.Contains(0), "an empty table not to contain 0")
	checkLoad(t, table, 0)
}

// ---- put and look up ----------------------------------------------------

func TestPutNewKeys(t *testing.T) {
	defer check.Recover(t)
	table := hashtable.New[string, int]()
	check.Got(table.Put("one", 1)).IsNone(t)
	check.Got(table.Put("two", 2)).IsNone(t)
	checkTable(t, table, map[string]int{"one": 1, "two": 2})
	check.Got(table.Get("three")).IsNone(t)
	check.True(t, !table.Contains("three"), "the table not to contain three")
}

func TestPutAnExistingKeyReplacesTheValue(t *testing.T) {
	defer check.Recover(t)
	table := hashtable.New[int, string]()
	table.Put(1, "one")
	check.Got(table.Put(1, "uno")).Is(t, "one")
	check.Got(table.Put(1, "eins")).Is(t, "uno")
	checkTable(t, table, map[int]string{1: "eins"})
}

func TestZeroKeysAndValues(t *testing.T) {
	defer check.Recover(t)
	// A zero key is a key, and a stored nil is not the same as no entry.
	table := hashtable.New[string, *int]()
	check.True(t, !table.Contains(""), "the empty key not to be there yet")
	check.Got(table.Put("", nil)).IsNone(t)
	check.True(t, table.Contains(""), "the empty key to be there")
	check.Got(table.Get("")).Is(t, nil)
	check.Got(table.Put("", nil)).Is(t, nil) // replaced
	check.Got(table.Remove("")).Is(t, nil)
	check.Got(table.Remove("")).IsNone(t)
}

func TestStructKeys(t *testing.T) {
	defer check.Recover(t)
	type point struct{ x, y int }
	table := hashtable.New[point, string]()
	table.Put(point{1, 2}, "a")
	table.Put(point{2, 1}, "b")
	check.Got(table.Get(point{1, 2})).Is(t, "a")
	check.Got(table.Get(point{2, 1})).Is(t, "b")
	check.Got(table.Get(point{0, 0})).IsNone(t)
}

func TestRemove(t *testing.T) {
	defer check.Recover(t)
	table := hashtable.New[int, int]()
	want := map[int]int{}
	for k := range 10 {
		table.Put(k, k*100)
		want[k] = k * 100
	}
	check.Got(table.Remove(3)).Is(t, 300)
	check.Got(table.Remove(3)).IsNone(t) // already gone
	check.Got(table.Remove(42)).IsNone(t)
	check.Got(table.Get(3)).IsNone(t)
	delete(want, 3)
	checkTable(t, table, want)
}

func TestRemoveEverythingThenReuse(t *testing.T) {
	defer check.Recover(t)
	table := hashtable.New[int, int]()
	for k := range 100 {
		table.Put(k, k)
	}
	for k := range 100 {
		check.Got(table.Remove(k)).Is(t, k)
	}
	checkTable(t, table, nil)
	checkLoad(t, table, 100)
	want := map[int]int{}
	for k := range 100 {
		check.Got(table.Put(k, -k)).IsNone(t)
		want[k] = -k
	}
	checkTable(t, table, want)
}

func TestAllStopsWhenTheLoopDoes(t *testing.T) {
	defer check.Recover(t)
	for _, hash := range []func(int) uint64{allCollide, mod7} {
		table := hashtable.NewFunc[int, int](hash)
		for k := range 20 {
			table.Put(k, k)
		}
		for stop := 1; stop <= 20; stop++ {
			seen := map[int]bool{}
			for k := range table.All() {
				seen[k] = true
				if len(seen) == stop {
					break
				}
			}
			check.Equal(t, len(seen), stop)
		}
	}
}

// ---- growth -------------------------------------------------------------

func TestGrowsAndKeepsEveryEntry(t *testing.T) {
	defer check.Recover(t)
	const n = 10_000
	table := hashtable.New[int, int]()
	for k := range n {
		check.Got(table.Put(k, k+1)).IsNone(t)
		checkLoad(t, table, k+1)
	}
	check.Equal(t, table.Len(), n)
	for k := range n {
		check.Got(table.Get(k)).Is(t, k+1)
	}
}

func TestChurnDoesNotGrowWithoutBound(t *testing.T) {
	defer check.Recover(t)
	// Never more than 9 entries, but 100,000 different keys come and go:
	// tombstones must not pile up and force the table to keep growing.
	const window = 8
	table := hashtable.New[int, int]()
	for k := range 100_000 {
		table.Put(k, k)
		if k >= window {
			check.Got(table.Remove(k-window)).Is(t, k-window)
		}
		checkLoad(t, table, window+1)
	}
	check.Equal(t, table.Len(), window)
}

// ---- collisions ---------------------------------------------------------

func TestAllKeysColliding(t *testing.T) {
	defer check.Recover(t)
	table := hashtable.NewFunc[int, int](allCollide)
	want := map[int]int{}
	for k := range 200 {
		check.Got(table.Put(k, k*3)).IsNone(t)
		want[k] = k * 3
	}
	checkTable(t, table, want)
	for k := 0; k < 200; k += 2 {
		check.Got(table.Remove(k)).Is(t, k*3)
		delete(want, k)
	}
	checkTable(t, table, want)
	check.Got(table.Get(0)).IsNone(t)
}

func TestPutAfterRemovingAnEarlierCollidingKey(t *testing.T) {
	defer check.Recover(t)
	// With open addressing, 2 sits after 1 in the probe run. Once 1 is
	// removed, putting 2 again must find the 2 that is there, not stop at
	// the first free slot and add a second one.
	table := hashtable.NewFunc[int, string](allCollide)
	table.Put(1, "a")
	table.Put(2, "b")
	check.Got(table.Remove(1)).Is(t, "a")
	check.Got(table.Put(2, "c")).Is(t, "b")
	check.Equal(t, table.Len(), 1)
	check.Got(table.Remove(2)).Is(t, "c")
	check.Got(table.Get(2)).IsNone(t) // no second 2 left behind
	check.True(t, table.IsEmpty(), "an empty table")
}

func TestHashesAboveMaxInt(t *testing.T) {
	defer check.Recover(t)
	// int(hash) % n would be a negative index for these.
	table := hashtable.NewFunc[int, int](hugeHash)
	want := map[int]int{}
	for k := range 100 {
		table.Put(k, k)
		want[k] = k
	}
	checkTable(t, table, want)
}

func TestRandomOperationsMatchAMap(t *testing.T) {
	defer check.Recover(t)
	for name, newTable := range map[string]func() *hashtable.Table[int, int]{
		"good hash":       hashtable.New[int, int],
		"many collisions": func() *hashtable.Table[int, int] { return hashtable.NewFunc[int, int](mod7) },
	} {
		t.Run(name, func(t *testing.T) {
			defer check.Recover(t)
			table := newTable()
			model := map[int]int{}
			peak := 0
			rng := rand.New(rand.NewPCG(2024, 0)) // fixed seed
			for range 20_000 {
				k, v := rng.IntN(300), rng.IntN(1000)
				old, found := model[k]
				var got check.Result[int]
				switch op := rng.IntN(6); {
				case op < 3:
					got = check.Got(table.Put(k, v))
					model[k] = v
				case op < 5:
					got = check.Got(table.Remove(k))
					delete(model, k)
				default:
					got = check.Got(table.Get(k))
				}
				if found {
					got.Is(t, old)
				} else {
					got.IsNone(t)
				}
				peak = max(peak, len(model))
				check.Equal(t, table.Len(), len(model))
				checkLoad(t, table, peak)
			}
			checkTable(t, table, model)
		})
	}
}

// ---- clear and memory ---------------------------------------------------

func TestClearKeepsTheTableUsable(t *testing.T) {
	defer check.Recover(t)
	table := hashtable.NewFunc[int, int](mod7)
	for k := range 20 {
		table.Put(k, k)
	}
	table.Clear()
	checkTable(t, table, nil)
	check.Got(table.Get(5)).IsNone(t)
	checkLoad(t, table, 20)
	table.Clear() // clearing an empty table is fine
	table.Put(5, 50)
	checkTable(t, table, map[int]int{5: 50})
}

func TestRemovedEntriesAreLetGo(t *testing.T) {
	defer check.Recover(t)
	// Watches the keys as well as the values.
	table := hashtable.New[*check.Tracked, *check.Tracked]()
	var keys []*check.Tracked
	var keyRefs, valueRefs []check.Ref
	for i := range 6 {
		k, kr := check.Track(i)
		v, vr := check.Track(100 + i)
		table.Put(k, v)
		keys = append(keys, k)
		keyRefs, valueRefs = append(keyRefs, kr), append(valueRefs, vr)
	}
	table.Remove(keys[0])
	replacement, _ := check.Track(200)
	table.Put(keys[1], replacement)
	clear(keys) // our own references
	check.Released(t, keyRefs[0], valueRefs[0], valueRefs[1])
	check.True(t, valueRefs[2].Value() != nil, "the values still in the table to stay alive")
	table.Clear()
	check.Released(t, keyRefs...)
	check.Released(t, valueRefs...)
	runtime.KeepAlive(table)
}

// ---- clone --------------------------------------------------------------

func TestCloneIsIndependent(t *testing.T) {
	defer check.Recover(t)
	a := hashtable.NewFunc[int, string](mod7)
	want := map[int]string{}
	for k := range 30 {
		a.Put(k, strconv.Itoa(k))
		want[k] = strconv.Itoa(k)
	}
	b := a.Clone()
	checkTable(t, b, want)
	changed := maps.Clone(want)
	b.Put(100, "new")
	changed[100] = "new"
	b.Remove(0)
	delete(changed, 0)
	b.Put(1, "changed")
	changed[1] = "changed"
	checkTable(t, a, want)
	checkTable(t, b, changed)
	a.Clear()
	checkTable(t, b, changed)
}

func TestCloneHashesAlike(t *testing.T) {
	defer check.Recover(t)
	// The clone must keep the seed New chose, or it can't find its entries.
	a := hashtable.New[string, int]()
	want := map[string]int{}
	for i := range 100 {
		a.Put(strconv.Itoa(i), i)
		want[strconv.Itoa(i)] = i
	}
	b := a.Clone()
	checkTable(t, b, want)
	check.Got(b.Put("7", 70)).Is(t, 7)
	check.Equal(t, b.Len(), 100)
}

func TestCloneOfEmptyTable(t *testing.T) {
	defer check.Recover(t)
	a := hashtable.New[string, int]()
	b := a.Clone()
	checkTable(t, b, nil)
	b.Put("x", 1)
	check.True(t, a.IsEmpty(), "the original to stay empty")
}
