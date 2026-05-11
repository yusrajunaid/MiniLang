#include "IDE/Server.h"
#include "Core/Lexer.h"
#include "Core/Parser.h"
#include "Core/Interpreter.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

// This function runs a .MiniLang file if you give it the path
void runFile(string path) {
    ifstream file(path); // Open the file
    if (!file.is_open()) {
        cout << "Could not open file: " << path << endl;
        return;
    }

    stringstream buffer;
    buffer << file.rdbuf(); // Read the whole file into a string
    string source = buffer.str();

    // The 3 steps of our compiler:
    
    // 1. Lexer: Scan words
    MiniLang::Lexer lexer(source);
    vector<MiniLang::Token> tokens = lexer.scanTokens();

    // 2. Parser: Build the Tree
    MiniLang::Parser parser(tokens);
    vector<MiniLang::Statement*> statements = parser.parse();

    // 3. Interpreter: Run the code
    MiniLang::Interpreter interpreter;
    interpreter.interpret(statements);
    
    cout << interpreter.getOutput() << endl; // Show results in the terminal
}

// This is the starting point of the whole program
int main(int argc, char* argv[]) {
    // If you provided a filename when starting the program:
    if (argc > 1) {
        runFile(argv[1]); // Just run that file
    } else {
        // Otherwise, start the Web IDE:
        cout << "MiniLang Engine Starting..." << endl;
        MiniLang::Server server(8080); // Create a server on port 8080
        server.start(); // Keep it running
    }
    return 0; // Success!
}
