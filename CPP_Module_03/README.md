# CPP Module 03 — inheritance without losing control

[Subject](../subjects/cpp03.pdf) · [Main README](../README.md) ·
**Rank 04 · C++98**

## What this module is about

The `ClapTrap`, `ScavTrap`, `FragTrap` and `DiamondTrap` family makes something
visible that theory alone often hides: the exact order in which the parts of
an object are constructed and destroyed. The exercises start with simple
inheritance and then introduce multiple inheritance and the diamond problem.

This is not yet a full runtime-polymorphism module. The focus is knowing what
is inherited, what is overridden, what should be `protected` and why virtual
inheritance prevents two `ClapTrap` subobjects.

## Exercises

### ex00 — Aaaaand... OPEN!

[`ex00/`](ex00/) defines the base robot: 10 hit points, 10 energy points and
zero attack damage. `attack`, `takeDamage` and `beRepaired` must respect hit
points and energy, while every constructor and destructor leaves a trace.

### ex01 — Serena, my love!

[`ex01/`](ex01/) derives `ScavTrap`, changes its statistics (100/50/20),
customises `attack` and adds `guardGate`. The output is useful for explaining
why the base is constructed before the derived part and destroyed afterwards.

### ex02 — Repetitive work

[`ex02/`](ex02/) adds `FragTrap` with 100 hit points, 100 energy points and 30
attack damage, plus `highFivesGuys`. The repetition is deliberate: compare two
similar derived classes without confusing which behaviour belongs to which one.

### ex03 — Now it's weird!

[`ex03/`](ex03/) combines `FragTrap` and `ScavTrap` into `DiamondTrap`.
`ClapTrap` is virtually inherited, a second `name` is kept, and `whoAmI` must
show both names. Hit points come from `FragTrap`, energy from `ScavTrap` and
the attack from `ScavTrap`; explaining that mixture is the exercise's defence.

## Running the exercises

```bash
cd ex00 && make && ./ScavTrap
cd ../ex01 && make && ./scavtrap
cd ../ex02 && make && ./scavtrap
cd ../ex03 && make && ./scavtrap
```

## For evaluation

Read the output as a construction diagram. Pay special attention to copy
constructors: every base must be explicitly initialised. `-Wshadow` is useful
in `DiamondTrap` because the duplicate name is intentional, not accidental.

## How the module is meant to be approached

Do not begin with `DiamondTrap`. First make the base robot's state transitions
correct, then add one derived class and compare its output with the base. Only
after that should the second derived class and the diamond be introduced.
Otherwise a wrong constructor message, an incorrect statistic and an
inheritance problem become impossible to distinguish.

The important distinction is between:

- inherited implementation and overridden implementation;
- a base subobject and a complete derived object;
- ordinary multiple inheritance and virtual multiple inheritance;
- the `ClapTrap` name and the separate `DiamondTrap` name.

## Suggested experiments

Create each robot through a normal object and through a copy constructor.
Exhaust its energy, reduce its hit points to zero and call every action again.
For `DiamondTrap`, print all inherited statistics and call `whoAmI`; then
compile with `-Wshadow` to see why the duplicate name deserves attention.

## Personal checklist

- [ ] Base constructors run before derived constructors.
- [ ] Destruction happens in the reverse order.
- [ ] Actions stop when energy or hit points are exhausted.
- [ ] Copy constructors initialise every base subobject explicitly.
- [ ] `DiamondTrap` contains one shared virtual `ClapTrap` subobject.
