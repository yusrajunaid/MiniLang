#pragma once // Prevents the file from being included twice
#include <string> // Lets us use text (strings)

using namespace std; // So we don't have to type 'std::' everywhere

namespace MiniLang { // A container to keep our code organized

// This list defines all the 'types' of words the compiler understands
enum class TokenType {
    // Basic Keywords
    CREATE, VARIABLE, AS, SHOW, IF, THEN, OTHERWISE, END, REPEAT, TIMES, WHILE, DO, FUNCTION, WITH, ARRAY, AND, OR, LISTEN,
    // Data Types
    IDENTIFIER, NUMBER, STRING,
    // Math and Logic Symbols
    PLUS, MINUS, STAR, SLASH, MODULO, ASSIGN, EQUAL, NOT_EQUAL, LESS, LESS_EQUAL, GREATER, GREATER_EQUAL,
    // Brackets and Punctuation
    LPAREN, RPAREN, LBRACKET, RBRACKET, COMMA,
    // Special Markers
    END_OF_FILE, ERROR_TOKEN
};

// The Token class represents a single 'word' or 'symbol' in the code
class Token {
private:
    TokenType type; // What kind of word is it? (e.g. a NUMBER or a keyword like SHOW)
    string lexeme;  // The actual text of the word (e.g. "123" or "create")
    int line;       // Which line number the word was found on

public:
    Token(); // Empty constructor
    Token(TokenType type, string lexeme, int line); // Constructor to create a token

    TokenType getType();   // Function to get the type
    string getLexeme();    // Function to get the text
    int getLine();         // Function to get the line number
    string toString();     // Converts the token to a readable string for debugging
};

} // namespace MiniLang
