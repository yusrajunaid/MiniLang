#pragma once
#include "AST.h"         // Needs the Tree to run it
#include "Environment.h" // Needs Memory to store variables
#include <vector>
#include <string>

using namespace std;

namespace MiniLang {

// An exception used to stop execution when 'listen' needs user input
class InputRequiredException {};

// The Interpreter is the 'Brain' that follows the Tree and executes the code
class Interpreter : public ASTVisitor {
private:
    Environment* globals;    // The main global memory
    Environment* environment; // The current memory (can be local inside a function)
    string outputBuffer;     // A bucket to store all 'show' outputs
    RuntimeValue lastResult; // Stores the result of the last math we did
    
    vector<string> inputs;   // Pre-written inputs for the 'listen' command
    int inputIdx = 0;        // Which input we are currently reading
    bool waiting = false;    // Are we paused waiting for input?
    int steps = 0;           // A counter to stop infinite loops

    // Core helper functions:
    RuntimeValue evaluate(Expression* expr); // Calculates the value of an expression
    void execute(Statement* stmt);            // Runs a single statement
    void executeBlock(vector<Statement*> stmts, Environment* env); // Runs a group of lines

    // Visitor functions (One for every type of node in the tree):
    void visitBinaryExpression(BinaryExpression* expr) override;
    void visitLiteralExpression(LiteralExpression* expr) override;
    void visitVariableExpression(VariableExpression* expr) override;
    void visitCallExpression(CallExpression* expr) override;
    void visitArrayExpression(ArrayExpression* expr) override;
    void visitIndexExpression(IndexExpression* expr) override;
    void visitInputExpression(InputExpression* expr) override;
    void visitBlockStatement(BlockStatement* stmt) override;
    void visitVariableDeclaration(VariableDeclaration* stmt) override;
    void visitAssignmentStatement(AssignmentStatement* stmt) override;
    void visitPrintStatement(PrintStatement* stmt) override;
    void visitIfStatement(IfStatement* stmt) override;
    void visitWhileStatement(WhileStatement* stmt) override;
    void visitRepeatStatement(RepeatStatement* stmt) override;
    void visitFunctionStatement(FunctionStatement* stmt) override;
    void visitExpressionStatement(ExpressionStatement* stmt) override;

public:
    Interpreter(); // Constructor: sets up global memory
    void interpret(vector<Statement*> stmts); // Starts running the program
    void setInputs(vector<string> in);        // Fills the inputs for 'listen'
    bool isWaiting();  // Tells us if the program is paused
    string getOutput(); // Returns all the 'show' results
    void clearOutput(); // Resets the output buffer
};

} // namespace MiniLang
