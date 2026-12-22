//! Tests for the DList ADT. They use only the crate's public API; a `Vec`
//! serves as the model the list is checked against. `check` reads the list
//! from both ends, so a broken `prev` link shows up as well as a broken
//! `next` link.

use dlist::DList;
use std::cell::Cell;
use std::fmt::Debug;
use std::rc::Rc;

// ---- helpers ------------------------------------------------------------

/// Checks every way of reading the list against `expected`.
#[track_caller]
fn check<T: PartialEq + Debug>(list: &DList<T>, expected: &[T]) {
    assert_eq!(list.len(), expected.len(), "len");
    assert_eq!(list.is_empty(), expected.is_empty(), "is_empty");
    assert_eq!(list.iter().collect::<Vec<_>>(), expected.iter().collect::<Vec<_>>(), "iter");
    assert_eq!(
        list.iter().rev().collect::<Vec<_>>(),
        expected.iter().rev().collect::<Vec<_>>(),
        "iter().rev()"
    );
    for (i, v) in expected.iter().enumerate() {
        assert_eq!(list.get(i), Some(v), "get({i})");
    }
    assert_eq!(list.get(expected.len()), None, "get(len)");
    assert_eq!(list.front(), expected.first(), "front");
    assert_eq!(list.back(), expected.last(), "back");
}

fn make_list(values: &[i32]) -> DList<i32> {
    let mut list = DList::new();
    for &v in values {
        list.push_back(v);
    }
    list
}

/// A value that counts how many times it has been dropped.
struct Tracked {
    drops: Rc<Cell<usize>>,
}

impl Drop for Tracked {
    fn drop(&mut self) {
        self.drops.set(self.drops.get() + 1);
    }
}

/// A small fixed pseudo-random generator, so every run is the same.
struct Rng(u64);

impl Rng {
    fn below(&mut self, bound: u64) -> u64 {
        self.0 = self.0.wrapping_mul(6364136223846793005).wrapping_add(1442695040888963407);
        (self.0 >> 33) % bound
    }
}

// ---- lifecycle ----------------------------------------------------------

#[test]
fn new_list_is_empty() {
    let list: DList<i32> = DList::new();
    check(&list, &[]);
    assert_eq!(list.iter().next(), None);
    assert_eq!(list.iter().next_back(), None);
}

#[test]
fn default_is_empty() {
    let list: DList<i32> = DList::default();
    check(&list, &[]);
}

#[test]
fn dropping_a_list_drops_every_value_once() {
    let drops = Rc::new(Cell::new(0));
    {
        let mut list = DList::new();
        for _ in 0..5 {
            list.push_back(Tracked { drops: Rc::clone(&drops) });
        }
        drop(list.remove(2));
        assert_eq!(drops.get(), 1);
    }
    assert_eq!(drops.get(), 5);
}

// ---- adding -------------------------------------------------------------

#[test]
fn push_front_adds_in_reverse_order() {
    let mut list = DList::new();
    for i in 1..=4 {
        list.push_front(i);
        assert_eq!(list.front(), Some(&i));
        assert_eq!(list.back(), Some(&1));
    }
    check(&list, &[4, 3, 2, 1]);
}

#[test]
fn push_back_adds_in_order() {
    let mut list = DList::new();
    for i in 1..=4 {
        list.push_back(i);
        assert_eq!(list.back(), Some(&i));
        assert_eq!(list.front(), Some(&1));
    }
    check(&list, &[1, 2, 3, 4]);
}

#[test]
fn push_front_then_push_back() {
    // The first push_front must also set whatever marks the back.
    let mut list = DList::new();
    list.push_front(2);
    list.push_back(3);
    list.push_front(1);
    list.push_back(4);
    check(&list, &[1, 2, 3, 4]);
}

#[test]
fn insert_at_front_middle_and_back() {
    let mut list = make_list(&[2, 4]);
    assert_eq!(list.insert(0, 1), Ok(()));
    assert_eq!(list.insert(2, 3), Ok(()));
    assert_eq!(list.insert(4, 5), Ok(())); // index == len: the back
    check(&list, &[1, 2, 3, 4, 5]);
    list.push_back(6); // the back moved with the insert
    check(&list, &[1, 2, 3, 4, 5, 6]);
}

#[test]
fn insert_into_empty_list() {
    let mut list = DList::new();
    assert_eq!(list.insert(0, 7), Ok(()));
    check(&list, &[7]);
    list.push_back(8);
    check(&list, &[7, 8]);
}

#[test]
fn insert_past_the_end_hands_the_value_back() {
    let mut list = make_list(&[1, 2]);
    assert_eq!(list.insert(3, 9), Err(9));
    let mut empty = DList::new();
    assert_eq!(empty.insert(1, String::from("x")), Err(String::from("x")));
    check(&list, &[1, 2]);
    check(&empty, &[]);
}

// ---- removing -----------------------------------------------------------

#[test]
fn pop_front_removes_in_order() {
    let mut list = make_list(&[1, 2, 3]);
    assert_eq!(list.pop_front(), Some(1));
    check(&list, &[2, 3]);
    assert_eq!(list.pop_front(), Some(2));
    assert_eq!(list.pop_front(), Some(3));
    assert_eq!(list.pop_front(), None);
    check(&list, &[]);
}

#[test]
fn pop_back_removes_in_reverse_order() {
    let mut list = make_list(&[1, 2, 3]);
    assert_eq!(list.pop_back(), Some(3));
    check(&list, &[1, 2]);
    assert_eq!(list.pop_back(), Some(2));
    assert_eq!(list.pop_back(), Some(1));
    assert_eq!(list.pop_back(), None);
    check(&list, &[]);
}

#[test]
fn emptied_list_is_usable_again() {
    let mut list = make_list(&[1]);
    assert_eq!(list.pop_back(), Some(1));
    list.push_back(2); // a stale back must not be used
    check(&list, &[2]);
    assert_eq!(list.pop_front(), Some(2));
    list.push_back(3);
    list.push_front(4);
    check(&list, &[4, 3]);
}

#[test]
fn remove_first_middle_and_last() {
    let mut list = make_list(&[1, 2, 3, 4, 5]);
    assert_eq!(list.remove(0), Some(1));
    check(&list, &[2, 3, 4, 5]);
    assert_eq!(list.remove(1), Some(3));
    check(&list, &[2, 4, 5]);
    assert_eq!(list.remove(2), Some(5));
    check(&list, &[2, 4]);
    list.push_back(6); // the back moved with the remove
    check(&list, &[2, 4, 6]);
}

#[test]
fn remove_the_only_value() {
    let mut list = make_list(&[9]);
    assert_eq!(list.remove(0), Some(9));
    check(&list, &[]);
    list.push_back(1);
    check(&list, &[1]);
}

#[test]
fn remove_out_of_range_changes_nothing() {
    let mut list = make_list(&[1, 2]);
    assert_eq!(list.remove(2), None);
    assert_eq!(list.remove(100), None);
    check(&list, &[1, 2]);
    let mut empty: DList<i32> = DList::new();
    assert_eq!(empty.remove(0), None);
}

// ---- reading ------------------------------------------------------------

#[test]
fn get_mut_changes_a_value_in_place() {
    let mut list = make_list(&[1, 2, 3]);
    *list.get_mut(0).unwrap() = 10;
    *list.get_mut(2).unwrap() += 30;
    assert_eq!(list.get_mut(3), None);
    check(&list, &[10, 2, 33]);
}

#[test]
fn find_returns_the_first_match() {
    let list = make_list(&[5, 7, 9, 7]);
    assert_eq!(list.find(&5), Some(0));
    assert_eq!(list.find(&7), Some(1)); // not 3
    assert_eq!(list.find(&9), Some(2));
    assert_eq!(list.find(&4), None);
    let empty: DList<i32> = DList::new();
    assert_eq!(empty.find(&1), None);
}

#[test]
fn iter_can_run_twice_and_be_combined() {
    let list = make_list(&[1, 2, 3, 4]);
    assert_eq!(list.iter().sum::<i32>(), 10);
    assert_eq!(list.iter().count(), 4);
    assert_eq!(list.iter().filter(|v| *v % 2 == 0).count(), 2);
    let mut it = list.iter();
    assert_eq!(it.next(), Some(&1));
    assert_eq!(it.next(), Some(&2));
    assert_eq!(it.next(), Some(&3));
    assert_eq!(it.next(), Some(&4));
    assert_eq!(it.next(), None);
    assert_eq!(it.next(), None); // stays finished
}

#[test]
fn strings_are_owned_by_the_list() {
    let mut list = DList::new();
    list.push_back(String::from("b"));
    list.push_front("x".repeat(100));
    list.push_back(String::from("c"));
    assert_eq!(list.find(&String::from("c")), Some(2));
    check(&list, &["x".repeat(100), String::from("b"), String::from("c")]);
}

// ---- rearranging --------------------------------------------------------

#[test]
fn reverse_empty_one_and_many() {
    let mut empty: DList<i32> = DList::new();
    empty.reverse();
    check(&empty, &[]);
    let mut one = make_list(&[1]);
    one.reverse();
    check(&one, &[1]);
    let mut many = make_list(&[1, 2, 3, 4, 5]);
    many.reverse();
    check(&many, &[5, 4, 3, 2, 1]);
    many.push_back(0); // the back is now the old front
    many.push_front(6);
    check(&many, &[6, 5, 4, 3, 2, 1, 0]);
}

#[test]
fn reverse_twice_restores_the_order() {
    let mut list = make_list(&[1, 2, 3]);
    list.reverse();
    list.reverse();
    check(&list, &[1, 2, 3]);
}

#[test]
fn reverse_moves_no_value() {
    let drops = Rc::new(Cell::new(0));
    let mut list = DList::new();
    for _ in 0..4 {
        list.push_back(Tracked { drops: Rc::clone(&drops) });
    }
    list.reverse();
    assert_eq!(drops.get(), 0);
    assert_eq!(list.len(), 4);
}

// ---- walking from both ends ---------------------------------------------

#[test]
fn iter_from_both_ends_stops_where_they_meet() {
    let list = make_list(&[1, 2, 3, 4, 5]);
    let mut it = list.iter();
    assert_eq!(it.next(), Some(&1));
    assert_eq!(it.next_back(), Some(&5));
    assert_eq!(it.next(), Some(&2));
    assert_eq!(it.next_back(), Some(&4));
    assert_eq!(it.next(), Some(&3));
    assert_eq!(it.next_back(), None); // 3 came out once only
    assert_eq!(it.next(), None);
    let pair = make_list(&[1, 2]);
    let mut it = pair.iter();
    assert_eq!(it.next_back(), Some(&2));
    assert_eq!(it.next_back(), Some(&1));
    assert_eq!(it.next(), None);
}

#[test]
fn iter_rev_combines_with_other_adapters() {
    let list = make_list(&[1, 2, 3, 4]);
    assert_eq!(list.iter().rev().take(2).copied().collect::<Vec<_>>(), vec![4, 3]);
    assert_eq!(list.iter().rev().position(|v| *v == 1), Some(3));
}

#[test]
fn get_and_get_mut_at_every_position() {
    // Positions in the back half are reached from the tail.
    for n in 1..=12 {
        let values: Vec<i32> = (0..n).collect();
        let mut list = make_list(&values);
        for (i, v) in values.iter().enumerate() {
            assert_eq!(list.get(i), Some(v));
            *list.get_mut(i).unwrap() += 100;
        }
        let expected: Vec<i32> = values.iter().map(|v| v + 100).collect();
        check(&list, &expected);
    }
}

#[test]
fn insert_and_remove_at_every_position() {
    for n in 0..=10usize {
        for i in 0..=n {
            let values: Vec<i32> = (0..n as i32).collect();
            let mut list = make_list(&values);
            let mut model = values.clone();
            assert_eq!(list.insert(i, -1), Ok(()));
            model.insert(i, -1);
            check(&list, &model);
            assert_eq!(list.remove(i), Some(-1));
            check(&list, &values);
            if i < n {
                assert_eq!(list.remove(i), Some(model.remove(i + 1)));
                model.remove(i);
                check(&list, &model);
            }
        }
    }
}

#[test]
fn pop_back_many() {
    let mut list = DList::new();
    for i in 0..100_000 {
        list.push_back(i);
    }
    for i in (0..100_000).rev() {
        assert_eq!(list.pop_back(), Some(i)); // O(1) each
    }
    check(&list, &[]);
}

// ---- clear --------------------------------------------------------------

#[test]
fn clear_drops_every_value_and_keeps_the_list_usable() {
    let drops = Rc::new(Cell::new(0));
    let mut list = DList::new();
    for _ in 0..3 {
        list.push_back(Tracked { drops: Rc::clone(&drops) });
    }
    list.clear();
    assert_eq!(drops.get(), 3);
    assert!(list.is_empty());
    assert!(list.front().is_none());
    assert!(list.back().is_none());
    list.clear(); // clearing an empty list is fine
    let mut ints = make_list(&[1, 2]);
    ints.clear();
    ints.push_back(3);
    check(&ints, &[3]);
}

// ---- size ---------------------------------------------------------------

#[test]
fn many_values() {
    let n = 100_000;
    let mut list = DList::new();
    for i in 0..n {
        list.push_back(i);
    }
    assert_eq!(list.len(), n as usize);
    assert!(list.iter().copied().eq(0..n));
    assert_eq!(list.get(1500), Some(&1500));
    assert_eq!(list.get(98_765), Some(&98_765)); // from the back: fast
    for i in 0..n {
        assert_eq!(list.pop_front(), Some(i));
    }
    assert!(list.is_empty());
}

#[test]
fn long_list_drops_without_overflowing() {
    // Raw-pointer lists must free the nodes in a loop in Drop; an arena
    // gets this for free.
    let mut list = DList::new();
    for i in 0..200_000 {
        list.push_front(i);
    }
    list.clear(); // clear must not recurse either
    for i in 0..200_000 {
        list.push_front(i);
    }
}

#[test]
fn random_operations_match_a_vec() {
    let mut list = DList::new();
    let mut model: Vec<u64> = Vec::new();
    let mut rng = Rng(2024);
    for _ in 0..5000 {
        let len = model.len() as u64;
        let value = rng.below(100);
        match rng.below(9) {
            0 => {
                list.push_front(value);
                model.insert(0, value);
            }
            1 => {
                list.push_back(value);
                model.push(value);
            }
            2 => {
                let i = rng.below(len + 2) as usize; // sometimes past the end
                let expected = if i <= model.len() {
                    model.insert(i, value);
                    Ok(())
                } else {
                    Err(value)
                };
                assert_eq!(list.insert(i, value), expected);
            }
            3 => {
                let expected = if model.is_empty() { None } else { Some(model.remove(0)) };
                assert_eq!(list.pop_front(), expected);
            }
            4 => assert_eq!(list.pop_back(), model.pop()),
            5 => {
                let i = rng.below(len + 1) as usize;
                let expected = if i < model.len() { Some(model.remove(i)) } else { None };
                assert_eq!(list.remove(i), expected);
            }
            6 => {
                let i = rng.below(len + 1) as usize;
                if let Some(v) = list.get_mut(i) {
                    *v = value;
                    model[i] = value;
                } else {
                    assert!(i >= model.len());
                }
            }
            7 => {
                list.reverse();
                model.reverse();
            }
            _ => assert_eq!(list.find(&value), model.iter().position(|v| *v == value)),
        }
        check(&list, &model);
    }
}

// ---- clone --------------------------------------------------------------

#[test]
fn clone_is_deep_and_independent() {
    let a = make_list(&[1, 2, 3]);
    let mut b = a.clone();
    check(&b, &[1, 2, 3]);
    b.push_back(4); // the copy has its own back
    *b.get_mut(0).unwrap() = 10;
    b.push_front(0);
    check(&a, &[1, 2, 3]);
    check(&b, &[0, 10, 2, 3, 4]);
}

#[test]
fn clone_of_empty_list() {
    let a: DList<i32> = DList::new();
    let mut b = a.clone();
    check(&b, &[]);
    b.push_back(1);
    check(&b, &[1]);
    check(&a, &[]);
}

#[test]
fn clone_of_strings() {
    let mut a = DList::new();
    a.push_back(String::from("x"));
    a.push_back("y".repeat(50));
    let b = a.clone();
    a.clear();
    check(&b, &[String::from("x"), "y".repeat(50)]);
}
