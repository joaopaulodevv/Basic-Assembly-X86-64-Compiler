# Basic-Assembly-X86-64-Compiler
SBas Micro-Compiler (peqcomp)
This project was developed as part of the INF1018 – Basic Software course at PUC-Rio (2025.1).
It implements a code generator (micro-compiler) in C for a simplified programming language called SBas.
The generated machine code follows the x86-64 architecture and adheres to standard C/Linux calling conventions.


Project Overview
The main goal was to implement the function:

typedef int (*funcp)();
funcp peqcomp(FILE *f, unsigned char codigo[]);
f: an already-opened text file containing the source code of a function written in SBas.

codigo[]: a memory buffer where the generated machine code is stored.

Return: a pointer to the compiled function, ready to be executed.

The compiler reads the SBas code, translates it into x86-64 machine code, stores it in executable memory, and returns a callable function pointer.

🔹 The SBas Language
SBas is a minimalistic, educational language with:

Integers only (signed, 32-bit)

Up to 5 local variables (v1 … v5)

Up to 3 function parameters (p1, p2, p3)

Integer constants in the form $n

Supported commands:

Assignment: v1 : p1 or v2 : $10

Arithmetic: v1 = v2 + $1, v3 = v1 * v2

Conditional jumps: iflez v1 5

Return: ret v1

Example:

v1 : p1
v2 = v1 + $1
ret v2
This function returns its argument plus one.

🛠 Implementation Highlights
Dynamic code generation: Writes raw machine code bytes into a memory buffer.

Executable memory handling: Uses GCC flags (-Wa,--execstack) to allow execution from the generated code.

SBas parsing: Detects and processes each command type.

Stack frame management: Follows standard calling conventions, allocating locals on the stack.

▶️ Running the Project
1. Compile
bash
Copiar
Editar
gcc -Wall -Wa,--execstack -o testapeqcomp testapeqcomp.c peqcomp.c
2. Run
bash
Copiar
Editar
./testapeqcomp my_sbas_program.sbas
Where my_sbas_program.sbas contains an SBas function.

📂 Repository Structure
peqcomp.c         # Core compiler implementation
peqcomp.h         # Function prototypes
testapeqcomp.c    # Main file for testing
testes.zip/            # Sample SBas programs used for testing
relatorio.txt     # Project report

🎯 Learning Outcomes
Implementing a JIT-style compiler in C

Understanding x86-64 assembly and machine code

Working with function pointers and executable memory

Applying Test-Driven Development (TDD) for compiler features

I received maximum grade for this project
