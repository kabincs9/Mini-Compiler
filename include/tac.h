#ifndef TAC_H
#define TAC_H

#include "../include/parser.h"
#include <string>
#include <vector>

using namespace std;

struct TACInstr {
    string result;
    string op;
    string arg1;
    string arg2;
    string label;

    string toString() const;
};

class TACGenerator {
public:
    vector<TACInstr> generate(const Program& prog);
    void printTAC() const;
    void printAssembly() const;

private:
    vector<TACInstr> instrs;
    int tempCount;
    int labelCount;

    string newTemp();
    string newLabel();
    string genExpr(const Expr& e);
    void genStmt(const Stmt& s);
};

#endif