#include "../include/semantic.h"
#include <iostream>

bool SemanticAnalyzer::analyze(const Program& prog) {
    symtab.clear();
    errs.clear();
    for (size_t i = 0; i < prog.statements.size(); i++) {
        checkStmt(*prog.statements[i]);
    }
    return errs.empty();
}

void SemanticAnalyzer::checkStmt(const Stmt& s) {
    if (const VarDeclStmt* d = dynamic_cast<const VarDeclStmt*>(&s)) {
        if (symtab.find(d->name) != symtab.end()) {
            errs.push_back("Redefinition of variable '" + d->name + "'");
        } else {
            symtab[d->name] = d->type;
        }
        if (d->init) checkExpr(*d->init);
    } else if (const AssignStmt* a = dynamic_cast<const AssignStmt*>(&s)) {
        if (symtab.find(a->name) == symtab.end()) {
            errs.push_back("Assignment to undeclared variable '" + a->name + "'");
        }
        checkExpr(*a->value);
    } else if (const PrintStmt* p = dynamic_cast<const PrintStmt*>(&s)) {
        checkExpr(*p->value);
    } else if (const BlockStmt* b = dynamic_cast<const BlockStmt*>(&s)) {
        for (size_t i = 0; i < b->statements.size(); i++) {
            checkStmt(*b->statements[i]);
        }
    } else if (const IfStmt* i = dynamic_cast<const IfStmt*>(&s)) {
        checkExpr(*i->condition);
        if (i->thenBranch) checkStmt(*i->thenBranch);
        if (i->elseBranch) checkStmt(*i->elseBranch);
    } else if (const WhileStmt* w = dynamic_cast<const WhileStmt*>(&s)) {
        checkExpr(*w->condition);
        if (w->body) checkStmt(*w->body);
    }
}

void SemanticAnalyzer::checkExpr(const Expr& e) {
    if (const IdentifierExpr* id = dynamic_cast<const IdentifierExpr*>(&e)) {
        if (symtab.find(id->name) == symtab.end()) {
            errs.push_back("Use of undeclared variable '" + id->name + "'");
        }
    } else if (const BinaryExpr* b = dynamic_cast<const BinaryExpr*>(&e)) {
        checkExpr(*b->lhs);
        checkExpr(*b->rhs);
    } else if (const UnaryExpr* u = dynamic_cast<const UnaryExpr*>(&e)) {
        checkExpr(*u->operand);
    }
}

void SemanticAnalyzer::printSymbolTable() const {
    cout << "\nSymbol Table:\n";
    cout << "-----------------------------\n";
    cout << "Name\t\tType\n";
    cout << "-----------------------------\n";
    map<string, string>::const_iterator it;
    for (it = symtab.begin(); it != symtab.end(); ++it) {
        cout << it->first << "\t\t" << it->second << "\n";
    }
    cout << "-----------------------------\n";
}