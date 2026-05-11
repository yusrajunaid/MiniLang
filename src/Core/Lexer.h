#pragma once
#include "Token.h" // We need to create tokens
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

namespace MiniLang {

// The Lexer (or Scanner) reads the source code and turns it into a list of Tokens
class Lexer {
private:
    string source;      // The raw code as one big string
    vector<Token> tokens; // The list where we store the found tokens
    int start = 0;      // Start position of the current word we are reading
    int current = 0;    // The character position we are currently looking at
    int line = 1;       // The line number we are currently on
    unordered_map<string, TokenType> keywords; // A map to find 'create', 'show', etc.

    // Helper functions to move through the text:
    bool isAtEnd();       // Are we at the end of the file?
    char advance();       // Get the next character and move forward
    char peek();          // Look at the character without moving
    char peekNext();      // Look two characters ahead
    bool match(char expected); // If the next char matches, consume it

    // Functions to find specific types of tokens:
    void scanToken();      // Figure out what the next token is
    void scanString();     // Read text between quotes " "
    void scanNumber();     // Read a number like 123.45
    void scanIdentifier(); // Read a variable name or a keyword

    // Functions to save tokens to our list:
    void addToken(TokenType type);
    void addToken(TokenType type, string text);

    // Character check helpers:
    bool isDigit(char c);
    bool isAlpha(char c);
    bool isAlphaNumeric(char c);

public:
    Lexer(string source);   // Constructor: starts with the source code
    vector<Token> scanTokens(); // Main loop: finds all tokens in the file
};

} // namespace MiniLang
