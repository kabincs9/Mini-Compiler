#include "../include/tac.h"
#include <iostream>

string TACInstr::toString() const {
    if (!label.empty()) return label + ":";
    if (op == "print") return "print " + arg1;
    if (op == "assign") return result + " = " + arg1;
    if (op == "goto") return "goto " + arg1;
    if (op == "if_false") return "if " + arg1 + " == 0 goto " + arg2;
    if (arg2.empty()) return result + " = " + arg1;
    return result + " = " + arg1 + " " + op + " " + arg2;
}

string TACGenerator::newTemp() {
    return "t" + to_string(tempCount++);
}

string TACGenerator::newLabel() {
    return "L" + to_string(labelCount++);
}

vector<TACInstr> TACGenerator::generate(const Program& prog) {
    instrs.clear();
    tempCount = 0;
    labelCount = 0;
    for (size_t i = 0; i < prog.statements.size(); i++) {
        genStmt(*prog.statements[i]);
    }
    return instrs;
}

string TACGenerator::genExpr(const Expr& e) {
    if (const NumberExpr* n = dynamic_cast<const NumberExpr*>(&e)) {
        return n->value;
    }
    if (const StringExpr* s = dynamic_cast<const StringExpr*>(&e)) {
        return "\"" + s->value + "\"";
    }
    if (const IdentifierExpr* id = dynamic_cast<const IdentifierExpr*>(&e)) {
        return id->name;
    }
    if (const BinaryExpr* b = dynamic_cast<const BinaryExpr*>(&e)) {
        string l = genExpr(*b->lhs);
        string r = genExpr(*b->rhs);
        string t = newTemp();
        TACInstr ins;
        ins.result = t;
        ins.op = b->op;
        ins.arg1 = l;
        ins.arg2 = r;
        instrs.push_back(ins);
        return t;
    }
    if (const UnaryExpr* u = dynamic_cast<const UnaryExpr*>(&e)) {
        string v = genExpr(*u->operand);
        string t = newTemp();
        TACInstr ins;
        ins.result = t;
        ins.op = (u->op == "-") ? "neg" : "pos";
        ins.arg1 = v;
        instrs.push_back(ins);
        return t;
    }
    return "?";
}

void TACGenerator::genStmt(const Stmt& s) {
    if (const VarDeclStmt* d = dynamic_cast<const VarDeclStmt*>(&s)) {
        if (d->init) {
            string v = genExpr(*d->init);
            TACInstr ins;
            ins.result = d->name;
            ins.op = "assign";
            ins.arg1 = v;
            instrs.push_back(ins);
        }
    } else if (const AssignStmt* a = dynamic_cast<const AssignStmt*>(&s)) {
        string v = genExpr(*a->value);
        TACInstr ins;
        ins.result = a->name;
        ins.op = "assign";
        ins.arg1 = v;
        instrs.push_back(ins);
    } else if (const PrintStmt* p = dynamic_cast<const PrintStmt*>(&s)) {
        string v = genExpr(*p->value);
        TACInstr ins;
        ins.op = "print";
        ins.arg1 = v;
        instrs.push_back(ins);
    } else if (const BlockStmt* b = dynamic_cast<const BlockStmt*>(&s)) {
        for (size_t i = 0; i < b->statements.size(); i++) {
            genStmt(*b->statements[i]);
        }
    } else if (const IfStmt* i = dynamic_cast<const IfStmt*>(&s)) {
        string cond = genExpr(*i->condition);
        string lTrue = newLabel();
        string lFalse = newLabel();
        string lEnd = newLabel();

        TACInstr ins;
        ins.op = "if_false";
        ins.arg1 = cond;
        ins.arg2 = lFalse;
        instrs.push_back(ins);

        TACInstr lt;
        lt.label = lTrue;
        instrs.push_back(lt);

        genStmt(*i->thenBranch);

        TACInstr g;
        g.op = "goto";
        g.arg1 = lEnd;
        instrs.push_back(g);

        TACInstr lf;
        lf.label = lFalse;
        instrs.push_back(lf);

        if (i->elseBranch) genStmt(*i->elseBranch);

        TACInstr le;
        le.label = lEnd;
        instrs.push_back(le);
    } else if (const WhileStmt* w = dynamic_cast<const WhileStmt*>(&s)) {
        string lStart = newLabel();
        string lEnd = newLabel();

        TACInstr ls;
        ls.label = lStart;
        instrs.push_back(ls);

        string cond = genExpr(*w->condition);

        TACInstr ins;
        ins.op = "if_false";
        ins.arg1 = cond;
        ins.arg2 = lEnd;
        instrs.push_back(ins);

        genStmt(*w->body);

        TACInstr g;
        g.op = "goto";
        g.arg1 = lStart;
        instrs.push_back(g);

        TACInstr le;
        le.label = lEnd;
        instrs.push_back(le);
    }
}

void TACGenerator::printTAC() const {
    cout << "\nThree-Address Code (TAC):\n";
    cout << "-----------------------------\n";
    for (size_t i = 0; i < instrs.size(); i++) {
        cout << instrs[i].toString() << "\n";
    }
    cout << "-----------------------------\n";
}

void TACGenerator::printAssembly() const {
    cout << "\nPseudo-Assembly:\n";
    cout << "-----------------------------\n";
    cout << ".code\n";
    cout << "main:\n";

    for (size_t k = 0; k < instrs.size(); k++) {
        const TACInstr& i = instrs[k];

        if (!i.label.empty()) {
            cout << i.label << ":\n";
            continue;
        }

        if (i.op == "assign") {
            cout << "    MOV " << i.result << ", " << i.arg1 << "\n";
        } else if (i.op == "print") {
            cout << "    PRINT " << i.arg1 << "\n";
        } else if (i.op == "goto") {
            cout << "    JMP " << i.arg1 << "\n";
        } else if (i.op == "if_false") {
            cout << "    CMP " << i.arg1 << ", 0\n";
            cout << "    JE " << i.arg2 << "\n";
        } else if (i.op == "+") {
            cout << "    MOV " << i.result << ", " << i.arg1 << "\n";
            cout << "    ADD " << i.result << ", " << i.arg2 << "\n";
        } else if (i.op == "-") {
            cout << "    MOV " << i.result << ", " << i.arg1 << "\n";
            cout << "    SUB " << i.result << ", " << i.arg2 << "\n";
        } else if (i.op == "*") {
            cout << "    MOV " << i.result << ", " << i.arg1 << "\n";
            cout << "    MUL " << i.result << ", " << i.arg2 << "\n";
        } else if (i.op == "/") {
            cout << "    MOV " << i.result << ", " << i.arg1 << "\n";
            cout << "    DIV " << i.result << ", " << i.arg2 << "\n";
        } else if (i.op == "neg") {
            cout << "    MOV " << i.result << ", " << i.arg1 << "\n";
            cout << "    NEG " << i.result << "\n";
        } else if (i.op == "<" || i.op == ">" || i.op == "<=" || i.op == ">=" || i.op == "==" || i.op == "!=") {
            cout << "    CMP " << i.arg1 << ", " << i.arg2 << "\n";
            string j;
            if (i.op == "<") j = "JL";
            else if (i.op == ">") j = "JG";
            else if (i.op == "<=") j = "JLE";
            else if (i.op == ">=") j = "JGE";
            else if (i.op == "==") j = "JE";
            else j = "JNE";
            cout << "    " << j << " " << i.result << "\n";
        }
    }

    cout << "    HALT\n";
    cout << "-----------------------------\n";
}