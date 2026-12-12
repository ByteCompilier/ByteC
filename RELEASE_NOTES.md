# ByteC RC3

## Release Notes

ByteC RC3 focuses on interpreter reliability, safer string handling, and improvements to the preprocessing workflow.

### Improvements

- Improve string buffer handling by replacing unsafe `strcpy` calls with bounded `snprintf` operations.
- Improve command-name normalization by safely converting characters with `toupper()`.
- Improve preprocessing configuration documentation with clearer examples and explanations.
- Clarify how `preprocess_file`, `preprocess_filename`, and `run:file` work together.

### Bug Fixes

- Prevent the preprocessor from overwriting `prep.bc` when it is also specified as the input file.
- Fix undefined behavior when converting characters to uppercase.
- Reduce the risk of buffer overflows when copying package names and file paths.
- Improve error handling when preprocessing cannot proceed.

### Documentation

- Update the README configuration guide.
- Add practical examples for preprocessing and direct execution.
- Clarify optional dependency configuration through the `[library]` section.

---

**ByteC RC3 — Reliability improvements and bug fixes.**