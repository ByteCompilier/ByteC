# ByteC 1.0.1 — Patch Release

This patch release focuses on improving the preprocessor, fixing path handling, and cleaning up the project configuration.

## What's Changed

### Fixed
- Fixed `INCLUDE` path reconstruction to preserve spaces between path arguments.
- Improved preprocessor argument parsing by using ByteC's parser instead of the previous direct `sscanf` approach.
- Updated the preprocessor's handling of additional arguments.

### Improved
- Updated version information to correctly report **ByteC 1.0.1**.
- Disabled compiler-specific C extensions to keep the project closer to standard C11.
- Refined the CMake build configuration.

### Cleanup
- Removed the unused `libterm` component from the repository.

## Version
**1.0.1**

Thank you for using ByteC!