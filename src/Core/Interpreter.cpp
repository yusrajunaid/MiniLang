#include "Interpreter.h"
#include <iostream>

namespace MiniLang {

// Constructor: Creates a Global memory scope
Interpreter::Interpreter() { globals = new Environment(); environment = globals; }

// Helper: Goes into an expression and returns its final value
RuntimeValue Interpreter::evaluate(Expression* expr) { expr->accept(*this); return lastResult; }

// Helper: Runs a single statement
void Interpreter::execute(Statement* stmt) {
    if (++steps > 50000) { outputBuffer += "Error: Infinite loop!\n"; return; } // Anti-crash
    stmt->accept(*this); // Run the statement
}

// Helper: Runs a block of code (like inside an 'if' or function) with its own local memory
void Interpreter::executeBlock(vector<Statement*> stmts, Environment* env) {
    Environment* previous = this->environment; // Save old memory
    this->environment = env; // Switch to new memory
    for (int i = 0; i < (int)stmts.size(); i++) execute(stmts[i]); // Run all lines
    this->environment = previous; // Restore old memory
}

// Logic for Math (+, -, *, /) and Logic (==, >, <, and, or)
void Interpreter::visitBinaryExpression(BinaryExpression* expr) {
    RuntimeValue left = evaluate(expr->left); 
    RuntimeValue right = evaluate(expr->right);
    TokenType op = expr->op.getType();

    if (op == TokenType::PLUS) { 
        if (left.type == ValueType::NUMBER && right.type == ValueType::NUMBER) {
            lastResult = RuntimeValue(left.numberValue + right.numberValue); 
        } else {
            // For strings or mixed types, join them as text
            lastResult = RuntimeValue(left.toString() + right.toString()); 
        }
    }
    else if (op == TokenType::MINUS) lastResult = RuntimeValue(left.numberValue - right.numberValue);
    else if (op == TokenType::STAR) lastResult = RuntimeValue(left.numberValue * right.numberValue);
    else if (op == TokenType::SLASH) { 
        if (right.numberValue == 0) { outputBuffer += "Error: Division by zero!\n"; return; } 
        lastResult = RuntimeValue(left.numberValue / right.numberValue); 
    }
    else if (op == TokenType::MODULO) lastResult = RuntimeValue((double)((int)left.numberValue % (int)right.numberValue));
    else if (op == TokenType::EQUAL) lastResult = RuntimeValue(left.toString() == right.toString());
    else if (op == TokenType::NOT_EQUAL) lastResult = RuntimeValue(left.toString() != right.toString());
    else if (op == TokenType::GREATER) lastResult = RuntimeValue(left.numberValue > right.numberValue);
    else if (op == TokenType::GREATER_EQUAL) lastResult = RuntimeValue(left.numberValue >= right.numberValue);
    else if (op == TokenType::LESS) lastResult = RuntimeValue(left.numberValue < right.numberValue);
    else if (op == TokenType::LESS_EQUAL) lastResult = RuntimeValue(left.numberValue <= right.numberValue);
    else if (op == TokenType::AND) lastResult = RuntimeValue(left.isTruthy() && right.isTruthy());
    else if (op == TokenType::OR) lastResult = RuntimeValue(left.isTruthy() || right.isTruthy());
    else {
        string msg = "Internal Error: Unknown operator " + to_string((int)op) + " at line " + to_string(expr->op.getLine());
        cout << msg << endl;
        outputBuffer += msg + "\n";
        lastResult = RuntimeValue(); 
    }
}

// Logic for raw numbers and text
void Interpreter::visitLiteralExpression(LiteralExpression* expr) { 
    if (expr->type == TokenType::NUMBER) lastResult = RuntimeValue(stod(expr->value)); // Convert text "123" to number 123
    else if (expr->type == TokenType::STRING) lastResult = RuntimeValue(expr->value); 
    else lastResult = RuntimeValue(); 
}

// Logic for getting a variable's value from memory
void Interpreter::visitVariableExpression(VariableExpression* expr) { lastResult = environment->get(expr->name); }

// Logic for running a function
void Interpreter::visitCallExpression(CallExpression* expr) {
    RuntimeValue callee = environment->get(expr->callee); // Get the function code
    if (callee.type != ValueType::FUNCTION) { outputBuffer += "Error: Not a function!\n"; return; }
    
    // Evaluate all input arguments
    vector<RuntimeValue> args; 
    for (int i = 0; i < (int)expr->arguments.size(); i++) args.push_back(evaluate(expr->arguments[i]));
    
    // Create new local memory for this function call
    Environment* callEnv = new Environment(callee.closure);
    for (int i = 0; i < (int)callee.functionValue->parameters.size(); i++) 
        callEnv->define(callee.functionValue->parameters[i].getLexeme(), args[i]);
    
    // Run the code inside the function
    executeBlock(((BlockStatement*)callee.functionValue->body)->statements, callEnv);
    lastResult = RuntimeValue();
}

// Logic for creating an array [1, 2, 3]
void Interpreter::visitArrayExpression(ArrayExpression* expr) { 
    vector<RuntimeValue> elements; 
    for (int i = 0; i < (int)expr->elements.size(); i++) elements.push_back(evaluate(expr->elements[i])); 
    lastResult = RuntimeValue(elements); 
}

// Logic for getting an item from an array like arr[0]
void Interpreter::visitIndexExpression(IndexExpression* expr) { 
    RuntimeValue arr = environment->get(expr->name); 
    RuntimeValue idx = evaluate(expr->index); 
    int i = (int)idx.numberValue; 
    if (arr.type == ValueType::ARRAY && i >= 0 && i < (int)arr.arrayValue.size()) 
        lastResult = arr.arrayValue[i]; 
    else lastResult = RuntimeValue(); 
}

// Logic for 'listen' keyword (getting user input)
void Interpreter::visitInputExpression(InputExpression* expr) { 
    if (inputIdx < (int)inputs.size()) { 
        string val = inputs[inputIdx++]; 
        try { lastResult = RuntimeValue(stod(val)); } catch (...) { lastResult = RuntimeValue(val); } 
    } else throw InputRequiredException(); // Pause and ask for input
}

// Logic for a block of code { ... }
void Interpreter::visitBlockStatement(BlockStatement* stmt) { executeBlock(stmt->statements, new Environment(environment)); }

// Logic for 'create variable x as 10'
void Interpreter::visitVariableDeclaration(VariableDeclaration* stmt) { 
    RuntimeValue val = stmt->initializer ? evaluate(stmt->initializer) : RuntimeValue(); 
    environment->define(stmt->name.getLexeme(), val); 
}

// Logic for 'x = 20' or 'arr[0] = 5'
void Interpreter::visitAssignmentStatement(AssignmentStatement* stmt) { 
    RuntimeValue val = evaluate(stmt->value); 
    if (stmt->index) { // Change an array item
        RuntimeValue arrValue = environment->get(stmt->name); 
        if (arrValue.type != ValueType::ARRAY) { outputBuffer += "Error: Not an array!\n"; return; }
        
        int i = (int)evaluate(stmt->index).numberValue; 
        if (i < 0) { outputBuffer += "Error: Negative index!\n"; return; }
        
        // If index is outside current size, expand the array
        if (i >= (int)arrValue.arrayValue.size()) {
            arrValue.arrayValue.resize(i + 1);
        }
        
        arrValue.arrayValue[i] = val; 
        environment->assign(stmt->name, arrValue); 
    } else environment->assign(stmt->name, val); // Change a normal variable
}

// Logic for 'show 123'
void Interpreter::visitPrintStatement(PrintStatement* stmt) { outputBuffer += evaluate(stmt->expression).toString() + "\n"; }

// Logic for 'if' choice
void Interpreter::visitIfStatement(IfStatement* stmt) { 
    if (evaluate(stmt->condition).isTruthy()) execute(stmt->thenBranch); 
    else if (stmt->elseBranch) execute(stmt->elseBranch); 
}

// Logic for 'while' loop
void Interpreter::visitWhileStatement(WhileStatement* stmt) { while (evaluate(stmt->condition).isTruthy()) execute(stmt->body); }

// Logic for 'repeat' loop
void Interpreter::visitRepeatStatement(RepeatStatement* stmt) { 
    int count = (int)evaluate(stmt->count).numberValue; 
    for (int i = 0; i < count; i++) execute(stmt->body); 
}

// Logic for saving a function definition into memory
void Interpreter::visitFunctionStatement(FunctionStatement* stmt) { environment->define(stmt->name.getLexeme(), RuntimeValue(stmt, environment)); }

// Logic for a line that is just a single expression
void Interpreter::visitExpressionStatement(ExpressionStatement* stmt) { evaluate(stmt->expression); }

// Main entry: runs all statements in the program
void Interpreter::interpret(vector<Statement*> stmts) { 
    try { 
        waiting = false; steps = 0; 
        for (int i = 0; i < (int)stmts.size(); i++) { if (waiting) break; execute(stmts[i]); } 
    } catch (InputRequiredException) { 
        waiting = true; // Pause if input is needed
    } catch (...) { 
        outputBuffer += "An unknown error occurred.\n"; 
    } 
}

// Helper functions for inputs and outputs
void Interpreter::setInputs(vector<string> in) { inputs = in; inputIdx = 0; waiting = false; }
bool Interpreter::isWaiting() { return waiting; }
string Interpreter::getOutput() { return outputBuffer; }
void Interpreter::clearOutput() { outputBuffer = ""; }

} // namespace MiniLang
