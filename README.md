# Latin Square Solver

A command-line puzzle solver written in C that reads a partially filled Latin square from a text file and finds a valid solution using iterative backtracking.

## What is a Latin Square?

A Latin square of order *n* is an *n × n* grid filled with *n* distinct values such that each value appears exactly once in every row and every column.  A classic example for *n = 4*:

```
1  2  3  4
2  1  4  3
3  4  1  2
4  3  2  1
```

## Features

- Supports board sizes from 1 × 1 up to 9 × 9
- Reads partially filled puzzles (fixed / pre-filled cells marked with negative values)
- Solves puzzles using an **iterative backtracking** algorithm backed by an explicit stack — no recursion
- Clearly distinguishes fixed cells `(d)` from solver-placed cells in the output
- Full input validation with descriptive error messages

## Build

```bash
make
```

Requires GCC and GNU Make.  The build uses `-std=c99 -Wall -pedantic` so the code compiles cleanly with strict warnings.

To remove compiled files:

```bash
make clean
```

## Usage

```bash
./latinsolver <puzzle-file>
```

### Puzzle file format

The first line is the board dimension *n*.  The following *n* lines each contain *n* space-separated integers:

| Value | Meaning |
|-------|---------|
| `0`   | empty cell — the solver must fill this |
| positive `d` | pre-placed value (treated as a hint; the solver may overwrite it) |
| negative `-d` | **fixed** cell — the value `d` is locked and shown in parentheses |

Example `puzzle.txt` (4 × 4 with four fixed corner cells):

```
4
-1  0  0  4
 0 -1  4  0
 0  4 -1  0
 4  0  0 -1
```

### Example run

```
$ ./latinsolver puzzle.txt

Puzzle:
+-----+-----+-----+-----+
| (1) |  0  |  0  |  4  |
+-----+-----+-----+-----+
|  0  | (1) |  4  |  0  |
+-----+-----+-----+-----+
|  0  |  4  | (1) |  0  |
+-----+-----+-----+-----+
|  4  |  0  |  0  | (1) |
+-----+-----+-----+-----+

Solution:
+-----+-----+-----+-----+
|  1  |  2  |  3  |  4  |
+-----+-----+-----+-----+
|  2  |  1  |  4  |  3  |
+-----+-----+-----+-----+
|  3  |  4  |  1  |  2  |
+-----+-----+-----+-----+
|  4  |  3  |  2  |  1  |
+-----+-----+-----+-----+
```

If the puzzle has no solution the program prints:

```
No solution exists for this puzzle.
```

## Project structure

```
.
├── def.h           # NODE struct shared between stack and solver
├── stack.h / .c    # generic linked-list stack (push, pop, init, free)
├── LatinSquare.h   # declarations for all board operations
├── LatinSquare.c   # read, display, validate, and solve
├── latinsolver.c   # main — argument parsing and top-level flow
└── Makefile
```

## How the solver works

The solver uses **iterative backtracking** with an explicit stack rather than recursion, making the call depth independent of board size.

1. **Find** the next empty cell (row-major order).
2. **Try** candidate values 1 … *n* in order.  The first value that does not already appear in the same row or column is placed and the current board state is **pushed** onto the stack.
3. If **no candidate fits**, pop the stack to restore the previous board snapshot, then continue trying values above the one that was last attempted for that cell.
4. If the stack is empty and no candidate fits, the puzzle has **no solution**.
5. If there are **no empty cells left**, the solution is complete.

## Language and tools

- **C99** — dynamic memory allocation, `short` integers for compact storage
- **GCC** with `-Wall -Wuninitialized -Wunreachable-code -pedantic`
- **GNU Make**
