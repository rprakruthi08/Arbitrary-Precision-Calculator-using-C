# Arbitrary Precision Calculator (APC) using C

[![Build](https://github.com/rprakruthi08/Arbitrary-Precision-Calculator-using-C/actions/workflows/build.yml/badge.svg)](https://github.com/rprakruthi08/Arbitrary-Precision-Calculator-using-C/actions/workflows/build.yml)

A command-line **Arbitrary Precision Calculator (APC)** implemented in C using **doubly linked lists**. It performs signed integer addition, subtraction, multiplication, and division on numbers far larger than built-in C data types (`int`, `long long`) by storing and manipulating one decimal digit per node.

---

## Key Features

- **Arbitrary-Length Signed Integers** — Operands are parsed digit-by-digit into doubly linked lists, removing fixed 32-bit/64-bit overflow limits for addition, subtraction, and multiplication.
- **Separate Sign & Magnitude Handling** — Extracts leading `+` / `-` signs before performing magnitude arithmetic and applies the correct result sign afterward.
- **Four Core Operations** — Supports Addition (`+`), Subtraction (`-`), Multiplication (`x`), and Integer Division (`/`).
- **Zero-Division Guard** — Detects division by zero and prints an explicit error message.
- **Leading-Zero Trimming** — Subtraction removes redundant leading zeros from results.
- **Cross-Platform Header Consistency** — Uses case-exact `#include "APC.h"` so it compiles cleanly on Linux, macOS, and Windows.

---

## Architecture & Data Structure

Each integer is represented as a **doubly linked list (`APC`)** holding a single base-10 digit per node. Doubly linked traversal allows reading left-to-right for printing and right-to-left (from `tail` via `prev`) for carry/borrow arithmetic:

```mermaid
flowchart LR
    H1["head1"] --> N1["1"]
    N1 <--> N2["2"]
    N2 <--> N3["3"]
    N3 <--> N4["4"]
    N4 <-- T1["tail1"]
```

```mermaid
flowchart TD
    A["CLI Args<br/>num1 op num2"] --> B["Parse Signs & Build<br/>Doubly Linked Lists"]
    B -->|+ / -| C["add.c / sub.c<br/>+ compare.c"]
    B -->|x| D["mul.c<br/>Shift & Accumulate"]
    B -->|/| E["div.c<br/>Repeated Subtraction"]
    C --> F["Print Result<br/>with Sign"]
    D --> F
    E --> F
```

### Time Complexity

For operands with $n$ and $m$ digits:

| Operation | Complexity | Implementation Approach |
| --- | --- | --- |
| Addition (`+`) | $O(\max(n, m))$ | Tail-to-head digit addition with carry |
| Subtraction (`-`) | $O(\max(n, m))$ | Tail-to-head digit subtraction with borrow |
| Multiplication (`x`) | $O(n \cdot m)$ | Grade-school partial products with digit shift & accumulation |
| Division (`/`) | $O(q \cdot \max(n, m))$ | Repeated subtraction ($q$ = integer quotient) |

---

## Project Structure

```text
.
├── .github/workflows/build.yml  # GitHub Actions CI build & arithmetic smoke tests
├── APC.h                        # Doubly linked list struct, macros, and prototypes
├── main.c                       # CLI parsing, sign handling, and operation dispatch
├── add.c                        # Magnitude addition (with carry)
├── sub.c                        # Magnitude subtraction (with borrow & zero trimming)
├── mul.c                        # Arbitrary-precision multiplication
├── div.c                        # Integer division with zero-division check
├── compare.c                    # Magnitude comparison helper
├── get_len.c                    # Linked list length utility
├── insert_at_first.c            # Prepend digit node (used for MSB-first results)
├── insert_at_last.c             # Append digit node (used during parsing & shifts)
├── print_list.c                 # Digit-list printer
├── free.c                       # Linked list memory cleanup
├── Makefile                     # Portable build/clean targets
├── .gitignore                   # Excludes compiled binaries and temp files
└── README.md
```

---

## Getting Started

### Prerequisites

- **GCC** (Linux/macOS) or **MinGW / TDM-GCC** (Windows)
- **Make** (optional — `make` on Linux/macOS or `mingw32-make` on Windows)

### Build with Make

```bash
# Linux / macOS
make
```

```powershell
# Windows (MinGW / TDM-GCC)
mingw32-make
```

To remove the compiled executable:

```bash
make clean          # Linux / macOS
mingw32-make clean  # Windows
```

### Alternative: Build directly with GCC

```bash
gcc -Wall -O2 main.c add.c sub.c mul.c div.c compare.c get_len.c insert_at_first.c insert_at_last.c print_list.c free.c -o apc
```

---

## Usage & Examples

```text
./apc <num1> <operator> <num2>
```

> Use **`x`** for multiplication (chosen to avoid shell wildcard expansion of `*`).

| Command (Linux/macOS) | Output |
| --- | --- |
| `./apc -12 + 5` | `-7` |
| `./apc -12 - -3` | `-9` |
| `./apc 123456789 x -987654321` | `-121932631112635269` |
| `./apc -100 / 25` | `-4` |
| `./apc 10 / 0` | `Division by zero` |

On Windows (PowerShell), replace `./apc` with `.\apc.exe`.

---

## Design Notes & Known Limitations

- **Division range & speed:** `divi()` uses repeated subtraction and stores the quotient in a standard `int count`, which limits quotient size to `INT_MAX` and slows down on very large dividends with small divisors.
- **Digit input validation:** Operands are parsed directly with `atoi()` per character; non-digit characters are not explicitly rejected.
- **Multiplication operator check:** `main.c` checks `op == 'x' || op == '*'` in dispatch, while the argument validator accepts only `x`.
- **Memory cleanup:** Operand and result lists allocated in `main()` are reclaimed by the OS on exit.

## Possible Improvements

- Replace repeated-subtraction division with long division returning an `APC` linked-list quotient (and optional remainder).
- Add strict input validation rejecting non-numeric characters and leading zeros during parsing.
- Free all allocated linked lists before exiting `main()` and add a comprehensive unit test suite (including edge cases like `0`, `-0`, and 100+ digit operands).
