#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>

using namespace std;

enum TokenType {
    NUMBER, IDENTIFIER, STRING_LIT,
    KW_INT, KW_FLOAT, KW_IF, KW_ELSE, KW_WHILE, KW_PRINT,
    PLUS, MINUS, STAR, SLASH, ASSIGN,
    LT, GT, LE, GE, EQ, NE,
    LPAREN, RPAREN, LBRACE, RBRACE, SEMICOLON,
    END_OF_FILE, UNKNOWN
};

struct Token {
    TokenType type;
    string lexeme;
    int line;
    int column;
};

class Lexer {
public:
    Lexer(const string& source);
    vector<Token> tokenize();
    static string typeName(TokenType t);

private:
    string src;
    size_t pos;
    int line, col;

    char peek();
    char peekNext();
    char advance();
    void skipWhitespace();
    void skipComment();
    bool isDigit(char c);
    bool isAlpha(char c);
    bool isAlphaNum(char c);
    Token make(TokenType t, const string& s, int l, int c);
};

#endif