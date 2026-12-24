# ByteC 1.4.0 — Variable Support

## New Feature: Variables

ByteC now supports named numeric variables.

- `INT <name> <value/reg>` declares and initializes a variable.
- `VAR_GET <name> <reg>` reads a variable into a general-purpose register.
- `VAR_PUT <name> <value/reg>` updates an existing variable from an integer literal or a general-purpose register.
- Variables currently store signed 64-bit integer values.
- Variable names must be unique within a program.

## Examples and Tests

- Added a variable example demonstrating declaration, reading, updating, and reading the updated value.
- Added VM tests for literal and register initialization, reading, and writing.
- Added error tests for duplicate declarations, missing variables, invalid registers, and invalid literal values.
- Updated the test documentation.

## VS Code Extension

- Added completion support for `INT`, `VAR_GET`, and `VAR_PUT`.
- Added syntax highlighting for the new variable instructions.
- Updated the extension source version to `0.0.6` and clarified literal `VAR_PUT` completion.

## Documentation

- Updated the main README with variable syntax, behavior, and an example.
- Updated the VS Code extension README.
- Updated the test documentation.

## Compatibility

This release adds variable instructions. Existing instructions and register behavior remain unchanged.
