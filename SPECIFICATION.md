# This is ByteC programming language specification

## Main idea!
Small core, endless possibilities.

## Registers and memory
In ByteC we have 5 general purpose registers `a, b, c, d, e` with type `int64_t` and 1 compare register `ZS` with type `int8_t`.\
Also ByteC has stack with type `int64_t`. Stack has 1000 elements for max.\
ByteC has variables with `int64_t` type. 
Variables can be created maximum memory in computer.
## Instructions
MOV - Move value or register value to register (general purpose) Example: `MOV a 40`\
ADD - Adds value or register value with register value and put in register(general purpose) Example: `ADD a 56` C variation `a = a + 56`\
SUB - Subs value or register value with register value and put in register(general purpose) Example: `SUB a 56` C variation `a = a - 56`\
MUL - Multiples value or register value with register value and put in register(general purpose) Example: `MUL a 56` C variation `a = a * 56`\
DIV - Divs value or register value with register value and put in register(general purpose) Example: `DIV a 56` C variation `a = a / 56`\
INC - increments a register(general purpose) Example: `INC a` C variation `a++`\
DEC - decrements a register(general purpose) Example: `DEC a` C variation `a--`\
MOD - Mods value or register value with register value and put in register(general purpose) Example: `MOD a 56` C variation `a = a % 56`\
CMP - Compares values , registers and values or registers Example: CMP a == b\
Available operators are `==, >=, <=, <, >, !=`\
JIT - Jumps to label if Compares is true\
JIF - Jumps to label if Compares is false\
JMP - Jumps to label anyway\
NEG - Negative registers value\
PR - Print value or register value(general purpose and compare)\
PRINTSTR - Print string with 4 words\
IN - Input value to register\
PUSH - push value or register value(general purpose) to stack\
POP - pops value from stack to register(general purpose)\
STACK_SIZE - returns stack size to register\
CALL - Call function max 2 arguments\
ARG - Put argument from buffer to register (1 or 2)\
RET - Returns value to register\
INCLUDE - include library to main file\
MODULE - turn-on built-in module\

## Default values
By default, when ByteC's interpreter starts up registers are 0. In functions and arguments it is 0.
## Functions work
When we call function for example
``` ByteC
CALL add 1 2 

JMP end

: add 
ARG 1 a
ARG 2 b
ADD a b
RET a

: end
```
ByteC creates new scope 





