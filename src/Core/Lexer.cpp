#include "Lexer.h"

namespace MiniLang {

// Constructor: fills the keywords map with our language's commands
Lexer::Lexer(string source) {
    this->source = source;
    keywords["create"] = TokenType::CREATE;
    keywords["variable"] = TokenType::VARIABLE;
    keywords["as"] = TokenType::AS;
    keywords["show"] = TokenType::SHOW;
    keywords["if"] = TokenType::IF;
    keywords["then"] = TokenType::THEN;
    keywords["otherwise"] = TokenType::OTHERWISE;
    keywords["end"] = TokenType::END;
    keywords["repeat"] = TokenType::REPEAT;
    keywords["times"] = TokenType::TIMES;
    keywords["while"] = TokenType::WHILE;
    keywords["do"] = TokenType::DO;
    keywords["function"] = TokenType::FUNCTION;
    keywords["with"] = TokenType::WITH;
    keywords["array"] = TokenType::ARRAY;
    keywords["and"] = TokenType::AND;
    keywords["or"] = TokenType::OR;
    keywords["listen"] = TokenType::LISTEN;
}

// Helpers for moving through text
bool Lexer::isAtEnd() { return current >= (int)source.length(); } // Check if we finished
char Lexer::advance() { return source[current++]; } // Read char and move
char Lexer::peek() { if (isAtEnd()) return '\0'; return source[current]; } // Read char without moving
char Lexer::peekNext() { if (current + 1 >= (int)source.length()) return '\0'; return source[current + 1]; } // Look ahead
bool Lexer::match(char expected) { // Check if the next char is what we want
    if (isAtEnd()) return false; 
    if (source[current] != expected) return false; 
    current++; 
    return true; 
}

// The main logic to decide what the current character is
void Lexer::scanToken() {
    char c = advance();
    switch (c) {
        case '(': addToken(TokenType::LPAREN); break;
        case ')': addToken(TokenType::RPAREN); break;
        case '[': addToken(TokenType::LBRACKET); break;
        case ']': addToken(TokenType::RBRACKET); break;
        case ',': addToken(TokenType::COMMA); break;
        case '+': addToken(TokenType::PLUS); break;
        case '-': addToken(TokenType::MINUS); break;
        case '*': addToken(TokenType::STAR); break;
        case '%': addToken(TokenType::MODULO); break;
        case '/': 
            if (match('/')) while (peek() != '\n' && !isAtEnd()) advance(); // Skip comments
            else addToken(TokenType::SLASH); 
            break;
        case '=': if (match('=')) addToken(TokenType::EQUAL); else addToken(TokenType::ASSIGN); break;
        case '!': if (match('=')) addToken(TokenType::NOT_EQUAL); else addToken(TokenType::ERROR_TOKEN); break;
        case '<': if (match('=')) addToken(TokenType::LESS_EQUAL); else addToken(TokenType::LESS); break;
        case '>': if (match('=')) addToken(TokenType::GREATER_EQUAL); else addToken(TokenType::GREATER); break;
        case ' ': case '\r': case '\t': break; // Ignore spaces/tabs
        case '\n': line++; break; // New line
        case '"': scanString(); break; // Start of a string
        default:
            if (isDigit(c)) scanNumber(); // Start of a number
            else if (isAlpha(c)) scanIdentifier(); // Start of a word
            else addToken(TokenType::ERROR_TOKEN, string(1, c)); // Unknown char
            break;
    }
}

// Logic for reading text inside quotes " "
void Lexer::scanString() {
    while (peek() != '"' && !isAtEnd()) { if (peek() == '\n') line++; advance(); }
    if (isAtEnd()) { addToken(TokenType::ERROR_TOKEN, "Unterminated string."); return; }
    advance(); // Consume closing quote
    addToken(TokenType::STRING, source.substr(start + 1, current - start - 2)); // Extract text
}

// Logic for reading numbers like 12.34
void Lexer::scanNumber() {
    while (isDigit(peek())) advance();
    if (peek() == '.' && isDigit(peekNext())) { advance(); while (isDigit(peek())) advance(); }
    addToken(TokenType::NUMBER, source.substr(start, current - start));
}

// Logic for reading words (variable names or keywords)
void Lexer::scanIdentifier() {
    while (isAlphaNumeric(peek())) advance();
    string text = source.substr(start, current - start);
    TokenType type = TokenType::IDENTIFIER;
    if (keywords.count(text)) type = keywords[text]; // Check if it's a keyword like 'show'
    addToken(type);
}

// Saves a token to our list
void Lexer::addToken(TokenType type) { addToken(type, source.substr(start, current - start)); }
void Lexer::addToken(TokenType type, string text) { tokens.push_back(Token(type, text, line)); }

// Character type checks
bool Lexer::isDigit(char c) { return c >= '0' && c <= '9'; }
bool Lexer::isAlpha(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_'; }
bool Lexer::isAlphaNumeric(char c) { return isAlpha(c) || isDigit(c); }

// The main loop that finds all tokens in the whole file
vector<Token> Lexer::scanTokens() {
    while (!isAtEnd()) { start = current; scanToken(); }
    tokens.push_back(Token(TokenType::END_OF_FILE, "", line)); // Mark the end
    return tokens;
}

} // namespace MiniLang
