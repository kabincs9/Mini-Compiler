#include "../include/parser.h"
#include <stdexcept>

Parser::Parser(const vector<Token>& t) : tokens(t), pos(0) {}

const Token& Parser::peek() {
    return tokens[pos];
}

const Token& Parser::advance() {
    return tokens[pos++];
}

bool Parser::check(TokenType t) {
    return peek().type == t;
}

bool Parser::match(TokenType t) {
    if (check(t)) {
        advance();
        return true;
    }
    return false;
}

const Token& Parser::expect(TokenType t, const string& msg) {
    if (!check(t)) throw runtime_error("Parse error: " + msg);
    return advance();
}

unique_ptr<Program> Parser::parseProgram() {
    unique_ptr<Program> prog(new Program());
    while (!check(END_OF_FILE)) {
        prog->statements.push_back(parseStatement());
    }
    return prog;
}

unique_ptr<Stmt> Parser::parseStatement() {
    if (check(KW_INT) || check(KW_FLOAT)) return parseVarDecl();
    if (check(KW_PRINT)) return parsePrint();
    if (check(KW_IF)) return parseIf();
    if (check(KW_WHILE)) return parseWhile();
    if (check(LBRACE)) return parseBlock();
    return parseAssignOrExprStmt();
}

unique_ptr<Stmt> Parser::parseBlock() {
    expect(LBRACE, "expected '{'");
    unique_ptr<BlockStmt> block(new BlockStmt());
    while (!check(RBRACE) && !check(END_OF_FILE)) {
        block->statements.push_back(parseStatement());
    }
    expect(RBRACE, "expected '}'");
    return unique_ptr<Stmt>(block.release());
}

unique_ptr<Stmt> Parser::parseVarDecl() {
    string type = advance().lexeme;
    string name = expect(IDENTIFIER, "expected variable name").lexeme;
    unique_ptr<Expr> init;
    if (match(ASSIGN)) {
        init = parseExpression();
    }
    expect(SEMICOLON, "expected ';' after declaration");
    return unique_ptr<Stmt>(new VarDeclStmt(type, name, move(init)));
}

unique_ptr<Stmt> Parser::parseAssignOrExprStmt() {
    if (check(IDENTIFIER) && tokens[pos + 1].type == ASSIGN) {
        string name = advance().lexeme;
        advance(); // '='
        unique_ptr<Expr> value = parseExpression();
        expect(SEMICOLON, "expected ';' after assignment");
        return unique_ptr<Stmt>(new AssignStmt(name, move(value)));
    }
    unique_ptr<Expr> expr = parseExpression();
    expect(SEMICOLON, "expected ';' after expression");
    return unique_ptr<Stmt>(new PrintStmt(move(expr)));
}

unique_ptr<Stmt> Parser::parsePrint() {
    advance(); // 'print'
    expect(LPAREN, "expected '(' after print");
    unique_ptr<Expr> expr = parseExpression();
    expect(RPAREN, "expected ')' after print argument");
    expect(SEMICOLON, "expected ';' after print");
    return unique_ptr<Stmt>(new PrintStmt(move(expr)));
}

unique_ptr<Stmt> Parser::parseIf() {
    advance(); // 'if'
    expect(LPAREN, "expected '(' after if");
    unique_ptr<Expr> cond = parseExpression();
    expect(RPAREN, "expected ')' after condition");
    unique_ptr<Stmt> thenB = parseStatement();
    unique_ptr<Stmt> elseB;
    if (match(KW_ELSE)) {
        elseB = parseStatement();
    }
    return unique_ptr<Stmt>(new IfStmt(move(cond), move(thenB), move(elseB)));
}

unique_ptr<Stmt> Parser::parseWhile() {
    advance(); // 'while'
    expect(LPAREN, "expected '(' after while");
    unique_ptr<Expr> cond = parseExpression();
    expect(RPAREN, "expected ')' after condition");
    unique_ptr<Stmt> body = parseStatement();
    return unique_ptr<Stmt>(new WhileStmt(move(cond), move(body)));
}

unique_ptr<Expr> Parser::parseExpression() {
    return parseEquality();
}

unique_ptr<Expr> Parser::parseEquality() {
    unique_ptr<Expr> lhs = parseComparison();
    while (check(EQ) || check(NE)) {
        string op = advance().lexeme;
        unique_ptr<Expr> rhs = parseComparison();
        lhs.reset(new BinaryExpr(op, move(lhs), move(rhs)));
    }
    return lhs;
}

unique_ptr<Expr> Parser::parseComparison() {
    unique_ptr<Expr> lhs = parseTerm();
    while (check(LT) || check(GT) || check(LE) || check(GE)) {
        string op = advance().lexeme;
        unique_ptr<Expr> rhs = parseTerm();
        lhs.reset(new BinaryExpr(op, move(lhs), move(rhs)));
    }
    return lhs;
}

unique_ptr<Expr> Parser::parseTerm() {
    unique_ptr<Expr> lhs = parseFactor();
    while (check(PLUS) || check(MINUS)) {
        string op = advance().lexeme;
        unique_ptr<Expr> rhs = parseFactor();
        lhs.reset(new BinaryExpr(op, move(lhs), move(rhs)));
    }
    return lhs;
}

unique_ptr<Expr> Parser::parseFactor() {
    unique_ptr<Expr> lhs = parseUnary();
    while (check(STAR) || check(SLASH)) {
        string op = advance().lexeme;
        unique_ptr<Expr> rhs = parseUnary();
        lhs.reset(new BinaryExpr(op, move(lhs), move(rhs)));
    }
    return lhs;
}

unique_ptr<Expr> Parser::parseUnary() {
    if (check(MINUS) || check(PLUS)) {
        string op = advance().lexeme;
        unique_ptr<Expr> operand = parseUnary();
        return unique_ptr<Expr>(new UnaryExpr(op, move(operand)));
    }
    return parsePrimary();
}

unique_ptr<Expr> Parser::parsePrimary() {
    if (check(NUMBER)) return unique_ptr<Expr>(new NumberExpr(advance().lexeme));
    if (check(STRING_LIT)) return unique_ptr<Expr>(new StringExpr(advance().lexeme));
    if (check(IDENTIFIER)) return unique_ptr<Expr>(new IdentifierExpr(advance().lexeme));
    if (match(LPAREN)) {
        unique_ptr<Expr> e = parseExpression();
        expect(RPAREN, "expected ')'");
        return e;
    }
    throw runtime_error("Parse error: unexpected token '" + peek().lexeme + "'");
}