# C-- (C Minus Minus) Compiler — Project Report (Phase II)

**CMPN403 Languages and Compilers — Cairo University, Faculty of Engineering**

| Member | ID |
|---|---|
| Elhussien Mohamed Awad | 1220226 |
| Ali Khaled Hamdy | 1220261 |
| Omar Ahmed Reda | 1220130 |
| Mohamed Tarek Abdelkhalek | 1220195 |

---

## 1. Project Overview

C-- is a small, statically typed, C++-style language with variables and constants, expressions, assignment statements, `if`/`else`, `while`, `repeat`–`until`, `for`, `switch`, nested block scopes, functions, and classes with attributes, methods, constructors and objects.

The compiler reads a `.cmm` source file and:

1. **Lexical analysis** (Flex) — turns the text into tokens and reports lexical errors (illegal characters, unterminated strings/comments, malformed literals).
2. **Syntax analysis** (Bison) — checks the grammar and builds an abstract syntax tree (AST). Syntax errors are reported with the line, the offending lexeme and what the parser expected. Error productions let the parser recover, so several syntax errors are reported in one run.
3. **Semantic analysis** — fills the symbol table and checks the meaning of the program: declarations, types, initialization, classes, members and calls.
4. **Intermediate code generation** — produces quadruples `(op, arg1, arg2, result)`, including type-conversion quadruples.
5. **Output** — prints the syntax errors, semantic errors and warnings, the quadruples, and the symbol table.

### Pipeline

```
 source.cmm ─► lexer.l (Flex) ─► parser.y (Bison) ─► AST ─► semantic.cpp ─► quadruples
                     │                 │                        │
              lexical errors     syntax errors          symbol table (symtab.cpp)
                                 (+ recovery)           semantic errors / warnings
```

The parser's action rules build the AST. The analyzer then walks it in four passes:

| Pass | Work | Why |
|---|---|---|
| 1 | Declare every class name | A class can be used as a type before its declaration |
| 2 | Declare every class's members (fields, methods, constructor) | A method can use a field declared after it |
| 3 | Declare every global function's signature | Functions can call functions defined later (recursion, mutual calls) |
| 4 | Walk global variables, function bodies and class bodies in source order; check them and emit quadruples | — |

### Build and run

```
make                         # builds ./compiler (needs Flex, Bison ≥ 3, g++)
./compiler file.cmm          # errors + quadruples + symbol table
./compiler -t file.cmm       # also prints the token stream
./compiler -o out file.cmm   # also writes out/quads.txt, out/symbols.txt, out/errors.txt
make test                    # runs every program under tests/
```

**Docker (any OS, no local Flex/Bison/g++ needed):** `./docker.sh test` builds the image (Debian, Bison 3.8) and runs the test suite; `./docker.sh [-t] [-o dir] file.cmm` compiles a file; `./docker.sh shell` opens a shell in the container.

**GUI (optional):** `python3 gui/cmm_gui.py [file.cmm]` opens a desktop front end (Tkinter, standard library only). It has a code editor with line numbers and syntax highlighting, an example picker for every program under `tests/`, and a Compile button (Ctrl/Cmd+Enter). Results appear in tabs: Errors & Warnings (click one to jump to its line; error lines are highlighted in the editor), Quadruples, Symbol Table (double-click a symbol to jump to its declaration), Tokens and Raw Output.

Exit code: `0` when there are no errors (warnings are allowed), `1` otherwise. When there are lexical or syntax errors, semantic analysis and code generation are skipped.

### Source files

| File | Contents |
|---|---|
| `src/lexer.l` | Flex lexical analyzer |
| `src/parser.y` | Bison grammar, AST-building action rules, syntax error handler and recovery |
| `src/ast.h` | AST node definition |
| `src/symtab.h`, `src/symtab.cpp` | Symbol table (scope tree) |
| `src/semantic.h`, `src/semantic.cpp` | Semantic analyzer and quadruple generator |
| `src/main.cpp` | Compiler driver |
| `gui/cmm_gui.py` | Optional graphical interface |
| `tests/valid` | Correct programs (must compile) |
| `tests/invalid` | Lexical/syntax error programs |
| `tests/semantic` | Semantic error programs |
| `tests/warnings` | Programs that compile with warnings |

---

## 2. Tools and Technologies

| Tool | Use |
|---|---|
| **Flex 2.6** | Lexical analyzer generator (`lexer.l`) |
| **GNU Bison 3.8** | LALR(1) parser generator (`parser.y`); uses `%locations` for line numbers and `parse.error verbose` for detailed messages |
| **C++17 / g++** | All generated and hand-written code |
| **GNU Make** | Build (`Makefile`) |
| **Bash** | Test runner (`run_tests.sh`) |

On macOS, the system Bison is 2.3, which is too old; install Bison 3 with `brew install bison`. The Makefile uses it automatically.

---

## 3. Tokens

### 3.1 Keywords

| Token | Lexeme | Description |
|---|---|---|
| `INT` | `int` | Integer type |
| `FLOAT` | `float` | Floating-point type |
| `CHAR` | `char` | Character type |
| `BOOL` | `bool` | Boolean type |
| `STRING` | `string` | String type |
| `VOID` | `void` | Return type of a function that returns nothing |
| `CONST` | `const` | Constant declaration |
| `IF`, `ELSE` | `if`, `else` | Conditional statement |
| `WHILE` | `while` | Pre-test loop |
| `REPEAT`, `UNTIL` | `repeat`, `until` | Post-test loop; repeats until the condition is true |
| `FOR` | `for` | Counted loop |
| `SWITCH`, `CASE`, `DEFAULT` | `switch`, `case`, `default` | Multi-way branch |
| `BREAK` | `break` | Leave the nearest loop or switch |
| `CONTINUE` | `continue` | Next iteration of the nearest loop |
| `RETURN` | `return` | Return from a function, method or constructor |
| `CLASS` | `class` | Class declaration |
| `PUBLIC`, `PRIVATE` | `public`, `private` | Member access labels |
| `PRINT` | `print` | Built-in output statement |
| `TRUE`, `FALSE` | `true`, `false` | Boolean literals |

### 3.2 Identifiers and literals

| Token | Pattern | Example | Description |
|---|---|---|---|
| `ID` | `[A-Za-z_][A-Za-z0-9_]*` | `count`, `Point` | Names of variables, functions, classes, members |
| `INT_LIT` | `[0-9]+` | `42` | Integer literal |
| `FLOAT_LIT` | `[0-9]+.[0-9]+` | `3.14` | Floating-point literal |
| `CHAR_LIT` | one character or escape in `'…'` | `'a'`, `'\n'` | Character literal |
| `STRING_LIT` | characters/escapes in `"…"` | `"hi\n"` | String literal |

Supported escapes: `\n \t \r \0 \\ \' \"`. Comments (`// …` and `/* … */`) and whitespace are skipped.

### 3.3 Operators and punctuation

| Token | Lexeme | Description |
|---|---|---|
| `'+' '-' '*' '/' '%'` | `+ - * / %` | Arithmetic (unary `-` is negation) |
| `'<' '>'`, `LE`, `GE` | `< > <= >=` | Relational |
| `EQ`, `NE` | `== !=` | Equality |
| `AND`, `OR`, `'!'` | `&& \|\| !` | Logical |
| `'='` | `=` | Assignment |
| `PLUS_ASSIGN`, `MINUS_ASSIGN`, `MUL_ASSIGN`, `DIV_ASSIGN` | `+= -= *= /=` | Compound assignment |
| `INC`, `DEC` | `++ --` | Increment / decrement statement |
| `'.'` | `.` | Member access (attribute or method) |
| `'(' ')' '{' '}' ';' ',' ':'` | | Grouping, blocks, terminator, separator, labels |

Operator precedence, lowest to highest: `||`, `&&`, `== !=`, `< > <= >=`, `+ -`, `* / %`, unary `- !`, then member access and calls.

---

## 4. Quadruples

Every instruction has the form `(OP, ARG1, ARG2, RESULT)`; an unused field is shown as `-`. Temporaries are `t1, t2, …`, and labels are `L1, L2, …`. Literals appear as written (`5`, `2.5`, `'a'`, `"text"`, `true`).

### 4.1 Arithmetic, logical and relational

| Quadruple | Description |
|---|---|
| `ADD a, b, t` | t = a + b |
| `SUB a, b, t` | t = a − b |
| `MUL a, b, t` | t = a × b |
| `DIV a, b, t` | t = a / b |
| `MOD a, b, t` | t = a % b (integers only) |
| `NEG a, -, t` | t = −a |
| `CONCAT a, b, t` | t = string a followed by string b |
| `LT a, b, t` | t = (a < b) |
| `GT a, b, t` | t = (a > b) |
| `LE a, b, t` | t = (a ≤ b) |
| `GE a, b, t` | t = (a ≥ b) |
| `EQ a, b, t` | t = (a == b) |
| `NE a, b, t` | t = (a != b) |
| `AND a, b, t` | t = a && b |
| `OR a, b, t` | t = a \|\| b |
| `NOT a, -, t` | t = !a |

### 4.2 Type conversion

| Quadruple | Description |
|---|---|
| `ITOF a, -, t` | t = a converted from int to float |
| `CTOI a, -, t` | t = a converted from char to int (its character code) |

These are inserted automatically wherever an operator, assignment, argument or return needs a wider type. For example, `float f = n + 1.5;` gives `ITOF n, -, t1` then `ADD t1, 1.5, t2`. A char-to-float conversion is `CTOI` followed by `ITOF`.

### 4.3 Data movement and output

| Quadruple | Description |
|---|---|
| `ASSIGN a, -, x` | x = a |
| `PRINT a, -, -` | Print the value of a |

### 4.4 Control flow

| Quadruple | Description |
|---|---|
| `LABEL L, -, -` | Defines label L |
| `JMP -, -, L` | Unconditional jump to label L |
| `JF c, -, L` | Jump to L if c is false |
| `JT c, -, L` | Jump to L if c is true |
| `HALT -, -, -` | End of program |

Translation schemes:

| Statement | Quadruples |
|---|---|
| `if (c) S1 else S2` | code(c); `JF c L1`; S1; `JMP L2`; `LABEL L1`; S2; `LABEL L2` |
| `while (c) S` | `LABEL L1`; code(c); `JF c L2`; S; `JMP L1`; `LABEL L2` |
| `repeat S until (c);` | `LABEL L1`; S; `LABEL Lc`; code(c); `JF c L1`; `LABEL Lend` |
| `for (I; c; U) S` | I; `LABEL L1`; code(c); `JF c L3`; S; `LABEL L2`; U; `JMP L1`; `LABEL L3` |
| `switch (e) { case k: … }` | for each case: `EQ e k t`; `JT t Lk`; then `JMP Ldefault`/`Lend`; then the case bodies in order, each starting with `LABEL Lk`, so a case without `break` falls through |
| `break` / `continue` | `JMP` to the end label / continue label of the nearest loop (`break` also leaves a switch) |

### 4.5 Functions

| Quadruple | Description |
|---|---|
| `FUNC f, -, -` | Start of function f |
| `PARAMDEF type, -, p` | Declares formal parameter p of the given type (in order) |
| `PARAM a, -, -` | Pass a as the next argument of the coming call |
| `CALL f, n, t` | Call f with the last n arguments; store the result in t (`-` for void) |
| `RET a, -, -` | Return a (`RET -` for a void return) |
| `ENDFUNC f, -, -` | End of function f |

Program layout: first the global variable initializations, then `CALL main, 0`, then `HALT`, then the code of every function and class.

### 4.6 Classes and objects

| Quadruple | Description |
|---|---|
| `CLASS C, -, -` | Start of the code of class C |
| `ENDCLASS C, -, -` | End of the code of class C |
| `NEW C, -, x` | Allocate a new object of class C and bind it to x |
| `GETF obj, f, t` | t = obj.f (read attribute f of object obj) |
| `SETF obj, f, a` | obj.f = a (write attribute f of object obj) |
| `OBJPARAM obj, -, -` | Pass obj as the receiver (`this`) of the coming method call |
| `CALL C.m, n, t` | Call method m of class C (receiver from `OBJPARAM`) |

Inside a method, the receiver is called `this`, so a bare attribute name `x` becomes `GETF this, x, t` / `SETF this, x, a`. Methods are named `Class.method`, and the constructor is `Class.Class`. When a class has attribute initializers (for example `string label = "rect";`), the compiler generates a hidden method `Class.__init` that runs them, and calls it right after `NEW`. It also runs it for object attributes nested inside other objects.

---

## 5. Classes and Objects

### 5.1 Supported syntax

```c
class Point {                       // class declaration with a name
private:                            // access label (members are private by default)
    int x;                          // data members (attributes)
    int y;
public:
    const int DIM = 2;              // constant attribute with initializer
    Point(int a, int b) {           // constructor: same name as the class, no return type
        x = a; y = b;               // bare attribute names refer to this object
    }
    int getX() { return x; }        // member functions (methods)
    void move(int dx, int dy) { x += dx; y += dy; }
};                                  // ';' after the class body is required

class Rect {
public:
    Point topLeft;                  // attribute whose type is another class
    string label = "rect";          // attribute initializer
    int width() { return topLeft.getX(); }
};

int main() {
    Point p;                        // object declaration (default-initialized)
    Point q(1, 2);                  // object instantiation with constructor arguments
    Rect box;
    q.move(5, 5);                   // calling a method through an object
    box.label = "box";              // modifying an attribute with '.'
    box.topLeft.move(1, 1);         // chained member access
    int w = box.width();            // method call in an expression
    print(q.getX());
    return 0;
}
```

Rules:

- Classes are declared at global scope; a class name can be used as a type anywhere in the program.
- Members are **private by default**. `public:` and `private:` change the access of the members that follow.
- A private member can be used only inside methods of the same class (on `this` or on another object of that class).
- At most one constructor per class. `Point q(1, 2);` calls it with checked arguments. `Point p;` allocates the object and runs the attribute initializers; the constructor runs only if it takes no parameters.
- Constructor-call syntax `Point p(1, 2);` is allowed for local variables. At global scope and for attributes, `Point p;` must be used, because there `Point p(...)` would be ambiguous with a function declaration.
- Objects can be assigned (`a = b;`), passed as arguments, and returned from functions when the classes match.
- Out of scope: inheritance, `this` as a keyword, arrays, pointers, static members.

### 5.2 Class-related tokens

| Token | Lexeme | Role |
|---|---|---|
| `CLASS` | `class` | Starts a class declaration |
| `PUBLIC` | `public` | Access label: following members are public |
| `PRIVATE` | `private` | Access label: following members are private |
| `'.'` | `.` | Member access: `obj.attr`, `obj.method(…)` |
| `ID` | class name | Used as a type (`Point p;`) and as the constructor name |
| `'{' '}' ';' ':'` | | Class body, required trailing `;`, access-label colon |

### 5.3 Quadruples generated for class and object operations

| Source | Quadruples |
|---|---|
| `class Point { … };` | `CLASS Point` … method code … `ENDCLASS Point` |
| method `int getX() { return x; }` | `FUNC Point.getX`; `GETF this, x, t1`; `RET t1`; `ENDFUNC Point.getX` |
| `Point p;` | `NEW Point, -, p` (+ `OBJPARAM p`; `CALL Point.__init, 0` if the class has initializers) |
| `Point q(1, 2);` | `NEW Point, -, q`; `OBJPARAM q`; `PARAM 1`; `PARAM 2`; `CALL Point.Point, 2` |
| `box.label = "box";` | `SETF box, label, "box"` |
| `int a = q.x;` (inside the class) | `GETF q, x, t1`; `ASSIGN t1, -, a` |
| `q.move(5, 5);` | `OBJPARAM q`; `PARAM 5`; `PARAM 5`; `CALL Point.move, 2, -` |
| `int s = q.sum();` | `OBJPARAM q`; `CALL Point.sum, 0, t1`; `ASSIGN t1, -, s` |
| `box.topLeft.move(1, 1);` | `GETF box, topLeft, t1`; `OBJPARAM t1`; `PARAM 1`; `PARAM 1`; `CALL Point.move, 2, -` |
| `x += dx;` inside a method | `GETF this, x, t1`; `ADD t1, dx, t2`; `SETF this, x, t2` |

---

## 6. Symbol Table

### 6.1 Design

The symbol table is a **tree of scopes**. Each scope keeps its symbols in declaration order, with a hash map for lookup, and points to its parent. Lookup walks from the innermost scope outward. Scopes are kept after they close, so the whole table can be printed at the end.

```
global                     (level 0: global variables, constants, functions, classes)
├── Point                  (level 1: class scope — fields, methods, constructor)
│   ├── Point.Point        (level 2: constructor scope — parameters, locals)
│   └── Point.move
│       └── Point.move.block1
└── main                   (level 1: function scope — parameters and body locals)
    ├── main.block1        (nested { } block, loop body, switch body…)
    │   └── main.block1.block1
    └── main.block2
```

A method scope is a child of its class scope, so a bare attribute name inside a method is found by ordinary lookup, and a local variable or parameter with the same name hides it.

Each entry has a fixed core plus optional parts used by some kinds. New kinds can be added without changing the layout, which keeps the format extensible.

| Field | Meaning |
|---|---|
| name | Identifier |
| kind | `variable`, `constant`, `parameter`, `object`, `function`, `class`, `field`, `const field`, `method`, `constructor` |
| type | `int`, `float`, `char`, `bool`, `string`, `void` or a class name (return type for functions/methods) |
| scope / level | Scope name and nesting depth |
| line | Declaration line |
| initialized / used | Flags for the initialization and unused checks |
| access, owner class | For class members: `public`/`private` and the declaring class |
| parameter list | For functions, methods, constructors: parameter types and names |
| member scope | For classes: the scope that holds the members |
| quad name | Name used in the quadruples (a shadowing local `x` becomes `x_2`, a method `move` becomes `Point.move`) |

### 6.2 Sample output

```
#    NAME     KIND         TYPE   SCOPE        LEVEL LINE  INIT  USED  DETAILS
1    Point    class        Point  global       0     2     -     yes   3 field(s), 5 method(s)/ctor(s)
3    main     function     int    global       0     42    -     yes   params () returns int
4    x        field        int    Point        1     4     yes   yes   private
7    Point    constructor  void   Point        1     9     -     yes   public, params (int a, int b)
10   move     method       void   Point        1     17    -     yes   public, params (int dx, int dy) returns void
14   dx       parameter    int    Point.move   2     17    yes   yes
22   q        object       Point  main         1     44    yes   yes
```

---

## 7. Error Handling

### 7.1 Lexical errors

Illegal characters, unterminated strings, unterminated block comments, invalid character literals, and identifiers that start with a digit. Each is reported with its line, and lexing continues.

### 7.2 Syntax errors

`yyerror` reports the line, the lexeme, what the parser found and what it expected:

```
Syntax error at line 4 near 'x': unexpected identifier, expecting ';'
Syntax error at line 6 near 'while': unexpected 'while', expecting 'until'
Syntax error at line 6: unexpected end of file
```

**Recovery.** These `error` productions resynchronize the parser so it continues and reports later errors:

| Rule | Recovers from |
|---|---|
| `stmt : error ';'` | A bad statement inside a function: skip to the next `;` |
| `member : error ';'` | A bad member inside a class body |
| `top_decl : error ';'` and `top_decl : error '}'` | A bad global declaration, or the end of a broken function body |

For example, a file with four separate mistakes reports all four, at lines 4, 5, 7 and 10.

### 7.3 Semantic errors

| Check | Example message |
|---|---|
| Variable declaration conflicts (same scope, parameter vs. local, function names) | `redeclaration of 'x' (first declared at line 12 as variable)` |
| Use of undeclared variables / functions | `undeclared identifier 'y'`, `call to undeclared function 'missing'` |
| Improper use of a variable's type: assignment | `type mismatch: cannot assign a value of type 'string' to variable 'n' of type 'int'` |
| Improper use of a variable's type: operators | `invalid operand types for '+': 'int' and 'bool'` |
| Conditions must be `bool` | `condition of 'if' must be of type 'bool', found 'int'` |
| Assignment to a constant | `cannot assign to constant 'MAX'` |
| Duplicate class declarations | `duplicate declaration of class 'A' (first declared at line 8)` |
| Duplicate members in a class | `duplicate member 'v' in class 'B'` |
| Usage of undeclared classes | `undeclared class 'Shape' used in declaration of 's'` |
| Accessing undeclared attributes / methods | `class 'Account' has no attribute named 'owner'`, `… has no method named 'withdraw'` |
| Member access on a non-object | `cannot access attribute 'id' of a value of type 'int' (not an object)` |
| Access to private members from outside the class | `attribute 'balance' of class 'Account' is private` |
| Type compatibility when assigning to attributes | `cannot assign a value of type 'string' to attribute 'Account.id' of type 'int'` |
| Number of arguments for functions, methods, constructors | `method 'Vec.scale' expects 1 argument(s) but 2 were given` |
| Types of arguments | `argument 1 of method 'Vec.add': cannot convert 'string' to 'Vec' (parameter 'o')` |
| Calling an attribute / using a method as a value | `'id' is an attribute of class 'Account', not a method` |
| Constructor misuse | `class 'Empty' has no constructor, but object 'e' is given arguments` |
| A class containing itself | `class 'B' cannot contain an attribute of its own type` |
| Return statements | `void function 'log' cannot return a value`, `'main' must return a value of type 'int'` |
| Using a void result as a value | `function 'log' returns void, so its result cannot be used as a value` |
| `break` / `continue` outside loops | `'break' outside a loop or switch` |
| Switch rules | `duplicate case label 1`, `case label of type 'char' does not match switch type 'int'`, `multiple 'default' labels` |
| Division by a literal zero | `division by zero` |

### 7.4 Semantic warnings

These do not stop compilation.

| Check | Example |
|---|---|
| Variable used before being initialized | `variable 'u' is used before being initialized` |
| Unused variables, constants and objects | `variable 'unused' is declared but never used` |
| Missing return in a non-void function | `function 'pick' may reach its end without returning a value of type 'int'` |
| Missing or odd `main` | `no 'main' function is defined`, `'main' should return 'int'` |

### 7.5 Type rules

- **Numeric types:** `int`, `float`, `char`. Arithmetic on mixed operands widens `char` → `int` → `float`, adding `CTOI` / `ITOF` quadruples. `%` takes integers only.
- `+` also joins two strings (`CONCAT`).
- Relational operators take numbers. `==` and `!=` take two numbers or two values of the same primitive type. Objects cannot be compared.
- `&&`, `||` and `!` take `bool`. Conditions of `if`, `while`, `for` and `until` must be `bool`.
- **Implicit conversions** on assignment, argument passing and return: `int → float`, `char → int`, `char → float`. Narrowing (`float → int`) is an error.
- Objects can only be assigned or passed to the same class.
- Global variables are zero-initialized. Local variables must be assigned before they are read (otherwise a warning is reported).

---

## 8. Bonus Features Implemented

- Type-conversion quadruples (`ITOF`, `CTOI`), which the spec lists as optional.
- Constructors with argument checking (optional).
- Extra semantic checks: private member access, constants, `bool` conditions, `break`/`continue` placement, return-type and missing-return checks, switch label type, duplicate and `default` checks, void-value use, self-containing classes, division by a literal zero, and the `main` checks.
- Error recovery that reports several syntax errors in one run.
- A graphical interface (`gui/cmm_gui.py`), which the spec lists as optional.
- A regression test suite of 32 programs (`make test`).
