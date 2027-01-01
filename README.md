# Mini-Compiler 

![C++11](https://img.shields.io/badge/C%2B%2B-11-blue?logo=cplusplus)
![Platform](https://img.shields.io/badge/interface-CLI-lightgrey)
![Deps](https://img.shields.io/badge/dependencies-none-brightgreen)

A console-based mini compiler in C++. Feed it a small C-like source file and it runs the full pipeline: **tokens → parse → semantic check → three-address code → pseudo-assembly**. It also has a symbol table you can edit (CRUD) and save/load from a file.

---

## Features

- **Lexer**: turns source into tokens with line/column info
- **Recursive descent parser**: builds an AST
- **Semantic analysis**: symbol table + error checks
- **TAC generation**: three-address code with temps (`t0`, `t1`...) and labels (`L0`, `L1`...)
- **Pseudo-assembly output**: `MOV`, `ADD`, `CMP`, `JMP`, etc.
- **Console menu**: compile files, manage symbols, save/load
- **Symbol CRUD**: create, read, update, delete
- **Zero dependencies**: standard C++ only

---

## Pipeline

```
 source file
     │
     ▼
 [ Lexer ] ──► tokens
     │
     ▼
 [ Parser ] ──► AST
     │
     ▼
 [ Semantic ] ──► symbol table + checks
     │
     ▼
 [ TAC ] ──► three-address code
     │
     ▼
 [ Pseudo-ASM ] ──► MOV / ADD / JMP ...
```

---

## Quick Start

**Build**

```bash
g++ -std=c++11 -o compiler src/*.cpp -I include
```

**Run on a file** (all phases, prints everything)

```bash
./compiler data/test1.c
```

**Run the menu**

```bash
./compiler
```

```
===== Mini Compiler Menu =====
1. Compile a file
2. Symbol Table CRUD
3. Save symbols to file
4. Load symbols from file
5. Exit
```

---

## Example

**Input** (`data/test1.c`)

```c
int a = 5;
int b = 10;
int c = a + b * 2;
print(c);
if (c > 10) {
    print(a);
} else {
    print(b);
}
```

**Tokens**

```
[1:1] KW_INT 'int'
[1:5] IDENTIFIER 'a'
...
```

**Symbol table**

```
Name        Type
a           int
b           int
c           int
```

**Three-address code**

```
a = 5
b = 10
t0 = b * 2
t1 = a + t0
c = t1
print c
t2 = c > 10
if t2 == 0 goto L1
...
```

**Pseudo-assembly**

```
MOV a, 5
MOV b, 10
MOV t0, b
MUL t0, 2
MOV t1, a
ADD t1, t0
MOV c, t1
PRINT c
...
HALT
```

---

## Supported Language

| Feature | Syntax |
|---|---|
| Declaration | `int x = expr;` |
| Assignment | `x = expr;` |
| Print | `print(expr);` |
| Block | `{ ... }` |
| If / else | `if (expr) stmt else stmt` |
| While | `while (expr) stmt` |

**Expressions:** arithmetic, comparison, equality, unary `+` / `-`, numbers, strings, variables.

---

## How It Works

### 1. Lexical analysis (`lexer.h` / `lexer.cpp`)
Scans the file character by character and outputs a vector of tokens (type, lexeme, line, column).

| Input | Token |
|---|---|
| Numbers | `NUMBER` |
| Identifiers / keywords | `IDENTIFIER`, `KW_INT`, `KW_IF`, ... |
| Operators | `PLUS`, `MINUS`, `STAR`, `SLASH`, `ASSIGN`, ... |
| Punctuation | `LPAREN`, `RPAREN`, `LBRACE`, `RBRACE`, `SEMICOLON` |
| Strings | `STRING_LIT` |

### 2. Parsing (`parser.h` / `parser.cpp`)
Recursive descent parser. Builds an AST from the token stream.

### 3. Semantic analysis (`semantic.h` / `semantic.cpp`)
Builds a symbol table (name → type) and catches:

- Variable used before declaration
- Duplicate declaration
- Assignment to an undeclared variable

### 4. TAC generation (`tac.h` / `tac.cpp`)
Flattens the AST into linear instructions using temporaries and labels.

```
t0 = b * 2
t1 = a + t0
c = t1
if t2 == 0 goto L1
```

### 5. Pseudo-assembly
Each TAC line maps to assembly-style instructions:

- Arithmetic: `MOV`, `ADD`, `SUB`, `MUL`, `DIV`
- Compare / jump: `CMP`, `JE`, `JG`, `JL`, `JLE`, `JGE`, `JNE`, `JMP`
- Other: `PRINT`, `HALT`

Not real machine code. It just shows how TAC maps to low-level operations.

---

## Symbol Table CRUD

Available from menu option 2.

| Op | What it does |
|---|---|
| Create | Add a symbol, e.g. `x int` |
| Read | Print all stored symbols |
| Update | Change the type of an existing symbol |
| Delete | Remove a symbol by name |

---

## Save / Load

- **Save:** writes the symbol table to `symbols.txt` in `name type` format
- **Load:** reads `symbols.txt` and restores the table

```
a int
b int
c int
```

---

## Project Structure

```
Mini-Compiler/
├── include/
│   ├── lexer.h
│   ├── parser.h
│   ├── semantic.h
│   └── tac.h
├── src/
│   ├── lexer.cpp
│   ├── parser.cpp
│   ├── semantic.cpp
│   ├── tac.cpp
│   └── main.cpp
├── data/
│   └── test1.c
├── symbols.txt        # generated when saving symbols
└── README.md
```

---

## Tech Stack

- **Language:** C++11
- **Compiler:** g++ (MinGW / GCC)
- **Interface:** CLI
- **Libraries:** standard C++ only (`<iostream>`, `<string>`, `<vector>`, `<map>`, `<fstream>`, `<memory>`, `<sstream>`, `<cctype>`)

---

## Exit

- **Direct mode:** exits after printing results
- **Menu mode:** option `5`, or `Ctrl + C`
