# C Preprocessor Tool – mypreprocessor

## Project Description
This project implements a basic C preprocessor tool named `mypreprocessor`.

It processes a C source file and generates a `.i` output file.

## Features
1. Removes single-line and multi-line comments.
2. Includes header file contents.
3. Replaces object-like and function-like macros.
4. Accepts the input filename through command-line arguments.
5. Generates an output file with the `.i` extension.

## Project Files
- `main.c` – Main program.
- `header.h` – Function declarations.
- `remove.c` – Comment removal.
- `header_include.c` – Header file inclusion.
- `macro.c` – Macro replacement.
- `makefile` – Build instructions.
- `abc.c` – Sample input file.
- `myheader.h` – Sample user-defined header.

## Compilation
```bash
gcc -Wall -Wextra main.c remove.c header_include.c macro.c -o mypreprocessor
```

## Execution
```bash
./mypreprocessor abc.c
```

## Output
The preprocessor generates `abc.i` in the project directory.