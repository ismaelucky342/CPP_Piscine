# CPP Module 07 — templates without duplicating the solution

[Subject](../subjects/cpp07.pdf) · [Main README](../README.md) ·
**Rank 05 · C++98**

## What this module is about

A template is not a collection of copied implementations: it is a rule that
the compiler instantiates for each type. The module starts with functions,
moves to a function that walks through arrays and ends with `Array<T>`, where
ownership, deep copies and exceptions are still our responsibility.

Template definitions must be visible when they are instantiated, so they live
in headers or in `.tpp` files included by them.

## Exercises

### ex00 — whatever

[`ex00/`](ex00/) implements `swap`, `min` and `max`. The equal-value case is
intentional: `min` and `max` return the second argument. Testing integers and
strings proves that the template uses operations supplied by the type rather
than a concrete type.

### ex01 — iter

[`ex01/`](ex01/) applies a function to every element of an array without
knowing its type. The signature must work with const and non-const arrays, and
the Makefile produces the binary `iter` (not `ex00`).

### ex02 — Array

[`ex02/`](ex02/) implements a generic dynamic array: an empty default
constructor, default-initialised elements, bounds-checked `operator[]`,
independent copies and correct `delete[]`. Preventive over-allocation is not
allowed.

## Running the exercises

```bash
cd ex00 && make && ./ex00
cd ../ex01 && make && ./iter
cd ../ex02 && make && ./array
```

## For evaluation

Check compilation with several types, copying and self-assignment, out-of-
bounds access and leaks. Do not put non-template functions in headers:
template visibility does not change that rule for other code.

## How the module is meant to be approached

Templates move type checking from a single implementation to a family of
possible instantiations. Before writing one, list the operations the template
needs from `T`: comparison for `min`, assignment for `swap`, or copying and
default construction for `Array<T>`. This makes the interface honest without
requiring modern concepts.

The exercises increase responsibility:

1. `ex00` only needs references and comparisons.
2. `ex01` adds a callable and an iterator-like traversal over raw arrays.
3. `ex02` owns memory and must provide the full value-type behaviour.

## Test ideas

Instantiate the functions with integers, strings and another comparable type.
Call `iter` with mutable and const arrays. For `Array`, test zero length,
default initialisation, independent copies, self-assignment, the first invalid
index and an index far beyond the end.

## Personal checklist

- [ ] Every template definition is visible at the point of instantiation.
- [ ] Equal arguments return the second argument from `min` and `max`.
- [ ] `iter` preserves const correctness.
- [ ] `Array` uses deep copies and `delete[]`.
- [ ] Out-of-bounds access throws instead of touching memory.
