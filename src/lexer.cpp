#include "../include/lexer.h"
#include <cctype>

Lexer::Lexer(const string& source) : src(source), pos(0), line(1), col(1) {}

char Lexer::peek() {
    if (pos < src.size()) return src[pos];
    return '\0';
}

char Lexer::peekNext() {
    if (pos + 1 < src.size()) return src[pos + 1];
    return '\0';
}

char Lexer::advance() {
    char c = src[pos++];
    if (c == '\n') {
        line++;
        col = 1;
    } else {
        col++;
    }
    return c;
}

void Lexer::skipWhitespace() {
    while (pos < src.size() && isspace((unsigned char)src[pos])) {
        advance();
    }
}

void Lexer::skipComment() {
    if (peek() == '/' && peekNext() == '/') {
        while (pos < src.size() && src[pos] != '\n') advance();
    } else if (peek() == '/' && peekNext() == '*') {
        advance();
        advance();
        while (pos < src.size() && !(peek() == '*' && peekNext() == '/')) {
            advance();
        }
        if (pos < src.size()) {
            advance();
            advance();
        }
    }
}

bool Lexer::isDigit(char c) {
    return isdigit((unsigned char)c) != 0;
}

bool Lexer::isAlpha(char c) {
    return isalpha((unsigned char)c) != 0 || c == '_';
}

bool Lexer::isAlphaNum(char c) {
    return isalnum((unsigned char)c) != 0 || c == '_';
}

Token Lexer::make(TokenType t, const string& s, int l, int c) {
    Token tok;
    tok.type = t;
    tok.lexeme = s;
    tok.line = l;
    tok.column = c;
    return tok;
}

vector<Token> Lexer::tokenize() {
    vector<Token> tokens;

    while (pos < src.size()) {
        skipWhitespace();
        skipComment();
        if (pos >= src.size()) break;

        int l = line;
        int c = col;
        char ch = peek();

        if (isDigit(ch)) {
            string num;
            while (isDigit(peek()) || peek() == '.') {
                num += advance();
            }
            tokens.push_back(make(NUMBER, num, l, c));
        } else if (isAlpha(ch)) {
            string id;
            while (isAlphaNum(peek())) {
                id += advance();
            }
            TokenType t = IDENTIFIER;
            if (id == "int") t = KW_INT;
            else if (id == "float") t = KW_FLOAT;
            else if (id == "if") t = KW_IF;
            else if (id == "else") t = KW_ELSE;
            else if (id == "while") t = KW_WHILE;
            else if (id == "print") t = KW_PRINT;
            tokens.push_back(make(t, id, l, c));
        } else if (ch == '"') {
            advance();
            string s;
            while (peek() != '"' && peek() != '\0') {
                s += advance();
            }
            if (peek() == '"') advance();
            tokens.push_back(make(STRING_LIT, s, l, c));
        } else {
            switch (ch) {
                case '+':
                    advance();
                    tokens.push_back(make(PLUS, "+", l, c));
                    break;
                case '-':
                    advance();
                    tokens.push_back(make(MINUS, "-", l, c));
                    break;
                case '*':
                    advance();
                    tokens.push_back(make(STAR, "*", l, c));
                    break;
                case '/':
                    advance();
                    tokens.push_back(make(SLASH, "/", l, c));
                    break;
                case '(':
                    advance();
                    tokens.push_back(make(LPAREN, "(", l, c));
                    break;
                case ')':
                    advance();
                    tokens.push_back(make(RPAREN, ")", l, c));
                    break;
                case '{':
                    advance();
                    tokens.push_back(make(LBRACE, "{", l, c));
                    break;
                case '}':
                    advance();
                    tokens.push_back(make(RBRACE, "}", l, c));
                    break;
                case ';':
                    advance();
                    tokens.push_back(make(SEMICOLON, ";", l, c));
                    break;
                case '=':
                    advance();
                    if (peek() == '=') {
                        advance();
                        tokens.push_back(make(EQ, "==", l, c));
                    } else {
                        tokens.push_back(make(ASSIGN, "=", l, c));
                    }
                    break;
                case '!':
                    advance();
                    if (peek() == '=') {
                        advance();
                        tokens.push_back(make(NE, "!=", l, c));
                    } else {
                        tokens.push_back(make(UNKNOWN, "!", l, c));
                    }
                    break;
                case '<':
                    advance();
                    if (peek() == '=') {
                        advance();
                        tokens.push_back(make(LE, "<=", l, c));
                    } else {
                        tokens.push_back(make(LT, "<", l, c));
                    }
                    break;
                case '>':
                    advance();
                    if (peek() == '=') {
                        advance();
                        tokens.push_back(make(GE, ">=", l, c));
                    } else {
                        tokens.push_back(make(GT, ">", l, c));
                    }
                    break;
                default:
                    advance();
                    tokens.push_back(make(UNKNOWN, string(1, ch), l, c));
                    break;
            }
        }
    }

    tokens.push_back(make(END_OF_FILE, "", line, col));
    return tokens;
}

string Lexer::typeName(TokenType t) {
    switch (t) {
        case NUMBER: return "NUMBER";
        case IDENTIFIER: return "IDENTIFIER";
        case STRING_LIT: return "STRING";
        case KW_INT: return "KW_INT";
        case KW_FLOAT: return "KW_FLOAT";
        case KW_IF: return "KW_IF";
        case KW_ELSE: return "KW_ELSE";
        case KW_WHILE: return "KW_WHILE";
        case KW_PRINT: return "KW_PRINT";
        case PLUS: return "PLUS";
        case MINUS: return "MINUS";
        case STAR: return "STAR";
        case SLASH: return "SLASH";
        case ASSIGN: return "ASSIGN";
        case LT: return "LT";
        case GT: return "GT";
        case LE: return "LE";
        case GE: return "GE";
        case EQ: return "EQ";
        case NE: return "NE";
        case LPAREN: return "LPAREN";
        case RPAREN: return "RPAREN";
        case LBRACE: return "LBRACE";
        case RBRACE: return "RBRACE";
        case SEMICOLON: return "SEMICOLON";
        case END_OF_FILE: return "EOF";
        default: return "UNKNOWN";
    }
}