#include "../include/lexer.h"
#include "../include/parser.h"
#include "../include/semantic.h"
#include "../include/tac.h"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

static string readFile(const string& path) {
    ifstream in(path.c_str());
    if (!in) throw runtime_error("Cannot open file: " + path);
    stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

static void runCompiler(const string& file) {
    string source = readFile(file);

    Lexer lexer(source);
    vector<Token> tokens = lexer.tokenize();

    cout << "\n=== TOKENS ===\n";
    for (size_t i = 0; i < tokens.size(); i++) {
        if (tokens[i].type == END_OF_FILE) break;
        cout << "[" << tokens[i].line << ":" << tokens[i].column << "] "
             << Lexer::typeName(tokens[i].type)
             << " '" << tokens[i].lexeme << "'\n";
    }

    Parser parser(tokens);
    unique_ptr<Program> program = parser.parseProgram();
    cout << "\nParsing successful.\n";

    SemanticAnalyzer sem;
    if (!sem.analyze(*program)) {
        cout << "\n=== SEMANTIC ERRORS ===\n";
        for (size_t i = 0; i < sem.errors().size(); i++) {
            cout << "  - " << sem.errors()[i] << "\n";
        }
        return;
    }
    cout << "\nSemantic analysis passed.\n";
    sem.printSymbolTable();

    TACGenerator tacGen;
    tacGen.generate(*program);
    tacGen.printTAC();
    tacGen.printAssembly();
}

int main(int argc, char** argv) {
    if (argc >= 2) {
        try {
            runCompiler(argv[1]);
        } catch (const exception& ex) {
            cerr << "Error: " << ex.what() << "\n";
            return 1;
        }
        return 0;
    }

    // Console menu when no file argument
    while (true) {
        cout << "\n===== Mini Compiler Menu =====\n";
        cout << "1. Compile a file\n";
        cout << "2. Exit\n";
        cout << "Enter choice: ";
        int choice;
        if (!(cin >> choice)) break;
         cin.ignore(10000, '\n');

        if (choice == 1) {
            cout << "Enter source file path: ";
            string path;
            getline(cin, path);
            try {
                runCompiler(path);
            } catch (const exception& ex) {
                cerr << "Error: " << ex.what() << "\n";
            }
        } else if (choice == 2) {
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }
    return 0;
}