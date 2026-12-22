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

---

# ByteC 1.2.0

## New Features

### Windows FFI
- Added documentation for the Windows Foreign Function Interface (FFI).
- Documented `LOAD_FFI`, `CALL_FFI` and `FREE_FFI`.
- Added an example demonstrating how to call `GetCurrentProcessId` from `kernel32.dll`.
- Documented supported return types, arguments and current limitations.

## Tests
- Added a test for calling `GetCurrentProcessId`.
- Added tests for missing DLLs and missing exported functions.
- Updated the test runner to skip Windows-specific FFI tests on non-Windows platforms.

## VS Code Extension
- Added autocompletion for `LOAD_FFI`, `CALL_FFI` and `FREE_FFI` inside `MODULE ffi`.
- Added syntax highlighting for FFI instructions.
- Updated extension documentation.
- Updated the extension package version to `0.0.3`.

## Documentation
- Updated the main README with Windows FFI documentation.
- Added a reference to the new FFI example.
- Expanded the test documentation.

## Notes
- Windows FFI is currently Windows-only.
- FFI calls support up to two integer arguments.
- Native DLLs should only be loaded from trusted sources.

**Thank you for supporting ByteC!**

Repository: https://github.com/ByteCompilier/ByteC
