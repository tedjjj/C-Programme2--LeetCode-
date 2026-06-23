# Compiler Intermediate Code Representations (IR) in C

This repository contains a C program developed for a Compiler Design / Code Generation practical lab (TP). The program demonstrates the generation and visualization of three major types of **Intermediate Representations (IR)** commonly used by compilers: **Quadruples**, **Triples**, and **Indirect Triples**.

---

## 💡 The Problem It Solves

When compilers translate source code written in a high-level programming language into target machine code, they use intermediate languages to perform analysis and optimizations. 

This project solves the educational and practical problem of showcasing the structural and memory tradeoffs of the three main IR formats using simple mathematical assignments:

1. **Quadruples (Quadruplets):** 
   - **Structure:** `(Operator, Argument 1, Argument 2, Result)`
   - **Tradeoff:** Very easy to read and optimize locally, but requires explicit allocation and naming of temporary variables (like `t1`, `t2`, etc.).

2. **Triples (Triplets):** 
   - **Structure:** `(Operator, Argument 1, Argument 2)`
   - **Tradeoff:** Saves memory by eliminating the "Result" column. Temporary variables are represented implicitly via memory pointers (or array indices) referencing previous expressions. However, this makes code optimization and instruction reordering difficult, because moving one triple requires updating all pointers pointing to it.

3. **Indirect Triples (Triplets Indirects):**
   - **Structure:** Decoupled list of Triples + an Array of pointers to these Triples.
   - **Tradeoff:** Solves the main limitation of Triples. Since instruction execution is driven by an array of pointers, optimizing compilers can reorder, insert, or delete instructions during optimization phases by simply shuffling pointers in the array without physically modifying the underlying Triples in memory.

---

## 🛠️ Features & Operations

The program parses an input `.txt` file containing expression assignments (e.g., `t1 := a + b`, `x := t1 * 2`) and supports the following constructs:
* **Binary Operators:** addition (`+`), subtraction (`-`), multiplication (`*`), and division (`/`).
* **Unary Operators:** unary minus (`uminus`) and square root (`sqrt`).
* **Assignments:** standard variable assignments (`:=`).
* **Interactive CLI Menu:** Let's you load a text file and dynamically display the generated Quadruples, Triples, or Indirect Triples tables.

---

## 📂 Codebase Structure

The project is modularly split into the following files:

* **`MAIN_duTP.c`**: The main entry point featuring the CLI menu loop.
* **`READ_TEXT_FILE.c`**: Lexical cleaner and file reader that tokenizes statements and populates the expression queue.
* **`structer_queue_expression.h`**: Queue data structure implementation to store raw expression lines.
* **`QUADRUPLE.h`** & **`modules_quadruple.c`**: Definition, allocation, parsing, and node insertion modules for **Quadruples**.
* **`TRIPLES.h`** & **`modules_triples.c`**: Definition, pointer-based argument structures, parsing, and node insertion modules for **Triples**.
* **`indirect_triples.h`** & **`modules_indirect_triples.c`**: Definition, pointer-array mapping, and node insertion modules for **Indirect Triples**.
* **`Display_*.c`**: Dedicated formatting print-helpers to output tables in a readable shell UI format.

---

## 🚀 How to Compile and Run

### 📋 Prerequisites
You will need a C compiler (such as `gcc` / MinGW on Windows).

### ⚙️ Compilation
Open a terminal in the project directory and run:

```bash
gcc -o main MAIN_duTP.c
```

### 🏃 Execution
1. Run the compiled executable:
   ```bash
   ./main
   ```
2. Enter the exact name of your expression file (e.g., `exp1.txt`, `exp2.txt`, `exp3.txt` which are provided in the directory).
3. Use the CLI menu to display the generated IR tables.

### 📝 Input File Format Example (`exp1.txt`)
```text
t1 := a+b
x := t1*t1
```
