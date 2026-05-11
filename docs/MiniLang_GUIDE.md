# MiniLang Programming Language Guide

Welcome to the official documentation for **MiniLang**, a futuristic, fully object-oriented programming language designed with human, English-like syntax. This guide will walk you through everything from writing your first lines of code to building advanced logic.

---

## 🟢 Beginner Guide

### 1. Variables
In MiniLang, you create variables using natural language. 
**Syntax:** `create variable <name> as <value>`

**Examples:**
```MiniLang
create variable age as 20
create variable name as "John Doe"
create variable price as 19.99
```

**Common Mistakes:**
- Missing the `as` keyword.
- Forgetting quotes around strings.

### 2. Output
To print something to the console, use the `show` keyword.
**Syntax:** `show <expression>`

**Examples:**
```MiniLang
show "Hello, World!"
show age
show "My name is " + name
```

### 3. Math
MiniLang supports standard arithmetic operations: `+`, `-`, `*`, `/`, and `%` (modulo).

**Examples:**
```MiniLang
create variable total as 10 + 5
create variable discount as total * 0.2
create variable final_price as total - discount
```

### 4. Strings
Strings are text enclosed in double quotes `""`. You can concatenate strings using the `+` operator.

**Examples:**
```MiniLang
create variable greeting as "Hello, " + "World!"
```

---

## 🟡 Intermediate Guide

### 1. Conditions (If/Else)
Make decisions in your code using `if`, `then`, `otherwise`, and `end`.

**Syntax:**
```MiniLang
if <condition> then
    <statements>
otherwise
    <statements>
end
```

**Examples:**
```MiniLang
create variable age as 20

if age > 18 then
    show "You are an adult."
otherwise
    show "You are a minor."
end
```
*Note: Conditions support `==`, `!=`, `<`, `>`, `<=`, `>=`.*

### 2. Loops
MiniLang offers two types of loops: `repeat` for fixed counting, and `while` for condition-based looping.

#### Repeat Loop
Repeats a block of code a specific number of times.
**Syntax:**
```MiniLang
repeat <count> times
    <statements>
end
```

**Examples:**
```MiniLang
repeat 5 times
    show "MiniLang is awesome!"
end
```

#### While Loop
Repeats as long as a condition is true.
**Syntax:**
```MiniLang
while <condition> do
    <statements>
end
```

**Examples:**
```MiniLang
create variable count as 0

while count < 3 do
    show "Count is: " + count
    count = count + 1
end
```

### 3. Arrays
Arrays let you store multiple values in a single variable.
**Syntax:** `create array <name> as [<value1>, <value2>, ...]`

**Examples:**
```MiniLang
- `create array myBoard as ["X", "O", "X"]`
- `show myBoard`
- `myBoard[0] = "O"` (Array indexing/assignment)
- `create variable move as listen` (User input)
```

---

## 🔴 Advanced Guide

### 1. Functions
Functions allow you to group code into reusable blocks.
**Syntax:**
```MiniLang
create function <name> with <parameter1> <parameter2>
    <statements>
end
```

**Examples:**
```MiniLang
create function greet with name
    show "Hello, " + name
end

greet("Alice")
greet("Bob")
```

### 2. Scope
Variables created inside a function or a block (`if`, `while`, `repeat`) are **local** to that block. They cannot be accessed outside of it.

**Examples:**
```MiniLang
create variable global_val as 10

if global_val == 10 then
    create variable local_val as 5
    show local_val  // This works
end

// show local_val  // ERROR: local_val is not defined here
```

### 3. Recursion
Since functions can call themselves, MiniLang supports recursion.

**Examples:**
```MiniLang
create function countdown with n
    if n == 0 then
        show "Blastoff!"
    otherwise
        show n
        countdown(n - 1)
    end
end

countdown(5)
```

### 4. Complex Expressions
You can combine multiple operations and conditions using parentheses `()`.

**Examples:**
```MiniLang
create variable result as (10 + 5) * (20 - 4)
if (age > 18) and (price < 50) then
    show "Buy it!"
end
```
*(Note: Logical `and` / `or` are part of the advanced expression evaluator).*

---
**Enjoy building with MiniLang!**
