# ByteC 1.1.0

## What's New

### Stack Support
- Added a new stack to the ByteC virtual machine.
- Stack capacity: 1000 `int64_t` values.
- Added the `PUSH` instruction to push values onto the stack.
- Added the `POP` instruction to retrieve values from the stack into registers.
- Added Stack Overflow and Stack Underflow error handling.
- Stack operations follow the LIFO (Last In, First Out) principle.

### BPM Improvements
- Fixed multiple memory leaks in BPM.
- Improved memory cleanup when archive downloads fail.
- Fixed memory leaks when opening `.parsed_version` and `conf.ini`.
- Improved resource management and error handling.

### Virtual Machine Improvements
- Improved initialization of internal VM structures, including register stack, arguments, and return stack.

### VS Code Extension
- Added syntax highlighting for `PUSH` and `POP`.
- Added autocomplete support for stack instructions.
- Added descriptions for the new instructions in completion suggestions.

## Tests and Examples
- Added tests for `PUSH` and `POP`.
- Added LIFO behavior tests.
- Added tests for all five general-purpose registers.
- Added `int64_t` boundary tests.
- Added stack capacity tests.
- Added Stack Overflow and Stack Underflow tests.
- Added invalid register handling tests for `POP`.
- Added a new `examples/stack.bytec` example.
- Updated audio examples and fixed existing example issues.
- Improved test documentation.

## Version
**1.1.0**

Thank you for supporting ByteC!