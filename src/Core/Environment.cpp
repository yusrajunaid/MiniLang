#include "Environment.h"
#include <iostream>

namespace MiniLang {

// Constructors for different types of values
RuntimeValue::RuntimeValue() { type = ValueType::NIL; numberValue = 0; boolValue = false; functionValue = NULL; closure = NULL; }
RuntimeValue::RuntimeValue(double n) { type = ValueType::NUMBER; numberValue = n; boolValue = false; functionValue = NULL; closure = NULL; }
RuntimeValue::RuntimeValue(string s) { type = ValueType::STRING; stringValue = s; numberValue = 0; boolValue = false; functionValue = NULL; closure = NULL; }
RuntimeValue::RuntimeValue(bool b) { type = ValueType::BOOLEAN; boolValue = b; numberValue = 0; functionValue = NULL; closure = NULL; }
RuntimeValue::RuntimeValue(vector<RuntimeValue> a) { type = ValueType::ARRAY; arrayValue = a; numberValue = 0; boolValue = false; functionValue = NULL; closure = NULL; }
RuntimeValue::RuntimeValue(FunctionStatement* f, Environment* c) { type = ValueType::FUNCTION; functionValue = f; closure = c; numberValue = 0; boolValue = false; }

// Converts the internal value into a simple string (used for 'show')
string RuntimeValue::toString() {
    if (type == ValueType::NIL) return "nil";
    if (type == ValueType::NUMBER) {
        string s = to_string(numberValue);
        s.erase(s.find_last_not_of('0') + 1, string::npos); // Remove trailing zeros
        if (s.back() == '.') s.pop_back(); // Remove decimal point if not needed
        return s;
    }
    if (type == ValueType::STRING) return stringValue;
    if (type == ValueType::BOOLEAN) return boolValue ? "true" : "false";
    if (type == ValueType::ARRAY) {
        string s = "[";
        for (int i = 0; i < (int)arrayValue.size(); i++) {
            s += arrayValue[i].toString();
            if (i < (int)arrayValue.size() - 1) s += ", ";
        }
        return s + "]";
    }
    return "function";
}

// Logic to decide if a value is 'true' or 'false'
bool RuntimeValue::isTruthy() {
    if (type == ValueType::NIL) return false;
    if (type == ValueType::BOOLEAN) return boolValue;
    if (type == ValueType::NUMBER) return numberValue != 0;
    return true; // Strings and arrays are always 'true' if they exist
}

// Memory setup
Environment::Environment() { this->enclosing = NULL; } // Global scope has no parent
Environment::Environment(Environment* enclosing) { this->enclosing = enclosing; } // Local scope has a parent

// Create a new variable in the current memory scope
void Environment::define(string name, RuntimeValue value) { values[name] = value; }

// Change an existing variable. If not found here, check the parent scope.
void Environment::assign(Token name, RuntimeValue value) {
    string key = name.getLexeme();
    if (values.count(key)) { values[key] = value; return; }
    if (enclosing != NULL) { enclosing->assign(name, value); return; }
    cout << "Error: Undefined variable '" << key << "' at line " << name.getLine() << endl;
}

// Get a variable's value. If not found here, check the parent scope.
RuntimeValue Environment::get(Token name) {
    string key = name.getLexeme();
    if (values.count(key)) return values[key];
    if (enclosing != NULL) return enclosing->get(name);
    string err = "Error: Undefined variable '" + key + "' at line " + to_string(name.getLine());
    cout << err << endl;
    return RuntimeValue();
}

Environment* Environment::getEnclosing() { return enclosing; }

} // namespace MiniLang
