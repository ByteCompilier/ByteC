# ByteC — To-do List

**Current version:** 1.0.1

This document contains planned development tasks and improvements for ByteC. Already implemented features and testing-only tasks are excluded.

## 1. Main Interpreter (VM)

**Where to work:** `src/vm/`

- [ ] Improve interpreter performance.
- [ ] Optimize memory usage.
- [ ] Improve error reporting.
- [ ] Improve the internal VM architecture.
- [ ] Reduce unnecessary resource usage.
- [ ] Make optimizer for interpretator.

## 2. Parser

**Where to work:** `src/parser/`

- [ ] Improve parser architecture.
- [ ] Improve error messages and diagnostics.
- [ ] Improve handling of complex expressions and instructions.
- [ ] Make the parser easier to extend with future language features.

## 3. Preprocessor

**Where to work:** `src/preprocessor/`

- [ ] Improve preprocessing architecture.
- [ ] Improve file inclusion management.
- [ ] Make preprocessing easier to extend.
- [ ] Improve compatibility with different file path formats.

## 4. BPM Package Manager

**Where to work:** `src/bpm/`

- [ ] Improve the package management workflow.
- [ ] Improve package dependency management.
- [ ] Improve package metadata handling.
- [ ] Improve the user experience of BPM commands.
- [ ] Expand package management capabilities.

## 5. BPM Registry

**Where to work:** `ByteCompilier/BPM-registry`

- [ ] Expand the package registry.
- [ ] Improve package submission guidelines.
- [ ] Improve package metadata standards.
- [ ] Encourage community package contributions.

## 6. Installer

**Where to work:** `install.c`, `resources.rc`, and related installer files.

- [ ] Improve the installation experience.
- [ ] Improve installation customization.
- [ ] Improve installer user interface.

## 7. Uninstaller

**Where to work:** `uninstall.c` and related uninstaller files.

- [ ] Improve the uninstallation experience.
- [ ] Improve removal options.
- [ ] Improve user feedback during uninstallation.

## 8. BCode

**Where to work:** `src/BCode/bcode.c`

- [ ] Improve BCode functionality.
- [ ] Improve integration with the ByteC toolchain.
- [ ] Document the BCode format and its capabilities.

## 9. Audio Module

**Where to work:** Audio module source files.

- [ ] Expand audio module functionality.
- [ ] Add more audio-related capabilities.
- [ ] Improve audio resource management.
- [ ] Improve integration between the audio module and ByteC.

## 10. Standard Library

**Where to work:** `STD/`

- [ ] Expand the standard library.
- [ ] Add useful built-in libraries.
- [ ] Improve the organization of standard library modules.
- [ ] Document available library functions.

## 11. VS Code Extension

**Where to work:** ByteC VS Code extension repository.

- [ ] Improve language support.
- [ ] Add hover documentation.
- [ ] Add go-to-definition support.
- [ ] Improve code navigation.
- [ ] Consider adding debugging support.

## 12. Documentation

**Where to work:** `README.md` and other documentation files.

- [ ] Improve the official ByteC documentation.
- [ ] Create more practical examples.
- [ ] Write tutorials for beginners.
- [ ] Improve BPM documentation.
- [ ] Create documentation for package developers.
- [ ] Document the ByteC architecture.

## 13. Build System and CI

**Where to work:** `CMakeLists.txt`, `.github/workflows/`, and related build files.

- [ ] Improve the build system.
- [ ] Simplify the development and compilation workflow.
- [ ] Improve CI automation.
- [ ] Improve release automation.

## 14. Platform Compatibility

**Where to work:** CMake and platform-dependent source files.

- [ ] Expand Linux support.
- [ ] Improve cross-platform compatibility.
- [ ] Consider Linux support for BPM.
- [ ] Consider Linux installer and uninstaller support.
- [ ] Expand support for Windows versions.

## 15. Ecosystem

**Where to work:** Separate repositories and ByteC project pages.

- [ ] Develop support for additional code editors.
- [ ] Improve the official project website.
- [ ] Expand the BPM Registry.
- [ ] Encourage community contributions.
- [ ] Create resources for third-party developers.
- [ ] Improve the overall developer experience.

---

## Priorities

| Priority | Meaning |
|---|---|
| P0 | Essential development tasks |
| P1 | Important improvements |
| P2 | Long-term improvements and ecosystem development |

**Note:** This is a development roadmap, not a list of known bugs. Tasks can be added, removed, or reprioritized as ByteC evolves.