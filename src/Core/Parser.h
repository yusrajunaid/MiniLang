#pragma once
#include "Token.h" // Needs tokens to analyze
#include "AST.h"   // Needs to build the tree
#include <vector>
#include <string>

using namespace std;

namespace MiniLang {

// The Parser takes a list of tokens and builds a Tree (the AST) to understand the code
class Parser {
private:
    vector<Token> tokens; // The list of tokens from the Lexer
    int current = 0;      // Our current position in the token list

    // Helper functions to move through tokens:
    bool isAtEnd();       // Are we out of tokens?
    Token peek();          // Look at the current token
    Token previous();      // Look at the last token we saw
    Token advance();       // Go to the next token and return the old one
    bool check(TokenType type); // Check if current token is of a certain type
    bool match(vector<TokenType> types); // If current token matches any in the list, consume it
    Token consume(TokenType type, string message); // Expect a type, or show an error

    // Grammar functions (one for each type of thing in our language):
    Statement* declaration();      // 'create variable...'
    Statement* varDeclaration();   // Details of creating a variable
    Statement* functionDeclaration(); // 'function myFunc...'
    Statement* statement();        // 'if', 'show', 'while', etc.
    Statement* ifStatement();      // 'if ... then ... end'
    Statement* printStatement();   // 'show ...'
    Statement* whileStatement();   // 'while ... do ... end'
    Statement* repeatStatement();  // 'repeat ... times ... end'
    Statement* parseBlock();       // Many lines of code together
    Statement* expressionStatement(); // A line like 'myFunc()'

    // Math/Expression functions (Order of Operations):
    Expression* expression();    // Start here
    Expression* logicOr();       // 'or'
    Expression* logicAnd();      // 'and'
    Expression* equality();      // '==' and '!='
    Expression* comparison();    // '>', '<', etc.
    Expression* term();          // '+' and '-'
    Expression* factor();        // '*', '/', '%'
    Expression* unary();         // negative numbers '-'
    Expression* call();          // function calls () and arrays []
    Expression* primary();       // raw numbers, strings, or brackets ( )

public:
    Parser(vector<Token> tokens); // Start with the tokens
    vector<Statement*> parse();   // The main function that returns the Tree
};

} // namespace MiniLang
