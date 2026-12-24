# ByteC 1.4.0 — Variable Support

ByteC 1.4.0 introduces **named variables**, making it easier to store, retrieve, and update values without relying exclusively on registers.

## What's New

### Variables

Three new instructions are available:

- `INT <name> <value/reg>` — declares a variable and initializes it with an integer literal or register value.
- `VAR_GET <name> <reg>` — reads a variable into a general-purpose register.
- `VAR_PUT <name> <value/reg>` — updates an existing variable using an integer literal or register value.

Variables store signed 64-bit integer values.

### Example

```asm
INT score 10

VAR_GET score a
PR a

MOV b 25
VAR_PUT score b

VAR_GET score a
PR a

VAR_PUT score 50
VAR_GET score a
PR a
```

Expected output:

```text
10
25
50
```

## VS Code Extension

The ByteC Language Support extension has also been updated:

- Added syntax highlighting for variable instructions.
- Added autocompletion for `INT`, `VAR_GET`, and `VAR_PUT`.
- Updated variable instruction descriptions.

Extension version: `0.0.6`.

## Tests and Examples

- Added variable usage examples.
- Added tests for variable declaration, initialization, reading, and updating.
- Added error tests for duplicate declarations, missing variables, invalid registers, and invalid values.
- Updated test documentation.

## Documentation

Updated the main README and VS Code extension documentation to cover the new functionality.

## Compatibility

ByteC 1.4.0 introduces variable support while retaining the existing instruction set and register behavior.

---

**ByteC 1.4.0 — Small core, endless possibilities.**