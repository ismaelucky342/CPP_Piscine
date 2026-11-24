# CPP Module 00 — learning to think in C++

[Official subject](../subjects/cpp00.pdf) · [Main README](../README.md) ·
**Rank 04 · C++98**

## What this module is about

This is the bridge between the C piscine and the rest of CPP. The goal is not
to build a large application, but to translate C habits into C++ constructs:
`std::cout` instead of `printf`, `std::string` instead of buffers, and classes
that protect their data instead of open structs.

The three exercises deliberately grow in scope: first a tiny function, then a
stateful phonebook and finally a class whose behaviour must be reconstructed
from a header and a reference log.

## What to learn

- Namespaces, streams, `std::string` and `iomanip`.
- Constructors, destructors, initialisation lists and `const`.
- Encapsulation: private attributes and a small public interface.
- `static` members and fixed-size storage without dynamic allocation.

## Exercises

### ex00 — Megaphone

[`ex00/`](ex00/) contains `megaphone.cpp`. It converts every argument to
uppercase and concatenates the result; with no arguments it prints the noise
message from the subject. It is intentionally small: the defence should be
able to explain every stream and why no C function is used.

```bash
cd ex00 && make && ./megaphone "shhhhh... I think the students are asleep..."
```

### ex01 — My Awesome PhoneBook

[`ex01/`](ex01/) requires two classes: `PhoneBook` and `Contact`. There are
eight fixed slots, empty fields are rejected and the ninth contact replaces the
oldest one. `ADD`, `SEARCH` and `EXIT` practise input, table formatting,
ten-character truncation and index validation. The important design decision
is that there is no `new`: the capacity is defined by the array.

```bash
cd ex01 && make && ./phonebook
```

### ex02 — The Job Of Your Dreams

[`ex02/`](ex02/) reconstructs `Account.cpp` from `Account.hpp`, `tests.cpp` and
the reference log. This is not about inventing an API; it is about observing
constructors, the destructor, static members and formatting until the expected
behaviour is reproduced. The actual Makefile binary is `globalbanksters`.

```bash
cd ex02 && make && ./globalbanksters
```

## Running the module

Each exercise is independent, so build it from its own directory. A clean
module pass can be run with:

```bash
for dir in ex00 ex01 ex02; do (cd "$dir" && make re); done
```

## For evaluation

Be ready to explain why the phonebook does not use dynamic memory, how a long
column is formatted and what can be deduced from the `Account` log. Do not
introduce STL containers: this module is about modelling data manually.

## How the module is meant to be approached

Start with the subject, then inspect the existing files before writing code.
The restrictions are part of the exercise: if an array is enough, a dynamic
container would hide the design decision; if a stream is required, a C
function would miss the point. Keep the implementation small and make the
output predictable before adding convenience features.

The progression is:

1. **ex00** isolates command-line arguments and character conversion.
2. **ex01** introduces state, several classes and a user-facing loop.
3. **ex02** asks you to infer a class implementation from observable output.

## Questions worth answering while coding

- Which data belongs inside `Contact`, and which belongs inside `PhoneBook`?
- What should happen when input reaches `EOF` or the user enters an unknown
  command?
- Why is a fixed array sufficient for eight contacts?
- Which constructor or destructor messages are caused by a copy?
- Which parts of the reference log are behaviour and which are timestamps?

## Personal checklist

- [ ] Every standard-library name is qualified with `std::`.
- [ ] No forbidden C function or STL container is used.
- [ ] Empty fields and invalid indexes are handled without undefined behaviour.
- [ ] The phonebook formatting matches the ten-character rule exactly.
- [ ] `Account` output has been compared with the supplied reference log.
