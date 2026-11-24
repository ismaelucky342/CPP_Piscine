# CPP Piscine — from C to C++ with intent

This repository contains my complete journey through the **CPP 00 to CPP 09**
modules of the 42 Common Core. It is not one single project: it is a sequence
of ten steps that gradually changes the way a program is designed. At first,
the goal is to write C++ without hiding behind the STL. By the end, the
programs validate real input, choose data structures deliberately and measure
their own performance.

The piscine is not about memorising syntax. Each module adds a piece to the
previous mental model:

1. **CPP 00**: leave `printf` and open structs behind and start using streams,
   classes and encapsulation.
2. **CPP 01**: understand who owns an object, how long it lives and when a
   pointer, reference, `new` or `delete` is appropriate.
3. **CPP 02**: build types that behave like values, with copying, operators
   and a fixed-point representation.
4. **CPP 03**: reuse and specialise behaviour through inheritance.
5. **CPP 04**: turn inheritance into useful polymorphism with virtual
   destructors, abstract classes and deep copies.
6. **CPP 05**: make failures part of the design through exceptions and
   polymorphic forms.
7. **CPP 06**: choose consciously between the four C++ casts.
8. **CPP 07**: generalise code with templates without losing type safety.
9. **CPP 08**: use containers, iterators and algorithms from the STL.
10. **CPP 09**: apply all of that to parsing, evaluation and performance-aware
    algorithms.

## How to use this repository

Each `CPP_Module_xx/` directory contains its module README, exercises and the
Makefile for each exercise. The module documentation explains **what the
exercise is trying to teach**, not just which files are present. The official
subjects are available in [`subjects/`](subjects/).

```bash
cd CPP_Module_00/ex00
make
./megaphone "hello world"
```

To clean an exercise:

```bash
make clean   # object files
make fclean  # object files and binary
make re      # full rebuild
```

## Rules shared across the piscine

- C++98, `c++`, `-Wall -Wextra -Werror`.
- No `using namespace`, `friend`, `printf`, `malloc` or `free`.
- The STL is reserved for Modules 08 and 09.
- From Module 02 onwards, classes follow the Orthodox Canonical Form unless
  the subject says otherwise.
- Every `new` must have a matching `delete`, and every `new[]` a `delete[]`.
- Headers use include guards and non-template functions live in `.cpp` files.
- A happy path is not enough: an evaluation should cover empty input, invalid
  indexes, copies, boundaries and errors.

## Quick map

| Module | The question it answers |
|---|---|
| [00](CPP_Module_00/README.md) | How is a simple C++ class structured? |
| [01](CPP_Module_01/README.md) | Who owns each object and how long does it live? |
| [02](CPP_Module_02/README.md) | How do I make my type behave like a number? |
| [03](CPP_Module_03/README.md) | How do I reuse and specialise behaviour? |
| [04](CPP_Module_04/README.md) | How do I choose an implementation at runtime? |
| [05](CPP_Module_05/README.md) | How do I report and recover from errors safely? |
| [06](CPP_Module_06/README.md) | What conversion am I actually expressing? |
| [07](CPP_Module_07/README.md) | How do I write one solution for many types? |
| [08](CPP_Module_08/README.md) | How do I separate data, iterators and algorithms? |
| [09](CPP_Module_09/README.md) | How do I apply C++ to parsing and performance? |

## The progression worth defending

Jumping straight to the last module misses the point. A `std::map` in CPP 09
is easier to understand after working first with fixed arrays, pointers,
ownership and templates. Likewise, `dynamic_cast` in CPP 06 becomes clearer
after the polymorphism work in CPP 04.

Each module README highlights the decisions worth explaining during an
evaluation: why a reference cannot always be replaced by a pointer, why a copy
must be deep, why an algorithm is `O(n log n)`, or why invalid input should not
stop the rest of the program.

## A practical workflow for the whole piscine

The most reliable way to work through a module is the same every time:

1. Read the corresponding PDF in [`subjects/`](subjects/) before opening the
   implementation.
2. Identify the forbidden features and the exact output expected by the
   subject.
3. Inspect the provided files and the local `Makefile`; do not assume that
   every binary has the same name.
4. Implement the smallest exercise first and test it before copying patterns
   into the next one.
5. Add tests for invalid input, boundary values, copies and destruction.
6. Run `make re`, inspect compiler warnings and check leaks where dynamic
   allocation is involved.
7. Finish by explaining the ownership and complexity decisions as if you were
   already in the peer evaluation.

## What consistency means here

The modules share C++98 and the 42 restrictions, but they should not all look
the same. A good CPP 00 solution is intentionally manual; a good CPP 08
solution should use iterator-based STL algorithms. A good CPP 03 explanation
focuses on construction order, while a good CPP 09 explanation focuses on
validation, data structures and complexity.

That is why every module README follows the same documentation shape while
keeping a different centre of gravity:

- what the module contributes to the progression;
- what each exercise adds;
- how to run the real binaries in this repository;
- what to test and explain during evaluation.

## Repository layout

```text
CPP_Piscine/
├── CPP_Module_00/ ... CPP_Module_09/
│   ├── README.md
│   └── ex00/ ... ex06/
├── subjects/
│   └── cpp00.pdf ... cpp09.pdf
└── README.md
```

Generated binaries, dependency files and exercise-specific output belong in
the exercise directories and should not be confused with the source or the
official subjects.
