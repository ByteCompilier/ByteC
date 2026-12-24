## Variables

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

Variable names must be unique within the running program. The current implementation supports signed 64-bit integer values. The source/destination register must be one of `a`, `b`, `c`, `d`, or `e`; `ZS` is not a general-purpose data register.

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
| `AUDIO_GET_VOLUME` | Read ma