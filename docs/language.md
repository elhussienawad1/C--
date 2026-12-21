# C-- (C Minus Minus) — Language Reference (Phase II)

> Phase II adds the symbol table, quadruple generation, syntax error recovery and the semantic analyzer. See `report.md` for the full project report (tokens, quadruples, classes, symbol table and error checks).

C-- is a small C++-style language built with **Flex** (lexer) and **Bison** (parser), with all code compiled as C++ by g++. Source files use the `.cmm` extension.

## Build and run
```
make                        # builds ./compiler
./compiler file.cmm         # errors, quadruples and symbol table
./compiler -t file.cmm      # also prints the token stream
make test                   # runs every program under tests/
python3 gui/cmm_gui.py      # graphical interface
```

## Tokens

### Keywords
| Token | Lexeme | Description |
|---|---|---|
| INT, FLOAT, CHAR, BOOL, STRING | `int float char bool string` | Primitive types |
| VOID | `void` | Return type of a function that returns nothing |
| CONST | `const` | Constant declaration |
| IF, ELSE | `if else` | Conditional |
| WHILE | `while` | Pre-test loop |
| REPEAT, UNTIL | `repeat until` | Post-test loop (runs until the condition becomes true) |
| FOR | `for` | Counted loop |
| SWITCH, CASE, DEFAULT | `switch case default` | Multi-way branch |
| BREAK, CONTINUE | `break continue` | Loop/switch exit and loop continue |
| RETURN | `return` | Return from a function or method |
| CLASS | `class` | Class declaration |
| PUBLIC, PRIVATE | `public private` | Member access labels |
| PRINT | `print` | Built-in output statement |
| TRUE, FALSE | `true false` | Boolean literals |

### Literals and identifiers
| Token | Pattern | Example |
|---|---|---|
| ID | `[A-Za-z_][A-Za-z0-9_]*` | `count`, `Point` |
| INT_LIT | `[0-9]+` | `42` |
| FLOAT_LIT | `[0-9]+.[0-9]+` | `3.14` |
| CHAR_LIT | one character or escape in `'...'` | `'a'`, `'\n'` |
| STRING_LIT | characters/escapes in `"..."` | `"hi\n"` |

Supported escapes: `\n \t \r \0 \\ \' \"`.

### Operators and punctuation
| Token | Lexeme | Description |
|---|---|---|
| `+ - * / %` | | Arithmetic (unary `-` is negation) |
| `< > LE GE` | `< > <= >=` | Relational (non-associative) |
| `EQ NE` | `== !=` | Equality (non-associative) |
| `AND OR !` | `&& \|\| !` | Logical |
| `=` | | Assignment |
| PLUS_ASSIGN, MINUS_ASSIGN, MUL_ASSIGN, DIV_ASSIGN | `+= -= *= /=` | Compound assignment |
| INC, DEC | `++ --` | Increment/decrement statement |
| `.` | | Member access (attribute or method) |
| `( ) { } ; , :` | | Grouping, blocks, terminators, separators, labels |

Comments are `// ...` and `/* ... */`, and are ignored.

### Operator precedence (lowest → highest)
1. `||`
2. `&&`
3. `== !=`
4. `< > <= >=`
5. `+ -`
6. `* / %`
7. unary `- !`
8. member access `.` and calls

## Syntax overview

### Program
A program is a sequence of global declarations: variables, constants, functions and classes. Execution starts at `int main()`.

### Declarations
```
int x;              int a, b = 2, c;          const float PI = 3.14;
Point p;            Point q(1, 2);            // objects (local scope only)
```
Declarations may appear anywhere inside a block. A constant must be initialized.

### Statements
- **Assignment is a statement, not an expression:**
  - `x = e;`, `x += e;`, `x -= e;`, `x *= e;`, `x /= e;`
  - `x++;`, `x--;`
- **Braces are mandatory** for the bodies of `if`/`else`, `while`, `for`, `repeat` and `switch`.
```
if (c) { ... } else if (d) { ... } else { ... }
while (c) { ... }
repeat { ... } until (c);
for (int i = 0; i < n; i++) { ... }          // any of the three parts may be empty
switch (e) { case 1: ...; break; case 'a': ...; default: ... }
break;  continue;  return;  return e;  print(e);
{ ... }                                      // nested block = new scope
```

### Functions
```
int add(int a, int b) { return a + b; }
void hello() { print("hi"); }
```
Functions are defined at global scope only. There are no prototypes and no overloading.

### Classes and objects
```
class Point {
private:                       // members are private by default
    int x;
    int y;
public:
    Point(int a, int b) { x = a; y = b; }    // constructor: class name, no return type
    int sum() { return x + y; }              // method
    void move(int dx) { x += dx; }
};                                           // trailing ';' required

Point p(1, 2);      // object instantiation (with constructor args)
p.move(3);          // method call through an object
int s = p.sum();
r.topLeft.x = 5;    // chained member access and modification
```
- Inside a method, fields are referred to by their bare name. There is no `this` keyword, so a parameter or local variable with the same name as a field **shadows** that field.
- Methods and constructors are defined inside the class body.
- Out of scope: inheritance, arrays, pointers and static members.

## Known restrictions
- Constructor-style initialization `Point p(1, 2);` is allowed only for local variables. At global scope and for class fields it would be ambiguous with a function or method declaration, so only `Point p;` and `Point p = expr;` are allowed there.
- Comparison operators cannot be chained (`a < b < c` is a syntax error).
