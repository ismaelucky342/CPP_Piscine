# CPP Module 08 — when the STL is no longer forbidden

[Subject](../subjects/cpp08.pdf) · [Main README](../README.md) ·
**Rank 05 · C++98**

## What this module is about

Until CPP 07, containers were avoided so that their responsibilities could be
understood first. Now the STL is the right tool: algorithms receive iterator
ranges and containers are chosen according to the problem. The module moves
from a simple search to a complexity constraint and finally adapts a
`std::stack`.

## Exercises

### ex00 — easyfind

[`ex00/`](ex00/) finds the first integer in a `vector`, `list` or `deque` with
`std::find`. If it is absent, this implementation throws
`std::invalid_argument`. The test should cover found, missing and empty
containers.

### ex01 — Span

[`ex01/`](ex01/) stores up to `N` numbers. `addNumber` fails when full;
`shortestSpan` and `longestSpan` fail with fewer than two elements. The
shortest distance must sort and compare neighbours (`O(n log n)`), not compare
every pair (`O(n²)`). `addRange` practises iterator ranges with thousands of
values.

### ex02 — MutantStack

[`ex02/`](ex02/) inherits from `std::stack` and exposes iterators over its
underlying container. Traversing it should produce the same sequence as the
subject's `std::list` test while preserving the stack interface.

## Running the exercises

```bash
cd ex00 && make && ./easyfind
cd ../ex01 && make && ./span
cd ../ex02 && make && ./mutantStack
```

`ex01` generates a `logs` file during its test; it is local test output, not
part of the solution.

## For evaluation

It is not enough to work with `vector`: test several containers and explain
`Span`'s complexity. This is the first module where using the STL is not
cheating; it is the thing being demonstrated.

## How the module is meant to be approached

This is the point where the standard library becomes an ally, but it does not
remove the need for design. Read the container's guarantees before choosing
it, use iterator ranges consistently and let standard algorithms express the
operation instead of writing a hand-made loop for every type.

The exercises focus on different layers:

1. `easyfind` separates an algorithm from the container holding the values.
2. `Span` adds capacity, exceptions and a measurable complexity requirement.
3. `MutantStack` adapts a restricted interface without replacing its stack
   semantics.

## Test ideas

For `easyfind`, use `vector`, `list`, `deque`, duplicate values, a missing
value and an empty container. For `Span`, test capacity one, capacity zero,
duplicate numbers, negative numbers, fewer than two values and a large range.
For `MutantStack`, compare push/pop order with `std::stack` and traversal with
the subject's list example, including const iteration.

## Personal checklist

- [ ] `easyfind` is generic over the supported container type.
- [ ] `Span` rejects additions after reaching its capacity.
- [ ] Span calculations reject containers with fewer than two values.
- [ ] The shortest span is not implemented with an `O(n²)` pair search.
- [ ] `MutantStack` exposes real const and non-const iterators.
