# ByteC Language Support

Syntax highlighting and language support for the ByteC programming language in Visual Studio Code.

## Features

- Syntax highlighting for ByteC source files, including the `WARNING` and `ERROR` preprocessor directives.
- Code completion for built-in instructions and preprocessor directives, including `WARNING`, `ERROR`, `STACK_SIZE`, `INT`, `VAR_GET`, and `VAR_PUT`.
- Preprocessor directive suggestions for `WARNING` and `ERROR`.
- Variable instruction suggestions for `INT`, `VAR_GET`, and `VAR_PUT`.
- Register suggestions (`a`, `b`, `c`, `d`, `e`, `ZS`).
- Automatic detection of functions and labels.
- Code completion for audio module instructions when `MODULE audio` is enabled.
- Code completion for FFI instructions when `MODULE ffi` is enabled.
- Suggestions for included ByteC functions and labels.

## Supported File Extensions

- `.bytec`

## Usage

Open any `.bytec` file in Visual Studio Code.

Press `Ctrl + Space` to trigger code completion.

## Requirements

- Visual Studio Code 1.150.0 or later.

## About ByteC

ByteC is a lightweight low-level programming language written in pure C11. It emulates a 64-bit virtual processor and includes its own package manager.

## License

See the ByteC project repository for license information.

## Links

- [ByteC GitHub Repository](https://github.com/ByteCompilier/ByteC)