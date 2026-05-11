#include "Parser.h"
#include <iostream>

namespace MiniLang {

// Constructor: Saves the tokens so we can go through them
Parser::Parser(vector<Token> tokens) { this->tokens = tokens; }

// Helpers for moving through the token list
bool Parser::isAtEnd() { return peek().getType() == TokenType::END_OF_FILE; } // Finished?
Token Parser::peek() { return tokens[current]; } // Look at current token
Token Parser::previous() { return tokens[current - 1]; } // Look at last token
Token Parser::advance() { if (!isAtEnd()) current++; return previous(); } // Move and return last
bool Parser::check(TokenType type) { if (isAtEnd()) return false; return peek().getType() == type; } // Check type
bool Parser::match(vector<TokenType> types) { // If it matches any, consume it and return true
    for (int i = 0; i < (int)types.size(); i++) { if (check(types[i])) { advance(); return true; } }
    return false; 
}
Token Parser::consume(TokenType type, string message) {
    if (check(type)) return advance(); 
    cout << "Error: " << message << " at line " << peek().getLine() << " (Got " << peek().getLexeme() << ")" << endl; 
    advance(); // Always move forward to avoid getting stuck in loops!
    return Token(); 
}

// Grammer: Top level (declarations like 'create variable')
Statement* Parser::declaration() {
    if (match({TokenType::CREATE})) {
        if (check(TokenType::VARIABLE) || check(TokenType::ARRAY)) { advance(); return varDeclaration(); }
        else if (check(TokenType::FUNCTION)) { advance(); return functionDeclaration(); }
    }
    return statement(); // If not a declaration, it must be a normal statement
}

// Logic for 'create variable x as 10'
Statement* Parser::varDeclaration() {
    Token name = consume(TokenType::IDENTIFIER, "Expected variable name");
    Expression* init = NULL;
    if (match({TokenType::AS})) init = expression(); // Get the starting value if it exists
    return new VariableDeclaration(name, init);
}

// Logic for 'function myFunc with a b ... end'
Statement* Parser::functionDeclaration() {
    Token name = consume(TokenType::IDENTIFIER, "Expected function name");
    vector<Token> params;
    if (match({TokenType::WITH})) { // Read input parameters
        do { params.push_back(consume(TokenType::IDENTIFIER, "Expected parameter name")); } while (check(TokenType::IDENTIFIER)); 
    }
    return new FunctionStatement(name, params, parseBlock());
}

// Normal actions like 'if', 'show', 'while'
Statement* Parser::statement() {
    if (match({TokenType::IF})) return ifStatement();
    if (match({TokenType::SHOW})) return printStatement();
    if (match({TokenType::WHILE})) return whileStatement();
    if (match({TokenType::REPEAT})) return repeatStatement();
    return expressionStatement();
}

// Logic for 'if ... then ... otherwise ... end'
Statement* Parser::ifStatement() {
    Expression* cond = expression(); // Get the test
    consume(TokenType::THEN, "Expected 'then'");
    vector<Statement*> thenStmts;
    while (!check(TokenType::OTHERWISE) && !check(TokenType::END) && !isAtEnd()) thenStmts.push_back(declaration());
    Statement* thenBranch = new BlockStatement(thenStmts); // True part
    Statement* elseBranch = NULL;
    if (match({TokenType::OTHERWISE})) { // False part (optional)
        vector<Statement*> elseStmts;
        while (!check(TokenType::END) && !isAtEnd()) elseStmts.push_back(declaration());
        elseBranch = new BlockStatement(elseStmts);
    }
    consume(TokenType::END, "Expected 'end' to close 'if'");
    return new IfStatement(cond, thenBranch, elseBranch);
}

// Logic for 'show 123'
Statement* Parser::printStatement() { return new PrintStatement(expression()); }

// Logic for 'while x > 0 do ... end'
Statement* Parser::whileStatement() {
    Expression* cond = expression(); consume(TokenType::DO, "Expected 'do'");
    return new WhileStatement(cond, parseBlock());
}

// Logic for 'repeat 10 times ... end'
Statement* Parser::repeatStatement() {
    Expression* count = expression(); consume(TokenType::TIMES, "Expected 'times'");
    return new RepeatStatement(count, parseBlock());
}

// Logic for reading a group of lines until 'end'
Statement* Parser::parseBlock() {
    vector<Statement*> stmts;
    while (!check(TokenType::END) && !isAtEnd()) stmts.push_back(declaration());
    consume(TokenType::END, "Expected 'end'");
    return new BlockStatement(stmts);
}

// Logic for a normal line of code or an assignment like 'x = 10'
Statement* Parser::expressionStatement() {
    Expression* expr = expression();
    if (match({TokenType::ASSIGN})) { // It's an assignment
        VariableExpression* var = dynamic_cast<VariableExpression*>(expr);
        if (var != NULL) return new AssignmentStatement(var->name, expression());
        IndexExpression* idx = dynamic_cast<IndexExpression*>(expr);
        if (idx != NULL) return new AssignmentStatement(idx->name, expression(), idx->index);
    }
    return new ExpressionStatement(expr);
}

// --- Order of Operations (Precedence) ---
// We start from the bottom (weakest) and go up to the top (strongest)

Expression* Parser::expression() { return logicOr(); }

Expression* Parser::logicOr() { 
    Expression* e = logicAnd(); 
    while (match({TokenType::OR})) {
        Token op = previous();
        Expression* right = logicAnd();
        e = new BinaryExpression(e, op, right);
    }
    return e; 
}

Expression* Parser::logicAnd() { 
    Expression* e = equality(); 
    while (match({TokenType::AND})) {
        Token op = previous();
        Expression* right = equality();
        e = new BinaryExpression(e, op, right);
    }
    return e; 
}

Expression* Parser::equality() { 
    Expression* e = comparison(); 
    while (match({TokenType::EQUAL, TokenType::NOT_EQUAL})) {
        Token op = previous();
        Expression* right = comparison();
        e = new BinaryExpression(e, op, right);
    }
    return e; 
}

Expression* Parser::comparison() { 
    Expression* e = term(); 
    while (match({TokenType::GREATER, TokenType::GREATER_EQUAL, TokenType::LESS, TokenType::LESS_EQUAL})) {
        Token op = previous();
        Expression* right = term();
        e = new BinaryExpression(e, op, right);
    }
    return e; 
}

Expression* Parser::term() { 
    Expression* e = factor(); 
    while (match({TokenType::MINUS, TokenType::PLUS})) {
        Token op = previous();
        Expression* right = factor();
        e = new BinaryExpression(e, op, right);
    }
    return e; 
}

Expression* Parser::factor() { 
    Expression* e = unary(); 
    while (match({TokenType::SLASH, TokenType::STAR, TokenType::MODULO})) {
        Token op = previous();
        Expression* right = unary();
        e = new BinaryExpression(e, op, right);
    }
    return e; 
}

Expression* Parser::unary() { 
    if (match({TokenType::MINUS})) return new BinaryExpression(new LiteralExpression(TokenType::NUMBER, "0"), previous(), unary()); 
    return call(); 
}

// Logic for 'myFunc()' or 'arr[0]'
Expression* Parser::call() {
    Expression* e = primary();
    while (true) {
        if (match({TokenType::LPAREN})) { // Function call
            vector<Expression*> args;
            if (!check(TokenType::RPAREN)) { do { args.push_back(expression()); } while (match({TokenType::COMMA})); }
            consume(TokenType::RPAREN, "Expected ')' after call");
            VariableExpression* var = dynamic_cast<VariableExpression*>(e);
            if (var != NULL) e = new CallExpression(var->name, args);
        } else if (match({TokenType::LBRACKET})) { // Array index
            Expression* idx = expression(); consume(TokenType::RBRACKET, "Expected ']' after array index");
            VariableExpression* var = dynamic_cast<VariableExpression*>(e);
            if (var != NULL) e = new IndexExpression(var->name, idx);
        } else break;
    }
    return e;
}

// The base level: raw values, variables, input, or brackets
Expression* Parser::primary() {
    if (match({TokenType::NUMBER, TokenType::STRING})) return new LiteralExpression(previous().getType(), previous().getLexeme());
    if (match({TokenType::IDENTIFIER})) return new VariableExpression(previous());
    if (match({TokenType::LISTEN})) return new InputExpression();
    if (match({TokenType::LBRACKET})) { // Array creation [1, 2, 3]
        vector<Expression*> els;
        if (!check(TokenType::RBRACKET)) { do { els.push_back(expression()); } while (match({TokenType::COMMA})); }
        consume(TokenType::RBRACKET, "Expected ']' at end of array");
        return new ArrayExpression(els);
    }
    if (match({TokenType::LPAREN})) { // Brackets ( ) for priority
        Expression* e = expression(); consume(TokenType::RPAREN, "Expected ')' to close brackets"); 
        return e; 
    }
    return NULL;
}

// The main loop that parses the whole file into a list of statements
vector<Statement*> Parser::parse() {
    vector<Statement*> stmts;
    while (!isAtEnd()) stmts.push_back(declaration());
    return stmts;
}

} // namespace MiniLang
