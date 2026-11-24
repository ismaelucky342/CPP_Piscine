# CPP Module 01 — lifetime, ownership and references

[Subject](../subjects/cpp01.pdf) · [Main README](../README.md) ·
**Rank 04 · C++98**

## What this module is about

CPP 00 taught how to create objects; this module asks **where they live and
who destroys them**. The zombie theme is an excuse to compare stack and heap,
`new`/`delete`, `new[]`/`delete[]`, pointers and references. The later
exercises apply those ideas to files and pointers to member functions.

## Exercises

### ex00 — BraiiiiiiinnnzzzZ

[`ex00/`](ex00/) contrasts two cases: `randomChump` creates a local zombie
that dies when the function returns; `newZombie` returns a dynamic one because
it must survive outside the function. The test must delete that second zombie.

### ex01 — Moar brainz!

[`ex01/`](ex01/) allocates all `N` zombies in **one** `new[]` call. Every
zombie is initialised, every zombie can announce itself, and the caller uses
`delete[]`. The key defence point is why mixing `delete` and `delete[]` is
incorrect.

### ex02 — HI THIS IS BRAIN

[`ex02/`](ex02/) prints the address and value of a `std::string`, a pointer and
a reference. The three addresses match, but only the pointer can be null or
reassigned: that distinction is the actual lesson.

### ex03 — Unnecessary violence

[`ex03/`](ex03/) models a mandatory dependency (`HumanA`, a reference) and an
optional one (`HumanB`, a pointer). `Weapon::getType()` returns a const
reference to avoid unnecessary copies, while `setType()` shows that both
humans observe the same weapon.

### ex04 — Sed is for losers

[`ex04/`](ex04/) copies a file to `<name>.replace` and replaces every
occurrence of `s1` with `s2` without using `std::string::replace` or C file
functions. Decide explicitly what happens with missing arguments, empty
strings and an unreadable file.

### ex05 — Harl 2.0

[`ex05/`](ex05/) maps `DEBUG`, `INFO`, `WARNING` and `ERROR` to member-function
calls through an array of pointers. The exercise rejects a long `if` chain:
the point is understanding the syntax and type of a member-function pointer.

### ex06 — Harl filter

[`ex06/`](ex06/) filters from a level upwards (`WARNING` prints `WARNING` and
`ERROR`) using `switch`. It is optional for passing the module, but summarises
the control-flow technique practised here.

## Running the exercises

```bash
cd ex00 && make && ./Zombie
cd ../ex01 && make && ./Zombie
cd ../ex03 && make && ./violence
cd ../ex04 && make && ./program input.txt old new
cd ../ex06 && make && ./violence WARNING
```

## For evaluation

Check leaks with Valgrind and explain ownership every time. Never return a
pointer to a local variable, do not use STL yet, and remember that a reference
is a guarantee that an object exists, not a pointer with nicer syntax.

## How the module fits together

The exercises are not seven unrelated zombie-themed tasks. They form a
sequence about lifetime:

1. `ex00` compares an automatic object with a dynamically allocated object.
2. `ex01` scales that decision to an array and introduces `delete[]`.
3. `ex02` removes the ownership question and isolates pointer/reference
   identity.
4. `ex03` makes the choice visible in a class interface.
5. `ex04` applies explicit resource management to file streams.
6. `ex05` and `ex06` replace repetitive branching with member-function
   pointers and `switch`.

Before coding, write down who owns each resource and when ownership ends. This
simple habit prevents most errors in this module. For the file replacement
program, also decide whether an empty search string is rejected; repeatedly
matching an empty string is not a useful replacement policy.

## What to test manually

- Create, announce and destroy one heap zombie.
- Create a horde with zero, one and several elements, then use `delete[]`.
- Confirm that pointer and reference addresses match the original string.
- Change a weapon after both humans have been constructed.
- Replace text at the beginning, middle, end and multiple times in a file.
- Run Harl with every valid level and with an unknown level.

## Personal checklist

- [ ] Every allocation has the matching deallocation.
- [ ] No pointer or reference outlives the object it refers to.
- [ ] `HumanA` stores a reference and `HumanB` stores a pointer.
- [ ] `ex04` avoids both `std::string::replace` and C file functions.
- [ ] Errors are reported clearly and do not silently produce a fake success.
