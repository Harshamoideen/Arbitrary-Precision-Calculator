# Arbitrary Precision Calculator (APC)

A command-line calculator in C that works on integers of any length. Numbers are
stored digit by digit in doubly linked lists, so they are not limited by the
size of `int` or `long long`.

## Features

- Addition `+`, subtraction `-`, multiplication `x` and division `/`
- Positive and negative operands, with an optional leading `+` or `-`
- Leading zeros are accepted (`-007` is read as `-7`)
- Input validation with clear errors and non-zero exit codes
- Division by zero is detected

## Build

```bash
make            # builds APC.out
make clean      # removes *.o and APC.out
```

Or compile directly:

```bash
gcc APC.out
```

## Usage

```
./APC.out <operand1> <operator> <operand2>
```

| Operator | Operation      |
|----------|----------------|
| `+`      | addition       |
| `-`      | subtraction    |
| `x`      | multiplication |
| `/`      | integer division |

Multiplication uses the letter `x` because an unquoted `*` is expanded by the shell.

### Examples

```bash
./APC.out 99999999999999999999 + 1        # Result: 100000000000000000000
./APC.out 100 - 999                       # Result: -899
./APC.out 9 - -007                        # Result: 16
./APC.out -12 x 5                         # Result: -60
./APC.out 123456789123456789 x 987654321  # Result: 121932631234567900112635269
./APC.out 1000 / 7                        # Result: 142
./APC.out -100 / 7                        # Result: -14
./APC.out 5 / 0                           # DIVISION BY ZERO
```

### Errors

| Input                    | Behaviour                                   |
|--------------------------|---------------------------------------------|
| Wrong number of arguments | usage message on `stderr`, exit code 1      |
| Unknown operator         | `Invalid Input:-( Try again...`, exit code 1 |
| Non-numeric operand (`12a`) or empty operand | `Invalid inputs`, exit code 1 |
| Division by zero         | `DIVISION BY ZERO`, exit code 1             |

## Design

- **Data structure:** each digit is one node of a doubly linked list (`Dlist`),
  most significant digit at the head. The sign is stored in the head digit.
- **Addition:** digit-by-digit with carry. When the signs differ, it subtracts
  the smaller magnitude from the larger and uses the larger number's sign.
- **Subtraction:** `a - b` is computed as `a + (-b)`. The digit-level routine
  `subtraction()` does `|a| - |b|` with borrow and needs `|a| >= |b|`.
- **Multiplication:** schoolbook method. Each digit of the second number is
  multiplied with the first, shifted by its position, and the partial products
  are added.
- **Division:** long division. Digits of the dividend are brought down into a
  running remainder, and the divisor is subtracted repeatedly. The number of
  subtractions is the next quotient digit.
- **Memory:** all lists are freed before the program exits (checked with `leaks`).

## Project structure

| File               | Purpose                                              |
|--------------------|------------------------------------------------------|
| `main.c`           | argument checks, operation dispatch, cleanup         |
| `list.c`           | list helpers, operand parsing, comparison, printing  |
| `addition.c`       | addition for all sign combinations                   |
| `subtraction.c`    | magnitude subtraction with borrow                    |
| `multiplication.c` | schoolbook multiplication                            |
| `division.c`       | long division by repeated subtraction                |
| `apc.h`            | types, constants and prototypes                      |
| `run_tests.sh`     | automated test cases                                 |

## Limitations

- Integers only: no decimals, and division gives the quotient only (no remainder).
- Division truncates toward zero (`-7 / 2` gives `-3`).
- Division is repeated subtraction, so very large quotients are slow.
- `-0` is treated as `0`.

## Testing

```bash
bash run_tests.sh
```
