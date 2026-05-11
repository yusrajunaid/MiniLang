#pragma once
#include "Token.h"
#include "AST.h"
#include <string>
#include <unordered_map> // For our variable dictionary
#include <vector>

using namespace std;

namespace MiniLang {

class Environment; // Forward declaration

// This defines the types of values our language can store
enum class ValueType { NIL, NUMBER, STRING, BOOLEAN, ARRAY, FUNCTION };

// The RuntimeValue class holds an actual piece of data (like the number 10)
class RuntimeValue {
public:
    ValueType type; // What type is this value?
    double numberValue; // If it's a number, store it here
    string stringValue; // If it's text, store it here
    bool boolValue;     // If it's true/false, store it here
    vector<RuntimeValue> arrayValue; // If it's a list, store it here
    FunctionStatement* functionValue; // If it's a function, store the code here
    Environment* closure; // The memory scope where the function was born

    // Constructors to create different types of values:
    RuntimeValue();
    RuntimeValue(double n);
    RuntimeValue(string s);
    RuntimeValue(bool b);
    RuntimeValue(vector<RuntimeValue> a);
    RuntimeValue(FunctionStatement* f, Environment* c);

    string toString(); // Converts the value to text for 'show'
    bool isTruthy();   // Checks if the value counts as 'true'
};

// The Environment class is the 'Memory' or 'Scope' of our program
class Environment {
private:
    Environment* enclosing; // The 'parent' memory (e.g. Global scope is parent of Function scope)
    unordered_map<string, RuntimeValue> values; // The dictionary where variable names are mapped to values

public:
    Environment(); // Create global memory
    Environment(Environment* enclosing); // Create local memory with a parent

    void define(string name, RuntimeValue value); // Create a new variable
    void assign(Token name, RuntimeValue value); // Change an existing variable
    RuntimeValue get(Token name); // Get the value of a variable
    Environment* getEnclosing(); // Access the parent memory
};

} // namespace MiniLang
