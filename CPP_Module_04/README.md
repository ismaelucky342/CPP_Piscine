# CPP Module 04 — polymorphism that solves a problem

[Subject](../subjects/cpp04.pdf) · [Main README](../README.md) ·
**Rank 04 · C++98**

## What this module is about

The question changes from “which class is this?” to “what can this object do?”
A collection of `Animal*` must call `Dog::makeSound` or `Cat::makeSound` at
runtime. That idea then becomes a small materia system with an inventory and
explicit ownership.

This is also where incorrect destruction becomes more than a detail: deleting
a `Dog` through an `Animal*` requires a virtual destructor, and copying a
`Brain*` requires a deep copy.

## Exercises

### ex00 — Polymorphism

[`ex00/`](ex00/) contrasts the correct hierarchy (`Animal`, `Dog`, `Cat`) with
`WrongAnimal`/`WrongCat`, where `makeSound` is not virtual. The comparison
shows, with a minimal test, what dynamic dispatch actually means.

### ex01 — I don't want to set the world on fire

[`ex01/`](ex01/) adds a `Brain` containing 100 ideas and makes dogs and cats
owners of a dynamic `Brain`. The animal array is deleted through base
pointers, so `Animal` needs a virtual destructor and copies must not share the
same brain.

### ex02 — Abstract class

[`ex02/`](ex02/) makes `Animal::makeSound` pure. A generic animal can no longer
be instantiated: code can depend on the contract while only concrete derived
types are created. It is a small change with a large design consequence.

### ex03 — Interface & recap

[`ex03/`](ex03/) builds `AMateria`, `Ice`, `Cure`, `Character` and
`MateriaSource`. There are four slots, `equip` transfers ownership to the
character, `unequip` returns it without deleting it and `clone` enables
polymorphic copies. `MateriaSource` learns up to four types and creates a new
materia for its caller. The repository's `Rage` class is an additional materia
and follows the same ownership rules.

## Running and checking memory

```bash
cd ex00 && make && ./Polymorphism
cd ../ex01 && make && ./Polymorphism
cd ../ex02 && make && ./Polymorphism
cd ../ex03 && make && ./Polymorphism
valgrind --leak-check=full ./Polymorphism
```

## For evaluation

Draw who owns each `Brain` or `AMateria` before reading the code. If `unequip`
does not delete an object, someone else must delete it later. Ownership
tracking and the difference between virtual and non-virtual calls matter more
than memorising output strings.

## How the module is meant to be approached

Separate two questions: **which implementation is called?** and **who owns the
object?** Virtual functions answer the first question; virtual destructors,
deep copies and explicit inventory rules answer the second. Mixing them is the
usual source of leaks and double deletes.

The progression is deliberately layered:

1. `ex00` demonstrates the difference between virtual and non-virtual dispatch.
2. `ex01` makes a derived class own a resource and tests deletion through a
   base pointer.
3. `ex02` turns the base into a contract that cannot be instantiated.
4. `ex03` combines abstract interfaces, cloning and a bounded inventory.

## Ownership map for ex03

- `MateriaSource::learnMateria` stores its own clone.
- `createMateria` creates a new object for the caller.
- `Character::equip` stores a materia and becomes responsible for it.
- `Character::unequip` removes the pointer but deliberately does not delete it.
- A copied `Character` owns clones, never the original character's pointers.

## Personal checklist

- [ ] Base destructors are virtual where deletion through a base is allowed.
- [ ] `Dog` and `Cat` deep-copy their `Brain`.
- [ ] Abstract classes cannot be instantiated.
- [ ] Invalid inventory indexes and full inventories are harmless.
- [ ] Every leaked object from `unequip` is eventually deleted by the caller.
