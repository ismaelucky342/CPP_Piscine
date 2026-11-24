# CPP Module 05 — errors as part of the design

[Subject](../subjects/cpp05.pdf) · [Main README](../README.md) ·
**Rank 05 · C++98**

## What this module is about

The bureaucrats, forms and interns are a story used to practise something
serious: an operation can fail without corrupting the program's state.
Exceptions should describe the error, travel to code that can act on it and be
catchable as `std::exception`.

The module reuses the hierarchy from CPP 04, but now every form has signing
and execution rules. Grades work backwards: **1 is the best and 150 is the
worst**.

## Exercises

### ex00 — Bureaucrat

[`ex00/`](ex00/) creates a bureaucrat with a constant name and valid grade.
Grade 0 throws `GradeTooHighException`; grade 151 throws
`GradeTooLowException`. `incrementGrade` moves the number towards 1, while
`decrementGrade` moves it towards 150.

### ex01 — Form

[`ex01/`](ex01/) adds a form that can be signed when the grade reaches the
correct threshold. Its two grades are constant: one for signing and one for
execution. `signForm` turns the exception into a useful message without
hiding the failure in the internal design.

### ex02 — concrete forms

[`ex02/`](ex02/) turns `Form` into the abstract `AForm` and creates
`ShrubberyCreationForm`, `RobotomyRequestForm` and `PresidentialPardonForm`.
Each one has a different action and grade pair; `execute` first checks that the
form is signed and that the executor has a high enough grade.

### ex03 — Intern

[`ex03/`](ex03/) separates requesting a form from constructing it:
`Intern::makeForm` receives a name and target and returns a new form. A
creator table avoids a long `if/else` chain and returns `0` with an explicit
error for unknown names. The caller owns the returned object.

## Running the exercises

```bash
cd ex00 && make && ./Bureaucrat
cd ../ex01 && make && ./form
cd ../ex02 && make && ./bureaucrat
cd ../ex03 && make && ./ex03
```

`ShrubberyCreationForm` creates `<target>_shrubbery` files: inspect them and
remove them or keep them out of git.

## For evaluation

Test the 1/150 boundaries, unsigned forms, insufficient grades and unknown
names. Do not use STL yet, and do not lose the form created by the intern:
exceptions do not replace ownership.

## How the module is meant to be approached

An exception is part of a class's contract. First define which states are
valid, then decide which operation can move the object out of that state, and
finally decide which exception explains the failure. Do not catch an
exception merely to print success: a message should reflect the operation's
actual result.

The progression is:

1. `ex00` protects a grade invariant.
2. `ex01` adds a second object and a signing relationship.
3. `ex02` moves the action behind an abstract interface.
4. `ex03` moves construction into a small factory.

The form grades are a useful way to test understanding: a lower number means
more authority. A bureaucrat with grade 10 can satisfy a requirement of 20,
but not a requirement of 5.

## Failure scenarios to test

- Construct grades 0, 1, 150 and 151.
- Increment grade 1 and decrement grade 150.
- Sign with an insufficient bureaucrat and execute an unsigned form.
- Execute with a sufficient signature but an insufficient executor.
- Create every known form and request an unknown form.
- Delete every dynamically created form exactly once.

## Personal checklist

- [ ] Exceptions derive from `std::exception` and provide useful `what()`.
- [ ] Invalid objects are rejected before their state becomes inconsistent.
- [ ] Form execution checks both signing and executor grade.
- [ ] The intern factory has no long conditional chain.
- [ ] Factory results and generated shrubbery files have clear ownership.
