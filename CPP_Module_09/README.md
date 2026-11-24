# CPP Module 09 — three small problems with real data

**Rank 05 · C++98**

## What this module is about

The last module stops looking like a collection of isolated classes. The
programs read imperfect files, validate dates and numbers, evaluate
expressions and sort thousands of arguments. Each exercise also restricts the
next exercise's container, forcing a deliberate choice: `map`, then `stack`,
then `vector` and `deque`.

## Exercises

### ex00 — Bitcoin Exchange

[`ex00/`](ex00/) builds `btc`. It reads `data.csv` into a `std::map` and
processes `YYYY-MM-DD | value` lines. A missing date uses the closest valid
lower rate, never a higher one. The program validates months, days, leap
years, negative values, values above 1000 and trailing garbage.

```bash
cd ex00 && make && ./btc input.txt
```

### ex01 — Reverse Polish Notation

[`ex01/`](ex01/) builds `RPN` with `std::stack` (backed by `std::list`, so it does not share a container with ex02). Tokens are space-separated single digits or operators. A number is pushed and an
operator pops two operands, computes and pushes the result. Exactly one result
must remain at the end; missing operands, division by zero, unknown or multi-character tokens, results outside `int` or
leftover values produce `Error`.

```bash
cd ex01 && make && ./RPN "8 9 * 9 - 9 - 9 - 4 - 1 +"
```

### ex02 — PmergeMe

[`ex02/`](ex02/) implements merge-insertion/Ford–Johnson and compares
`std::vector` and `std::deque`. It rejects zero, negative numbers and
text, accepts repeated values, sorts at least 3000 integers, preserves every element and prints
the timing for both containers.

```bash
cd ex02 && make && ./PmergeMe 3 5 9 7 4
cd ex02 && ./PmergeMe $(seq 1 3000 | shuf)
```

## Running the module

Build each exercise separately because every program has a different input
model and executable:

```bash
for dir in ex00 ex01 ex02; do (cd "$dir" && make re); done
```

## For evaluation

Separate parsing, validation and calculation: one invalid line must not break
the valid lines that follow. Test date boundaries in `btc`, malformed
expressions in RPN, and repeated values and large inputs in PmergeMe. Complexity
and element preservation matter as much as the sorted `After` line.

## How the module is meant to be approached

Keep input handling separate from the algorithm. Parse one unit, validate it,
and only then update the data structure or calculate a result. This makes
errors local and prevents partially processed input from contaminating later
lines.

The container progression is intentional:

1. `btc` needs ordered lookup and therefore naturally uses `std::map`.
2. `RPN` needs last-in, first-out evaluation and therefore uses `std::stack`.
3. `PmergeMe` compares sequence containers and their performance.

For `btc`, validate the calendar before looking up a rate. For RPN, preserve
operand order when popping the right and left operands. For PmergeMe, verify
the sorted result against an independent expectation while measuring only the
sorting work, not argument parsing or output.

## Test matrix

- `btc`: missing files, malformed separators, invalid dates, leap years,
  dates before the database, negative values and values above 1000.
- `RPN`: one number, too few operands, leftover operands, division by zero,
  invalid characters and a valid expression containing every operator.
- `PmergeMe`: one value, already sorted input, reverse order, duplicates,
  negative values, invalid tokens and at least 3000 distinct integers.

## Personal checklist

- [ ] Invalid input produces the required error without an accidental result.
- [ ] Bitcoin lookup uses the closest lower date.
- [ ] RPN leaves exactly one value on the stack.
- [ ] PmergeMe preserves every input value, including repeated ones.
- [ ] Both required containers are timed and the algorithm is genuinely
  merge-insertion/Ford–Johnson.
