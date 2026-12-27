# ByteC 1.4.1

## Overview

This update focuses on documentation, website improvements, release management, platform-related build preparation, and several internal fixes.

## Website & Documentation

- Refreshed the official ByteC website for version 1.4.0.
- Added a comprehensive HTML language manual.
- Expanded online documentation with instruction references and examples.
- Added examples demonstrating named variables and stack operations.
- Improved website navigation, styling, and responsive layouts.
- Added a seasonal New Year banner and snowfall effect.
- Added a developer availability notice.

## Downloads & Release History

- Introduced a dedicated Downloads and Releases page.
- Added automatic release retrieval through the GitHub Releases API.
- Added direct download links for release assets.
- Added release search and stage filters.
- Added archived release labels.
- Improved automatic detection of Alpha, Beta, and Release Candidate versions, including numbered stages.
- Added downloadable file sizes and improved release presentation.

## Core & Internal Improvements

- Improved integer parsing for signed 64-bit values.
- Fixed numeric argument handling in variable operations.
- Simplified the implementation of the `NEG` instruction.
- Reduced the size of internal variable type storage.
- Added initial platform-specific compilation guards.
- Added a compile-time option to disable audio support using `_NO_AUDIO`.
- Restricted Windows-specific FFI code to Windows builds.

## Build System

- Started separating Windows-specific build components from the main interpreter.
- Added conditional handling for Windows resource compilation and installer components.
- Prepared parts of the project for future cross-platform build support.

## Notes

This update primarily improves the project's documentation, website, release distribution experience, and internal implementation.

Full Linux support is not yet guaranteed.

---

**Small core. Endless possibilities.**