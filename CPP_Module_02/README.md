# CPP Module 02 — building a type that behaves like a value

[Subject](../subjects/cpp02.pdf) · [Main README](../README.md) ·
**Rank 04 · C++98**

## What this module is about

The previous module used classes to store data and perform actions. Here we
design `Fixed`, a fixed-point number that must be copied, compared, added and
printed like a built-in type. This requires the **Orthodox Canonical Form**
(default constructor, copy constructor, assignment operator and destructor)
before operator overloading can be used safely.

The representation stores an integer and eight fractional bits: `raw / 256.0`
is the value. Precision is limited, but the representation is predictable and
gives practical meaning to bit shifts.

## Exercises

### ex00 — My First Class in Orthodox Canonical Form

[`ex00/`](ex00/) implements the `Fixed` shell, its four canonical operations
and `getRawBits`/`setRawBits`. Method messages make object copies visible. Do
not optimise those messages away: they are part of the test.

### ex01 — Towards a more useful fixed-point number class

[`ex01/`](ex01/) adds constructors from `int` and `float`, `toInt`, `toFloat`
and `operator<<`. `roundf` is the only authorised mathematical helper. The
goal is converting in both directions without repeating the fractional-bit
magic number.

### ex02 — Now we're talking

[`ex02/`](ex02/) turns `Fixed` into a usable value type: six comparisons, four
arithmetic operators, pre/post increment and decrement, and `min`/`max` for
const and non-const references. The epsilon is `1 / 256`; division by zero is
explicitly outside the contract.

### ex03 — BSP

[`ex03/`](ex03/) adds `Point` and `bsp`. It returns `true` only for points
strictly inside a triangle; vertices and edges return `false`. `Point` also
follows the canonical form and stores two `Fixed const` coordinates. This is
the transition from a numeric type to a small geometric decision.

## Running the exercises

```bash
for dir in ex00 ex01 ex02 ex03; do (cd "$dir" && make && ./Fixed); done
```

## For evaluation

Explain why `operator<<` is a non-member, how a float is rounded and why
copying a raw value is different from sharing state. Do not use STL: the
difficulty here is building the abstraction rather than delegating it.

## How the module is meant to be approached

Treat `Fixed` as a value type from the beginning. A value type should be safe
to copy, assign and destroy, and two copies should not unexpectedly affect
each other. Once that foundation works, add conversions and only then add
operators. This makes it possible to locate errors instead of debugging the
whole class at once.

The four exercises form a controlled expansion:

1. **ex00** checks object lifetime and the canonical form.
2. **ex01** defines the fixed-point representation and conversions.
3. **ex02** gives the representation arithmetic meaning.
4. **ex03** uses that value type inside a geometric predicate.

## Edge cases to keep visible

- Copy a `Fixed`, mutate one instance and confirm the other is unchanged.
- Convert positive and negative integers and floats, including values that
  need rounding.
- Check both prefix and postfix increment/decrement.
- Test equal values with every comparison and with `min`/`max`.
- Test a point on a vertex, on an edge, outside and strictly inside a
  triangle.

## Personal checklist

- [ ] All classes follow the Orthodox Canonical Form.
- [ ] The number of fractional bits is defined once.
- [ ] `toInt()` truncates as required and `toFloat()` preserves the value.
- [ ] Const and non-const `min`/`max` overloads return the correct reference.
- [ ] `bsp` excludes the triangle boundary.
