#ifndef PARSER_H
#define PARSER_H

#include "../include/lexer.h"
#include <memory>
#include <string>
#include <vector>

using namespace std;

// AST nodes
struct Expr {
    virtual ~Expr() {}
};

struct NumberExpr : Expr {
    string value;
    NumberExpr(string v) : value(v) {}
};

struct StringExpr : Expr {
    string value;
    StringExpr(string v) : value(v) {}
};

struct IdentifierExpr : Expr {
    string name;
    IdentifierExpr(string n) : name(n) {}
};

struct BinaryExpr : Expr {
    string op;
    unique_ptr<Expr> lhs;
    unique_ptr<Expr> rhs;
    BinaryExpr(string o, unique_ptr<Expr> l, unique_ptr<Expr> r)
        : op(o), lhs(move(l)), rhs(move(r)) {}
};

struct UnaryExpr : Expr {
    string op;
    unique_ptr<Expr> operand;
    UnaryExpr(string o, unique_ptr<Expr> e)
        : op(o), operand(move(e)) {}
};

struct Stmt {
    virtual ~Stmt() {}
};

struct VarDeclStmt : Stmt {
    string type;
    string name;
    unique_ptr<Expr> init;
    VarDeclStmt(string t, string n, unique_ptr<Expr> i)
        : type(t), name(n), init(move(i)) {}
};

struct AssignStmt : Stmt {
    string name;
    unique_ptr<Expr> value;
    AssignStmt(string n, unique_ptr<Expr> v)
        : name(n), value(move(v)) {}
};

struct PrintStmt : Stmt {
    unique_ptr<Expr> value;
    PrintStmt(unique_ptr<Expr> v) : value(move(v)) {}
};

struct BlockStmt : Stmt {
    vector<unique_ptr<Stmt> > statements;
};

struct IfStmt : Stmt {
    unique_ptr<Expr> condition;
    unique_ptr<Stmt> thenBranch;
    unique_ptr<Stmt> elseBranch;
    IfStmt(unique_ptr<Expr> c, unique_ptr<Stmt> t, unique_ptr<Stmt> e)
        : condition(move(c)), thenBranch(move(t)), elseBranch(move(e)) {}
};

struct WhileStmt : Stmt {
    unique_ptr<Expr> condition;
    unique_ptr<Stmt> body;
    WhileStmt(unique_ptr<Expr> c, unique_ptr<Stmt> b)
        : condition(move(c)), body(move(b)) {}
};

struct Program {
    vector<unique_ptr<Stmt> > statements;
};

class Parser {
public:
    Parser(const vector<Token>& tokens);
    unique_ptr<Program> parseProgram();

private:
    const vector<Token>& tokens;
    size_t pos;

    const Token& peek();
    const Token& advance();
    bool check(TokenType t);
    bool match(TokenType t);
    const Token& expect(TokenType t, const string& msg);

    unique_ptr<Stmt> parseStatement();
    unique_ptr<Stmt> parseBlock();
    unique_ptr<Stmt> parseVarDecl();
    unique_ptr<Stmt> parseAssignOrExprStmt();
    unique_ptr<Stmt> parsePrint();
    unique_ptr<Stmt> parseIf();
    unique_ptr<Stmt> parseWhile();

    unique_ptr<Expr> parseExpression();
    unique_ptr<Expr> parseEquality();
    unique_ptr<Expr> parseComparison();
    unique_ptr<Expr> parseTerm();
    unique_ptr<Expr> parseFactor();
    unique_ptr<Expr> parseUnary();
    unique_ptr<Expr> parsePrimary();
};

#endif