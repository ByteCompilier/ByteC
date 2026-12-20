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