My Preprocessor in C

Overview

My Preprocessor is a mini-project developed using the C programming language to understand how preprocessing works before the actual compilation of a C program.

The project implements a simplified version of a C preprocessor by reading a source file, processing preprocessing directives, and generating an expanded source file with a ".i" extension.

The implementation is divided into independent modules to make the code organized, reusable, and easy to maintain.

Features

The project implements three major preprocessing operations:

1. Comment Removal

- Removes single-line comments ("//").
- Removes multi-line comments ("/* ... */").
- Preserves the remaining source code.

2. File Inclusion

- Identifies user-defined header files using the "#include" directive.
- Reads the contents of the specified header file.
- Inserts the header contents into the output file.
- Retains system header directives such as "#include <stdio.h>".

3. Macro Substitution

- Identifies macros declared using "#define".
- Stores macro names and their corresponding replacement values.
- Replaces occurrences of object-like macros with their defined values.
- Removes processed macro definition lines.

File Description

File| Purpose
"my_preprocessor.c"| Main controller of the project
"comment.c"| Handles comment removal
"file_including.c"| Handles header file inclusion
"macro.c"| Performs macro substitution
"header.h"| Contains function declarations
"makefile"| Automates compilation

Working Flow

The program follows these steps:

1. Accepts a C source filename through command-line arguments.
2. Opens and reads the source file.
3. Removes comments and stores the result in a temporary file.
4. Processes header file inclusion and stores the expanded content in another temporary file.
5. Performs macro substitution.
6. Generates the final ".i" output file.

     Input C File
          |
          v
    Comment Removal
          |
          v
       t1.txt
          |
          v
    File Inclusion
          |
          v
       t2.txt
          |
          v
   Macro Substitution
          |
          v
      Output .i File

Requirements

- GCC compiler
- Ubuntu/Linux environment
- Basic knowledge of C programming
- Make utility (if using the Makefile)

Compilation

Compile the project using GCC:

gcc my_preprocessor.c comment.c file_including.c macro.c -o test

Alternatively, use the Makefile if configured:

make

Execution

Run the executable by passing a C source file as an argument:

./test program1.c

After successful execution, the program generates:

program1.i

Example

Input ("program1.c"):

#include <stdio.h>

#define MAX 100

// Main function

int main()
{
    int a = MAX;
    printf("%d", a);
    return 0;
}

Expected output ("program1.i"):

#include <stdio.h>

int main()
{
    int a = 100;
    printf("%d", a);
    return 0;
}

Concepts Learned

- C file handling
- String manipulation
- Preprocessor directives
- Header file management
- Macro processing
- Modular programming
- Command-line arguments
- Makefile and compilation
- Debugging and problem-solving

Limitations

This is an educational implementation of a basic preprocessor, not a complete ISO C preprocessor. It currently supports basic object-like macros and simple user-defined header inclusion. Advanced preprocessing features are not fully implemented.

Future Enhancements

- Support for function-like macros.
- Support for nested header file inclusion.
- Improved macro expansion and validation.
- Better handling of preprocessing directives.

Author

Developed as a C programming project to explore the internal working of the C preprocessing stage.
