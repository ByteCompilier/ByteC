# ByteC tests

This directory contains ByteC source tests and a generated critical arithmetic matrix.

## Directories and files

- `vm/` — arithmetic, registers, comparisons, jumps, calls, argument passing, and stack operations.
- `std/` — programs that include and exercise files from `../std`.
- `errors/` — negative inputs that verify error handling, including stack underflow, overflow, and the fatal `ERROR` preprocessor directive.
- `preprocessor/` — preprocessing diagnostics, including non-fatal `WARNING` behavior.
- `ffi/` — Windows-only tests for DLL loading, exported function lookup, and native calls.
- `critical/` — numbered critical regression tests.
- `critical_matrix.py` — generates 500 additional deterministic arithmetic boundary cases covering `ADD`, `SUB`, `MUL`, `DIV`, and `MOD`.
- `run_tests.py` — discovers source tests and executes the generated matrix.

## Running the complete suite

From the repository root:

```cmd
python tests/run_tests.py path\to\ByteC.exe
```

Each test runs in a separate ByteC process. Generated test files are temporary and are removed automatically after the run. FFI tests run on Windows only; they are automatically skipped on other operating systems.

You can also run an individual source test:

```cmd
bytec tests\vm\test_add.bytec
bytec tests\vm\test_call.bytec
bytec tests\vm\test_stack_lifo.bytec
bytec tests\errors\test_stack_underflow.bytec
bytec tests\std\test_math_abs.bytec
```

## Stack test coverage

The stack tests cover:

- Pushing integer literals and register values.
- Last-in, first-out ordering.
- Restoring values into all five general-purpose registers.
- Signed 64-bit boundary values.
- The full 1000-element stack capacity.
- `STACK_SIZE` on an empty stack and after `PUSH`/`POP` operations, including writing the result to a selected register.
- Stack underflow, stack overflow, and invalid POP destination registers.

## Notes

- Labels use the ByteC syntax `: label_name` (colon, one space, then the label name).
- The test programs are independent; run each file in a fresh process.
- Expected output is recorded in comments using `@expect-*` directives.
- Random-number tests must be checked by range, not by comparing against one fixed output.
- The generated arithmetic matrix avoids signed-overflow inputs and uses non-zero divisors.
- A process crash is a test failure, not a successful error-handling result.


## Variable test coverage

The variable tests cover:

- Declaring a numeric variable from an integer literal.
- Initializing a variable from a general-purpose register.
- Reading a variable into a register with `VAR_GET`.
- Updating a variable from a register or integer literal with `VAR_PUT` and reading the updated value back.
- Rejecting duplicate declarations, missing variables, invalid registers, and invalid literal values.


## Preprocessor diagnostic coverage

- `WARNING` prints its message and allows the source program to continue.
- `ERROR` prints its message and exits preprocessing with a non-zero status before the program runs.
