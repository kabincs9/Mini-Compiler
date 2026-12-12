# 🖥️ Mini Compiler (C/C++)

A console-based mini compiler in C/C++ that translates a C-like subset into three-address code (TAC) and pseudo-assembly.


## ✨ Features
- Lexical Analyzer (Tokenizer)
- Recursive Descent Parser
- Symbol Table & Semantic Checks
- Three-Address Code (TAC) Generation
- Pseudo-Assembly Code Generation
- Console Menu + File I/O

## 🛠️ Tech Stack
- **Language:** C / C++
- **Compiler:** GCC
- **Interface:** Console (CLI)
- **Libraries:** Standard only (`<iostream>`, `<string>`, `<vector>`, `<fstream>`)

## 🚀 Build & Run
```bash
g++ -std=c++11 -o compiler src/*.cpp -I include
./compiler data/test1.c
..
he
