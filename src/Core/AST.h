#pragma once
#include "Token.h" // We need tokens to build the tree
#include <vector>  // For lists of things
#include <string>  // For text

using namespace std;

namespace MiniLang {

class ASTVisitor; // A forward declaration (telling C++ that this class exists)

// This is the 'Grandpa' class for every piece of code in our tree
class ASTNode {
public:
    // The 'accept' function lets the Interpreter 'visit' this node and run it
    virtual void accept(ASTVisitor& visitor) = 0;
};

// Expressions are things that calculate a VALUE (like 5 + 5 or "hello")
class Expression : public ASTNode {};

// Statements are things that DO something (like 'show' or 'if' or 'create variable')
class Statement : public ASTNode {};

// --- Expressions (The parts that calculate values) ---

// Represents something like '5 + 10' or 'x * 2'
class BinaryExpression : public Expression {
public:
    Expression* left;  // The thing on the left side
    Token op;          // The operator (+, -, *, etc)
    Expression* right; // The thing on the right side

    // Constructor to save the left, operator, and right parts
    BinaryExpression(Expression* left, Token op, Expression* right);
    void accept(ASTVisitor& visitor) override; // Lets the interpreter run this math
};

// Represents a raw value like the number 123 or the text "hi"
class LiteralExpression : public Expression {
public:
    TokenType type; 
    string value;

    LiteralExpression(TokenType type, string value);
    void accept(ASTVisitor& visitor) override;
};

// Represents using a variable like 'x'
class VariableExpression : public Expression {
public:
    Token name;

    VariableExpression(Token name);
    void accept(ASTVisitor& visitor) override;
};

// Represents calling a function like 'myFunc(1, 2)'
class CallExpression : public Expression {
public:
    Token callee;                // The name of the function being called
    vector<Expression*> arguments; // The inputs given to the function

    CallExpression(Token callee, vector<Expression*> arguments);
    void accept(ASTVisitor& visitor) override;
};

// Represents an array like '[1, 2, 3]'
class ArrayExpression : public Expression {
public:
    vector<Expression*> elements; // All the items inside the brackets

    ArrayExpression(vector<Expression*> elements);
    void accept(ASTVisitor& visitor) override;
};

// Represents getting an item from an array like 'arr[0]'
class IndexExpression : public Expression {
public:
    Token name;        // The name of the array
    Expression* index; // The position we want to look at

    IndexExpression(Token name, Expression* index);
    void accept(ASTVisitor& visitor) override;
};

// Represents the 'listen' keyword which waits for user input
class InputExpression : public Expression {
public:
    void accept(ASTVisitor& visitor) override;
};

// --- Statements (The parts that perform actions) ---

// A 'Block' is just a group of statements inside 'if' or a function
class BlockStatement : public Statement {
public:
    vector<Statement*> statements; // All the lines of code inside this block

    BlockStatement(vector<Statement*> statements);
    void accept(ASTVisitor& visitor) override;
};

// Represents 'create variable x as 10'
class VariableDeclaration : public Statement {
public:
    Token name;             // The name of the new variable
    Expression* initializer; // The value we give it at the start

    VariableDeclaration(Token name, Expression* initializer);
    void accept(ASTVisitor& visitor) override;
};

// Represents changing a variable like 'x = 20' or 'arr[0] = 5'
class AssignmentStatement : public Statement {
public:
    Token name;        // The name of the variable
    Expression* value; // The new value to put inside it
    Expression* index; // If it's an array, which position to change (optional)

    AssignmentStatement(Token name, Expression* value, Expression* index = NULL);
    void accept(ASTVisitor& visitor) override;
};

// Represents the 'show' command (printing text)
class PrintStatement : public Statement {
public:
    Expression* expression; // The thing we want to show on the screen

    PrintStatement(Expression* expression);
    void accept(ASTVisitor& visitor) override;
};

// Represents an 'if' choice
class IfStatement : public Statement {
public:
    Expression* condition;  // The 'test' (e.g. is x > 5?)
    Statement* thenBranch;  // What to do if it's true
    Statement* elseBranch;  // What to do if it's false (optional)

    IfStatement(Expression* condition, Statement* thenBranch, Statement* elseBranch);
    void accept(ASTVisitor& visitor) override;
};

// Represents a 'while' loop
class WhileStatement : public Statement {
public:
    Expression* condition; // The loop keeps going while this is true
    Statement* body;       // The code to run over and over

    WhileStatement(Expression* condition, Statement* body);
    void accept(ASTVisitor& visitor) override;
};

// Represents 'repeat 5 times' loop
class RepeatStatement : public Statement {
public:
    Expression* count; // How many times to repeat
    Statement* body;   // The code to repeat

    RepeatStatement(Expression* count, Statement* body);
    void accept(ASTVisitor& visitor) override;
};

// Represents defining a function like 'function myFunc with a b'
class FunctionStatement : public Statement {
public:
    Token name;               // The name of the function
    vector<Token> parameters; // The input variables it expects
    Statement* body;          // The code inside the function

    FunctionStatement(Token name, vector<Token> parameters, Statement* body);
    void accept(ASTVisitor& visitor) override;
};

// Represents a line that is just an expression, like a function call by itself
class ExpressionStatement : public Statement {
public:
    Expression* expression;

    ExpressionStatement(Expression* expression);
    void accept(ASTVisitor& visitor) override;
};

// This is the 'Brain' of the Visitor Pattern. 
// It has a function for every possible type of node in our tree.
class ASTVisitor {
public:
    virtual void visitBinaryExpression(BinaryExpression* expr) = 0;
    virtual void visitLiteralExpression(LiteralExpression* expr) = 0;
    virtual void visitVariableExpression(VariableExpression* expr) = 0;
    virtual void visitCallExpression(CallExpression* expr) = 0;
    virtual void visitArrayExpression(ArrayExpression* expr) = 0;
    virtual void visitIndexExpression(IndexExpression* expr) = 0;
    virtual void visitInputExpression(InputExpression* expr) = 0;
    virtual void visitBlockStatement(BlockStatement* stmt) = 0;
    virtual void visitVariableDeclaration(VariableDeclaration* stmt) = 0;
    virtual void visitAssignmentStatement(AssignmentStatement* stmt) = 0;
    virtual void visitPrintStatement(PrintStatement* stmt) = 0;
    virtual void visitIfStatement(IfStatement* stmt) = 0;
    virtual void visitWhileStatement(WhileStatement* stmt) = 0;
    virtual void visitRepeatStatement(RepeatStatement* stmt) = 0;
    virtual void visitFunctionStatement(FunctionStatement* stmt) = 0;
    virtual void visitExpressionStatement(ExpressionStatement* stmt) = 0;
};

} // namespace MiniLang
