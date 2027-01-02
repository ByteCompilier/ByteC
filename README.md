# ByteC 🚀
[![ByteC Cross-Platform CI](https://github.com/ByteCompilier/ByteC/actions/workflows/cross-platform.yml/badge.svg)](https://github.com/ByteCompilier/ByteC/actions/workflows/cross-platform.yml)
[![Windows Tests](https://github.com/ByteCompilier/ByteC/actions/workflows/tests-windows.yml/badge.svg?branch=master)](https://github.com/ByteCompilier/ByteC/actions/workflows/tests-windows.yml)

> **Developer availability notice (December 25, 2026 – January 9, 2027):** The primary developer will be unavailable during this period. Development, maintenance, issue responses, and pull request reviews may be paused or delayed. Regular development activities are expected to resume on **January 10, 2027**. Thank you for your understanding!
<!--
<p align="center">
  <img src="./assets/bytec-rc2-coming-soon.svg" alt="ByteC Release Candidate 3 — Released" width="100%">
</p>
-->
ByteC is a lightweight low-level programming language that emulates a custom virtual 64-bit processor. The entire toolchain (interpreter, installer, and uninstaller) is written in pure C11 for maximum performance and zero dependencies.

## 💻 Architecture & Specifications
Since ByteC emulates an 64-bit architecture, it operates with strict hardware-like constraints:
* **Registers:** 5 general-purpose 64-bit registers: `a`, `b`, `c`, `d`, and `e` and 1 8-bit condition register `ZS`.
* **Memory Type:** Strict fixed-width data types via `<stdint.h>` (`int64_t`).

## 🛠️ Instruction Set (Syntax)

### Data & Math
* `MOV <reg> <val/reg>` — Move a value or another register's content into the target register.
* `ADD <reg> <val/reg>` — Add a value or register content to the target register *(Example: `ADD a 89` or `ADD a b`)*.
* `SUB <reg> <val/reg>` — Subtract a value or register content from the target register.
* `MUL <reg> <val/reg>` — Multiply the target register by a value or another register.
* `DIV <reg> <val/reg>` — Divide the target register by a value or another register.
* `MOD <reg> <val/reg>` — Store the remainder after dividing the target register by an integer value or another register. The divisor must not be zero. (Example: `MOD a 5` or `MOD a b`).
* `NEG <reg>` — Negate the number inside the specified register (makes it negative).
* `PR <reg>` — Print the current register value to the screen/terminal.
* `PUSH <reg/val>` — Move number or register to stack.
* `POP <reg>` — Move last stack number to register.
* `STACK_SIZE <reg>` — Store the current number of values on the data stack in the specified register (0 when empty).
* `JMP <label>` — Jump to label.
* `JIT <label>` — Jump to label if CMP return's 1.
* `JIF <label>` — Jump to label if CMP return's 0.
* `CMP <reg/val> <operator> <reg/val>` — If condition true it move's 1 to ZS register else move's 0(Example: `CMP a > 56`).
* `INC <reg>` — Increment a register.
* `DEC <reg>` — Decrement a register.
* `CALL <function name> <arg1> <arg2>` — Call a function with optional arguments.
* `RET <reg>` — Return to function call and return value of register.
* `ARG <reg> <arg number> ` — Put argument to register.
* `INCLUDE <lib>` — Include a library code.
* `MODULE <module name>` — Enable a built-in module (for example, `MODULE audio`).
* `IN <reg>` — Input user to register
* `PRINTSTR <text>` — Print your string
* `WARNING <message>` — Print a preprocessing warning and continue processing the source file.
* `ERROR <message>` — Print a preprocessing error and stop processing with a non-zero exit status.

### Variables

ByteC supports named numeric variables. A variable is declared with `INT`, read with `VAR_GET`, and updated with `VAR_PUT`.

```bytec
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

#### Variable instructions

| Instruction | Syntax | Description |
| :--- | :--- | :--- |
| `INT` | `INT <name> <value/reg>` | Declare and initialize a numeric variable. The initial value can be an integer literal or one of the general-purpose registers (`a`–`e`). |
| `VAR_GET` | `VAR_GET <name> <reg>` | Read a variable's value into a general-purpose register. |
| `VAR_PUT` | `VAR_PUT <name> <value/reg>` | Update an existing variable using an integer literal or a general-purpose register (`a`–`e`). |

Variable names must be unique within the running program. The current implementation supports signed 64-bit integer values. When a register is used, it must be one of `a`, `b`, `c`, `d`, or `e`; `ZS` is not a general-purpose data register.

### Internal Modules: `MODULE`

The `MODULE` instruction enables built-in ByteC modules, which provide additional commands. It is distinct from `INCLUDE`, which inserts source-library code.

```bytec
MODULE audio
```

Place the module declaration before commands belonging to that module.

### Windows FFI Module

The FFI module allows ByteC programs to load a Windows DLL and call a small set of exported native functions. Enable it with `MODULE ffi`.

```bytec
MODULE ffi
LOAD_FFI kernel32.dll
CALL_FFI GetCurrentProcessId i64
PR a
FREE_FFI
```

The example calls the Windows `GetCurrentProcessId` function. Its `i64` result is placed in register `a`.

| Command | Description |
| :--- | :--- |
| `LOAD_FFI <dll path>` | Load a Windows DLL. |
| `CALL_FFI <function> <return type> [arg1] [arg2]` | Call an exported function with zero, one, or two integer arguments. |
| `FREE_FFI` | Unload the currently loaded DLL. |

Supported return types are `i64` and `void`. Arguments are decimal integer literals; returned `i64` values are stored in register `a`. The DLL function's real signature must match the selected return type and argument count exactly.

**Important:** FFI is Windows-only in the current implementation. A DLL runs native code inside the ByteC process, so only load DLLs you trust. This initial version supports at most two `int64` arguments and does not support pointers, strings, floating-point values, structures, or callbacks.
### 🔊 Audio Module

ByteC's Audio module is built on Raylib audio functionality. Enable it with `MODULE audio` before using Audio commands:

```bytec
MODULE audio
AUDIO_INIT
; Audio commands here
AUDIO_CLOSE
```

**Audio device and master volume**

| Command | Description |
| :--- | :--- |
| `AUDIO_INIT` | Initialize the audio device and set initial master volume. |
| `AUDIO_CLOSE` | Close the audio device. |
| `AUDIO_READY` | Store audio-device readiness (1/0) in register `a`. |
| `AUDIO_VOLUME <value>` | Set master volume using ByteC's 0–10 scale (5 = 50%). |
| `AUDIO_GET_VOLUME` | Read master volume into register `a`, scaled to 0–10. |

**Wave and Sound resources**

| Command | Description |
| :--- | :--- |
| `AUDIO_LOAD_WAVE <file>` | Load a Wave file. |
| `AUDIO_UNLOAD_WAVE <index>` | Unload a Wave resource. |
| `AUDIO_IS_WAVE_VALID <index>` | Check Wave validity; result is stored in register `a`. |
| `AUDIO_WAVE_CROP <index> <start frame> <end frame>` | Crop Wave data to a frame range; use a range suitable for the loaded file. |
| `AUDIO_LOAD_SOUND <file>` | Load a Sound file. |
| `AUDIO_LOAD_SOUND_FROM_WAVE <wave index>` | Create a Sound from a loaded Wave. |
| `AUDIO_LOAD_SOUND_ALIAS <sound index>` | Create an alias of an existing Sound. |
| `AUDIO_UNLOAD_SOUND <index>` | Unload a Sound resource. |
| `AUDIO_UNLOAD_SOUND_ALIAS <index>` | Unload a Sound alias. |
| `AUDIO_IS_SOUND_VALID <index>` | Check Sound validity; result is stored in register `a`. |
| `AUDIO_EXPORT_WAVE <index> <file>` | Export Wave data to an audio file. |
| `AUDIO_EXPORT_WAVE_AS_CODE <index> <file>` | Export Wave data as source code. |

**Playback and sound settings**

| Command | Description |
| :--- | :--- |
| `AUDIO_PLAY_SOUND <index>` | Play a Sound. ByteC currently waits for the sound to finish before continuing. |
| `AUDIO_STOP_SOUND <index>` | Stop a Sound. |
| `AUDIO_PAUSE_SOUND <index>` | Pause a Sound. |
| `AUDIO_RESUME_SOUND <index>` | Resume a paused Sound. |
| `AUDIO_IS_SOUND_PLAYING <index>` | Check playback status; result is stored in register `a`. |
| `AUDIO_SET_SOUND_VOLUME <index> <volume>` | Set Sound volume from 0.0 to 1.0. |
| `AUDIO_SET_SOUND_PITCH <index> <pitch>` | Set Sound pitch (1.0 is normal). |
| `AUDIO_SET_SOUND_PAN <index> <pan>` | Set stereo pan from -1.0 (left) to 1.0 (right). |

Wave and Sound resources use separate index lists starting at `0`. Sound aliases have their own list and must be released with `AUDIO_UNLOAD_SOUND_ALIAS`. Unload resources when finished and close the audio device before exiting.

### Standard Library

ByteC's standard library is distributed as source files in the `std/` directory. Use `INCLUDE` to load a library file, then call its functions with `CALL`.

#### Math — `std/math.bytec`

Include it with:

```bytec
INCLUDE .\\std\\math.bytec
```

| Function | Arguments | Description |
| :--- | :--- | :--- |
| `abs` | `value` | Returns the absolute value of an integer. |
| `min` | `first, second` | Returns the smaller of two integers. |
| `max` | `first, second` | Returns the larger of two integers. |
| `sign` | `value` | Returns `-1` for a negative value, `0` for zero, or `1` for a positive value. |
| `pow` | `base, exponent` | Raises an integer base to a non-negative integer exponent using integer multiplication. |

Example:

```bytec
INCLUDE .\\std\\math.bytec

CALL abs -42
PR a

CALL max 12 30
PR a

CALL pow 2 8
PR a
```

#### Random — `std/random.bytec`

Include it with:

```bytec
INCLUDE .\\std\\random.bytec
```

| Function | Arguments | Description |
| :--- | :--- | :--- |
| `setrandom` | `seed` | Sets the random-number seed. Pass `-1` to seed from the current time. Returns `0`. |
| `random` | `minimum, maximum` | Returns a random integer in the inclusive range. The maximum must be positive and the minimum must not exceed it. |
| `random_bool` | — | Returns either `0` or `1`. |
| `random_sign` | — | Returns either `-1` or `1` (never zero). |
| `random_bit` | — | Returns `0` or `1`. |
| `random_digit` | — | Returns an integer from `0` to `9`. |
| `random_percent` | — | Returns an integer from `0` to `100`. |
| `random_byte` | — | Returns an integer from `0` to `255`. |
| `random_positive` | `minimum, maximum` | Returns a positive integer in the requested range. Returns `0` if the bounds cannot describe a positive range. |
| `random_negative` | `minimum, maximum` | Repeatedly generates values in the requested range until it gets a negative integer. The minimum must be negative. |
| `random_nonzero` | `minimum, maximum` | Repeatedly generates values in the requested range until it gets a non-zero integer. The range must contain at least one non-zero value. |

Example:

```bytec
INCLUDE .\\std\\random.bytec

CALL setrandom -1
CALL random 1 100
PR a

CALL random_bool
PR a
```

All standard-library functions that return a value place that result in register `a`. The random functions use ByteC's built-in random syscall internally.

### Syscall
* `__syscall__->SETRANDOM` — SRAND but in ByteC!
* `__syscall__->RANDOM` — RAND but in ByteC!

---

## 🚀 How to Install & Run (Windows)

1. Download the standalone `bytec_installer.exe`.
2. Run the installer. It will safely extract the compiler into `C:\\Program Files\\ByteC`.
3. Open CMD/Terminal directly in the installation directory (`C:\\Program Files\\ByteC`).
4. Run commands:
   ```bash
   bytec --version  # To verify your installation
   bytec <filename> # To execute your ByteC code files
   ```
## Macro flags
Please add these flags at the top of main.c!\
`#define _NO_AUDIO` - Off raylib audio library! COMMENT: good for linux or other OS without Windows!

## 🖥️ Supported Operating Systems

### Windows

| Version | Support and requirements |
| :--- | :--- |
| Windows 7 | Supported after installing the required Windows updates, including Service Pack 1 (SP1). |
| Windows 8 | Supported after installing the required Windows updates. |
| Windows 8.1 | Fully supported. No additional compatibility updates are required. |
| Windows 10 | No additional compatibility updates are required. |
| Windows 11 | No additional compatibility updates are required. |

Windows 8.1 and newer versions can run ByteC without installing additional compatibility updates.

### Linux

Linux support is partial. The **main ByteC interpreter** can run on Linux, but the complete Windows toolchain is not available there. Components such as the installer, uninstaller, and BPM are not currently supported on Linux.

## ❌ How to Uninstall
1. Run `bytec_uninstaller.exe` inside your installation folder.
2. The uninstaller will safely wipe out the binary files and clean up the directory automatically.

---
## ⚙️ Configuration Files

ByteC supports INI configuration files for preprocessing, package installation, and selecting the ByteC file to execute.

### Creating a starter configuration with BPM

Run this command from your project directory:

```cmd
bpm init
```

BPM creates:
- `conf.ini` with the `[preprocess]`, `[library]`, and `[run]` sections.
- The `libs\\` directory and its `.parsed_version` package metadata file.

The generated file is a template. Review its paths and values before running the project.

**Important:** `bpm init` creates or overwrites `conf.ini` and resets `libs\\.parsed_version`. Back up those files first if they contain settings or package metadata you want to keep. Existing package directories inside `libs\\` are not removed.

### Running a project

Run ByteC with the configuration file:

```cmd
bytec --conf conf.ini
```

### Configuration structure

A typical project that preprocesses `main.bytec` into `prep.bc` can use:

```ini
[preprocess]
preprocess_file = true
preprocess_filename = main.bytec

[library]
libraries = raylib,json,sqlite

[run]
file = prep.bc
```

### Configuration sections

**`[preprocess]` — Source preprocessing**

| Key | Description |
| :--- | :--- |
| `preprocess_file` | Enables or disables preprocessing. Defaults to `true` when omitted. |
| `preprocess_filename` | Input source file passed to the preprocessor. Set this explicitly for the normal preprocessing workflow. |

For the normal configuration-based workflow, enable preprocessing, set `preprocess_filename` to the source file you want to process, and set `run:file` to `prep.bc`. The preprocessor reads the source file and writes the processed program to `prep.bc`; the interpreter then executes `prep.bc`.

For example, if `main.bytec` is the source file:

```ini
[preprocess]
preprocess_file = true
preprocess_filename = main.bytec

[run]
file = prep.bc
```

If `preprocess_filename` is omitted while preprocessing is enabled, ByteC uses the path from `run:file` as the preprocessor input. The execution target remains `run:file`, so this fallback is **not** the normal way to run a preprocessed program. To run the generated output, explicitly set `preprocess_filename` to the source file and `run:file` to `prep.bc`.

If `preprocess_file = false`, preprocessing is skipped and `run:file` must point directly to the ByteC source file to execute. In this mode, `preprocess_filename` is ignored.

**`[library]` — Dependencies**

| Key | Description |
| :--- | :--- |
| `libraries` | Optional comma-separated list of package names to install through BPM before execution. |

Example:

```ini
[library]
libraries = raylib,json,sqlite
```

ByteC runs `bpm install` for each package in the list. If the `[library]` section or the `libraries` key is omitted, or the value is empty, dependency installation is skipped. Keep package names comma-separated without spaces around the commas.

**`[run]` — Execution target**

| Key | Description |
| :--- | :--- |
| `file` | Path to the ByteC file that the interpreter opens. Required. |

- With preprocessing enabled and an explicit `preprocess_filename`, this is normally `prep.bc`.
- With preprocessing disabled, this is the source file you want to execute.

### Configuration checklist

- Provide `run:file`; it is always required.
- For preprocessing, set `preprocess_file = true`, provide `preprocess_filename`, and normally set `run:file = prep.bc`.
- To execute a source file directly, set `preprocess_file = false` and point `run:file` to that source file.
- Add `libraries` only when BPM should install dependencies before execution.
- Make sure all configured paths are valid relative to the process's working directory, or use valid absolute paths.

### Minimal configuration examples

Preprocess a source file and execute the generated output:

```ini
[preprocess]
preprocess_file = true
preprocess_filename = main.bytec

[run]
file = prep.bc
```

Execute a ByteC file directly without preprocessing:

```ini
[preprocess]
preprocess_file = false

[run]
file = main.bytec
```

The `[library]` section is optional in both cases.

---

## 🐛 Have an Issue?
If you find any bugs, edge cases, or memory issues, please feel free to open a **GitHub Issue** in this repository. Our code is automatically analyzed by GitHub CodeQL to ensure top-tier code quality!
## 🤝 Want to Code with Me?
I am looking for contributors to develop ByteC together! If you love low-level programming, compiler design, and pure C, please send me an email or open an issue. I will gladly add you to our GitHub Organization as a team member!

---
## 📑 License
Distributed under the MIT License. See `LICENSE` for more information.

---
## 📚 Examples

The `examples/` directory contains runnable, focused ByteC programs. Existing examples are preserved.

### Language basics

- [`calc.bytec`](examples/calc.bytec) — interactive calculator with arithmetic and branches.
- [`arithmetics.bytec`](examples/arithmetics.bytec) — arithmetic operations and register values.
- [`comparison.bytec`](examples/comparison.bytec) — comparison and conditional jumps.
- [`count_loop.bytec`](examples/count_loop.bytec) — counting loop.
- [`factorial.bytec`](examples/factorial.bytec) — factorial calculation using a loop.
- [`functions.bytec`](examples/functions.bytec) — function calls, arguments, and return values.
- [`stack.bytec`](examples/stack.bytec) — basic stack operations using `PUSH` and `POP`.
- [`stack_size.bytec`](examples/stack_size.bytec) — inspect the current stack size before and after stack operations.
- [`ffi_process_id.bytec`](examples/ffi_process_id.bytec) — call the Windows `GetCurrentProcessId` function through FFI.
- [`input_compare.bytec`](examples/input_compare.bytec) — input and branching based on comparison.
- [`rand_game.bytec`](examples/rand_game.bytec) — random number guessing game.
- [`random_number.bytec`](examples/random_number.bytec) — generate and print a random number.

### Audio examples

Audio samples require a supported audio file in the program's working directory; the example filenames can be changed to match your file.

- [`audio_device.bytec`](examples/audio_device.bytec) — initialize/check the device and set master volume.
- [`audio_play_sound.bytec`](examples/audio_play_sound.bytec) — load, validate, and play a sound.
- [`audio_sound_settings.bytec`](examples/audio_sound_settings.bytec) — adjust Sound volume, pitch, and pan.
- [`audio_wave_export.bytec`](examples/audio_wave_export.bytec) — load/validate Wave and export audio and code.
- [`audio_wave_crop.bytec`](examples/audio_wave_crop.bytec) — crop Wave frames and export the result; adjust the frame range for your audio file.
- [`audio_alias.bytec`](examples/audio_alias.bytec) — create and unload a Sound alias.

Example execution from the repository root:

```cmd
bytec examples\\count_loop.bytec
```

---
## 📦 ByteC Package Manager (`bpm`)

**BPM** is the official lightweight package manager for ByteC. It automatically downloads, unpacks, tracks versions, and updates community libraries from the [BPM-registry](https://github.com/bytecompilier/bpm-registry).

### Commands

| Command | Description |
| :--- | :--- |
| `bpm install <pkg1> [pkg2 ...]` | Download and install one or more libraries into `.\\libs\\` |
| `bpm remove <pkg1> [pkg2 ...] [-y]` | Remove installed libraries (use `-y` to skip confirmation) |
| `bpm update` | Check all installed libraries and update outdated ones |
| `bpm list` | Display all installed packages and their local versions |
| `bpm init` | Initialize a project by creating a starter `conf.ini` and the local `libs/` package directory/metadata file |
| `bpm help` | Show the colored CLI help menu |
| `bpm search <pkg>`       | Search ByteC package in BPM-registry                           |

### Examples

```cmd
:: Install multiple libraries at once
bpm install add std

:: View installed packages and versions
bpm list

:: Update all installed libraries to their latest versions
bpm update

:: Initialize a new project (creates conf.ini and libs/)
bpm init

:: Search packages
bpm search std

:: Remove libraries without confirmation prompts
bpm remove add std -y
```

### Package Metadata Format

Packages in `BPM-registry` use a clean `key=value` INI format:
```ini
url=https://github.com
version=1.0.0
author=username
description=Short description of the ByteC library
```


### Preprocessor diagnostics: `WARNING` and `ERROR`

ByteC supports two preprocessor directives for reporting diagnostics. They are handled before the resulting program is executed.

```bytec
WARNING This value is experimental
MOV a 42
PR a
```

`WARNING` prints the supplied message and continues preprocessing, so the program can still run. `ERROR` prints an error message and terminates preprocessing with a failure status; instructions after it are not executed:

```bytec
ERROR Required configuration is missing
; This line is never processed after ERROR
MOV a 42
PR a
```

Use `WARNING` for non-fatal situations and `ERROR` when the source cannot safely continue.
