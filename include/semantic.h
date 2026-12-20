#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "../include/parser.h"
#include <map>
#include <string>
#include <vector>

using namespace std;

class SemanticAnalyzer {
public:
    bool analyze(const Program& prog);
    const vector<string>& errors() const { return errs; }
    const map<string, string>& symbols() const { return symtab; }
    void printSymbolTable() const;

private:
    map<string, string> symtab;
    vector<string> errs;

    void checkStmt(const Stmt& s);
    void checkExpr(const Expr& e);
};

#endif