# ByteC 1.1.1

This release focuses on bug fixes, improved stability, installer improvements, and better argument validation.

## Bug Fixes

### Virtual Machine
- Fixed argument validation for the `PUSH` instruction. Extra arguments are now rejected.
- Fixed argument validation for the `POP` instruction. Extra arguments are now rejected.

### Preprocessor
- Fixed case sensitivity of the `INCLUDE` directive. It is now recognized regardless of letter case.
- Improved validation of preprocessor filenames to prevent using filenames containing `prep.bc`.
- Fixed Windows filename handling by normalizing input paths to lowercase.
- Optimized filename processing by calculating string length only once instead of calling `strlen()` on every loop iteration.

### BPM
- Fixed argument validation order in command handling to avoid accessing `argv[1]` before checking the argument count.
- Improved command-line argument handling for `help`, `list`, `init`, and `search`.

### Installer and Uninstaller
- Added silent installation support through the `/S` argument.
- Added silent uninstallation support through the `/S` argument.
- Fixed a file handle leak when writing embedded installation resources fails.
- Improved error handling when closing extracted resource files.
- Added separate error reporting for resource writing and resource closing failures.

## Testing
- Performed a complete project rebuild.
- Successfully passed all generated tests.

## Compatibility
- Windows support maintained.
- No breaking changes to the ByteC language syntax.

---

**Thank you for using ByteC!**

Small core, endless possibilities.