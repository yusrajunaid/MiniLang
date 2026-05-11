#include "Token.h" // Include our header so we know what to implement

using namespace std;

namespace MiniLang {

// Constructor for an empty/error token
Token::Token() {
    this->type = TokenType::ERROR_TOKEN; // Default to error
    this->lexeme = "";                  // No text
    this->line = 0;                     // Line zero
}

// Constructor to create a real token
Token::Token(TokenType type, string lexeme, int line) {
    this->type = type;     // Save the type
    this->lexeme = lexeme; // Save the text
    this->line = line;     // Save the line number
}

// Just returns the type of the token
TokenType Token::getType() { return type; }

// Just returns the text of the token
string Token::getLexeme() { return lexeme; }

// Just returns the line number
int Token::getLine() { return line; }

// Turns the token into a pretty string like "Token(NUMBER, '123')"
string Token::toString() {
    string typeStr = "UNKNOWN"; // Start with unknown
    // Check which type it is and pick a name
    if (type == TokenType::CREATE) typeStr = "CREATE";
    if (type == TokenType::VARIABLE) typeStr = "VARIABLE";
    if (type == TokenType::AS) typeStr = "AS";
    if (type == TokenType::SHOW) typeStr = "SHOW";
    if (type == TokenType::IF) typeStr = "IF";
    if (type == TokenType::THEN) typeStr = "THEN";
    if (type == TokenType::OTHERWISE) typeStr = "OTHERWISE";
    if (type == TokenType::END) typeStr = "END";
    if (type == TokenType::REPEAT) typeStr = "REPEAT";
    if (type == TokenType::TIMES) typeStr = "TIMES";
    if (type == TokenType::WHILE) typeStr = "WHILE";
    if (type == TokenType::DO) typeStr = "DO";
    if (type == TokenType::FUNCTION) typeStr = "FUNCTION";
    if (type == TokenType::WITH) typeStr = "WITH";
    if (type == TokenType::ARRAY) typeStr = "ARRAY";
    if (type == TokenType::AND) typeStr = "AND";
    if (type == TokenType::OR) typeStr = "OR";
    if (type == TokenType::LISTEN) typeStr = "LISTEN";
    if (type == TokenType::IDENTIFIER) typeStr = "IDENTIFIER";
    if (type == TokenType::NUMBER) typeStr = "NUMBER";
    if (type == TokenType::STRING) typeStr = "STRING";
    if (type == TokenType::PLUS) typeStr = "PLUS";
    if (type == TokenType::MINUS) typeStr = "MINUS";
    if (type == TokenType::STAR) typeStr = "STAR";
    if (type == TokenType::SLASH) typeStr = "SLASH";
    if (type == TokenType::ASSIGN) typeStr = "ASSIGN";
    if (type == TokenType::EQUAL) typeStr = "EQUAL";
    if (type == TokenType::END_OF_FILE) typeStr = "EOF";

    return "Token(" + typeStr + ", '" + lexeme + "')"; // Combine them
}

} // namespace MiniLang
