# ByteC — Development Update

## New Instruction: `STACK_SIZE`

- Added `STACK_SIZE <reg>` to read the current number of values stored on the data stack.
- The result is written to the specified general-purpose register.
- An empty stack reports `0`; each successful `PUSH` increases the value by one, and each successful `POP` decreases it by one.

## Examples and Tests

- Added `examples/stack_size.bytec` demonstrating stack-size checks before and after `PUSH` and `POP`.
- Added tests for an empty stack, changing stack size, register selection, an invalid destination register, and unexpected extra arguments.
- Updated the test documentation with `STACK_SIZE` coverage.

## VS Code Extension

- Added `STACK_SIZE` to instruction completion and syntax highlighting.
- Added an instruction-specific completion description.
- Updated the extension package version from `0.0.3` to `0.0.4`.

## Documentation

- Documented `STACK_SIZE <reg>` in the main README.
- Added the new stack-size example to the examples list.

Repository: https://github.com/ByteCompilier/ByteC
