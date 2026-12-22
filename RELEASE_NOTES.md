# ByteC 1.3.0 — Stack Size Support

## New Instruction

### `STACK_SIZE <reg>`

ByteC now officially supports the `STACK_SIZE` instruction.

- Retrieves the current number of values stored on the data stack.
- Stores the result in the specified register (`a`–`e`).
- Returns `0` when the stack is empty.
- Reflects changes after every successful `PUSH` and `POP`.
- Rejects invalid registers and additional arguments.

## Examples and Tests

- Added `examples/stack_size.bytec`.
- Added tests for empty stacks.
- Added tests for stack size changes.
- Added register selection tests.
- Added error tests for invalid registers and extra arguments.

## VS Code Extension

- Added `STACK_SIZE` code completion.
- Added syntax highlighting.
- Added an instruction description.
- Updated extension source version to `0.0.4`.

## Documentation

- Updated the main README.
- Updated the VS Code extension README.
- Updated test documentation.
- Added the new example to the examples list.

## Compatibility

This release introduces the `STACK_SIZE` instruction. Existing instructions remain unchanged.