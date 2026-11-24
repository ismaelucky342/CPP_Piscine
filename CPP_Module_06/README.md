# CPP Module 06 — naming the conversion you actually want

[Subject](../subjects/cpp06.pdf) · [Main README](../README.md) ·
**Rank 05 · C++98**

## What this module is about

A C-style cast can hide several different intentions. This module forces those
intentions to be named: convert a scalar, check a hierarchy at runtime or
preserve an address as an integer. The defence question is not “does this
cast compile?” but “why this cast and not another one?”.

## Exercises

### ex00 — ScalarConverter

[`ex00/`](ex00/) receives a literal and prints its `char`, `int`, `float` and
`double` forms. It must distinguish `42`, `42.0f`, characters, `nan` and
infinities, separating `impossible` from `Non displayable`. Overflow checks
are part of the exercise, not an extra.

### ex01 — Serializer

[`ex01/`](ex01/) converts a `Data*` to `uintptr_t` and back. It does not
serialise the contents: it preserves the address, so equality of the two
pointers proves the `reinterpret_cast` round-trip.

### ex02 — Identify real type

[`ex02/`](ex02/) randomly creates `A`, `B` or `C` behind a `Base*` and
identifies them without `<typeinfo>`. The pointer version checks for null
casts; the reference version catches `std::bad_cast`. `dynamic_cast` is an
inspection tool here, not a substitute for good hierarchy design.

## Running the exercises

```bash
cd ex00 && make && ./ex00 42.0f
cd ../ex01 && make && ./ex01
cd ../ex02 && make && ./ex02
```

## For evaluation

Test non-displayable characters, numeric limits, `nan` and infinities. Do not
use C-style casts or include `<typeinfo>` in ex02. `Serializer` and
`ScalarConverter` must be non-instantiable utility classes.

## How the module is meant to be approached

Begin by writing down the source and destination types for every conversion.
That makes the appropriate cast visible and prevents using `reinterpret_cast`
as a shortcut. Scalar conversion is about ranges and representation;
serialization is about preserving an address; runtime identification is about
checking a polymorphic hierarchy.

The three exercises deliberately use different guarantees:

1. `ScalarConverter` converts values and must report representability.
2. `Serializer` preserves a pointer value through an integer type.
3. `identify` asks the runtime object which derived type it actually has.

## Useful test matrix

For the scalar converter, test ordinary integers, negative values, decimal
values, suffixes, character literals, overflow, `nan`, positive infinity and
negative infinity. Check both formatting and whether a value is impossible or
merely non-displayable.

For serialization, compare the original and deserialised addresses and make
sure the `Data` structure contains real fields. For identification, run the
generator repeatedly and exercise both pointer and reference overloads.

## Personal checklist

- [ ] No C-style casts are present.
- [ ] Scalar output is correct for special floating-point values.
- [ ] `uintptr_t` is used for the pointer round-trip.
- [ ] The base class is polymorphic and has a virtual destructor.
- [ ] The reference overload catches `std::bad_cast` without using `<typeinfo>`.
