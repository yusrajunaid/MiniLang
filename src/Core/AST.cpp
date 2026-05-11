#include "AST.h" // Include our list of nodes

namespace MiniLang {

// Binary Expression: saves left, operator, and right (e.g. 5 + 10)
BinaryExpression::BinaryExpression(Expression* l, Token o, Expression* r) { this->left = l; this->op = o; this->right = r; }
void BinaryExpression::accept(ASTVisitor& v) { v.visitBinaryExpression(this); } // Go to visitor

// Literal Expression: saves raw data like 123 or "abc"
LiteralExpression::LiteralExpression(TokenType t, string v) { this->type = t; this->value = v; }
void LiteralExpression::accept(ASTVisitor& v) { v.visitLiteralExpression(this); }

// Variable Expression: saves the name of the variable we want to use
VariableExpression::VariableExpression(Token n) { this->name = n; }
void VariableExpression::accept(ASTVisitor& v) { v.visitVariableExpression(this); }

// Call Expression: saves the function name and the inputs (arguments)
CallExpression::CallExpression(Token c, vector<Expression*> a) { this->callee = c; this->arguments = a; }
void CallExpression::accept(ASTVisitor& v) { v.visitCallExpression(this); }

// Array Expression: saves all the items inside the [ ] brackets
ArrayExpression::ArrayExpression(vector<Expression*> e) { this->elements = e; }
void ArrayExpression::accept(ASTVisitor& v) { v.visitArrayExpression(this); }

// Index Expression: saves the array name and the position [index]
IndexExpression::IndexExpression(Token n, Expression* i) { this->name = n; this->index = i; }
void IndexExpression::accept(ASTVisitor& v) { v.visitIndexExpression(this); }

// Input Expression: just runs the 'listen' command
void InputExpression::accept(ASTVisitor& v) { v.visitInputExpression(this); }

// Block Statement: saves a list of many statements (like inside a loop)
BlockStatement::BlockStatement(vector<Statement*> s) { this->statements = s; }
void BlockStatement::accept(ASTVisitor& v) { v.visitBlockStatement(this); }

// Variable Declaration: saves the name and the starting value (if any)
VariableDeclaration::VariableDeclaration(Token n, Expression* i) { this->name = n; this->initializer = i; }
void VariableDeclaration::accept(ASTVisitor& v) { v.visitVariableDeclaration(this); }

// Assignment Statement: saves name, new value, and index (if it's an array)
AssignmentStatement::AssignmentStatement(Token n, Expression* v, Expression* i) { this->name = n; this->value = v; this->index = i; }
void AssignmentStatement::accept(ASTVisitor& v) { v.visitAssignmentStatement(this); }

// Print Statement: saves the thing we want to 'show'
PrintStatement::PrintStatement(Expression* e) { this->expression = e; }
void PrintStatement::accept(ASTVisitor& v) { v.visitPrintStatement(this); }

// If Statement: saves the test condition, the 'then' part, and the 'otherwise' part
IfStatement::IfStatement(Expression* c, Statement* t, Statement* e) { this->condition = c; this->thenBranch = t; this->elseBranch = e; }
void IfStatement::accept(ASTVisitor& v) { v.visitIfStatement(this); }

// While Statement: saves the condition and the code to loop
WhileStatement::WhileStatement(Expression* c, Statement* b) { this->condition = c; this->body = b; }
void WhileStatement::accept(ASTVisitor& v) { v.visitWhileStatement(this); }

// Repeat Statement: saves how many times to repeat and the code
RepeatStatement::RepeatStatement(Expression* c, Statement* b) { this->count = c; this->body = b; }
void RepeatStatement::accept(ASTVisitor& v) { v.visitRepeatStatement(this); }

// Function Statement: saves name, parameters, and the code inside
FunctionStatement::FunctionStatement(Token n, vector<Token> p, Statement* b) { this->name = n; this->parameters = p; this->body = b; }
void FunctionStatement::accept(ASTVisitor& v) { v.visitFunctionStatement(this); }

// Expression Statement: just runs a single expression as a full line of code
ExpressionStatement::ExpressionStatement(Expression* e) { this->expression = e; }
void ExpressionStatement::accept(ASTVisitor& v) { v.visitExpressionStatement(this); }

} // namespace MiniLang
