/*
 * C-- symbol table
 *
 * Design
 * ------
 * The table is a tree of scopes. Each Scope owns the symbols declared
 * directly in it and points to its parent, so name lookup walks outward
 * from the innermost scope:
 *
 *     global
 *       |-- Point            (class scope: fields, methods, constructor)
 *       |     |-- Point.move (method scope: parameters + body locals)
 *       |           |-- Point.move.block1
 *       |-- main             (function scope)
 *             |-- main.block1 ...
 *
 * Scopes are never deleted, so the full table (including closed block
 * scopes) can be printed at the end of compilation.
 *
 * Every Symbol has the same fixed core (name, kind, type, scope, line) plus
 * a few optional fields used only by some kinds (parameter list for
 * functions and methods, member scope for classes, access for members).
 * New kinds can be added to SymKind without changing the table layout,
 * which is what makes the format extensible.
 */
#ifndef CMM_SYMTAB_H
#define CMM_SYMTAB_H

#include <map>
#include <string>
#include <vector>

enum class SymKind {
    Variable,     /* variable of primitive type          */
    Constant,     /* const variable                      */
    Parameter,    /* function / method parameter         */
    Object,       /* variable whose type is a class      */
    Function,     /* global function                     */
    Class,        /* class declaration                   */
    Field,        /* class data member (attribute)       */
    ConstField,   /* const class data member             */
    Method,       /* class member function               */
    Constructor,  /* class constructor                   */
};

enum class ScopeKind { Global, Class, Function, Block };

struct Scope;

struct Symbol {
    std::string name;
    SymKind     kind;
    std::string type;          /* int, float, char, bool, string, void or a class name */
    Scope*      scope = nullptr;
    int         line  = 0;

    bool initialized = false;  /* has been given a value             */
    bool used        = false;  /* has been read                      */
    bool warnedUninit = false; /* "used before init" already reported */

    /* class members */
    bool        isPublic = true;
    std::string ownerClass;    /* class that declares this member    */

    /* functions, methods, constructors: parameter list */
    std::vector<std::string> paramTypes;
    std::vector<std::string> paramNames;

    /* classes: scope that holds the members */
    Scope* members = nullptr;

    /* name used for this symbol in the quadruples (unique per function) */
    std::string qname;

    bool isCallable() const {
        return kind == SymKind::Function || kind == SymKind::Method ||
               kind == SymKind::Constructor;
    }
    bool isValue() const {
        return kind == SymKind::Variable || kind == SymKind::Constant ||
               kind == SymKind::Parameter || kind == SymKind::Object ||
               kind == SymKind::Field || kind == SymKind::ConstField;
    }
    bool isConst() const {
        return kind == SymKind::Constant || kind == SymKind::ConstField;
    }
};

struct Scope {
    std::string  name;
    ScopeKind    kind;
    Scope*       parent = nullptr;
    int          level  = 0;
    Symbol*      owner  = nullptr;    /* function/method/class that opened it */
    std::vector<Symbol*>           symbols;   /* in declaration order */
    std::map<std::string, Symbol*> byName;
    std::vector<Scope*>            children;
    int                            blockCount = 0;

    Symbol* find(const std::string& n) const {
        auto it = byName.find(n);
        return it == byName.end() ? nullptr : it->second;
    }
};

class SymbolTable {
public:
    SymbolTable();

    Scope* global() const  { return global_; }
    Scope* current() const { return current_; }

    /* open a new scope as a child of the current one and enter it */
    Scope* open(ScopeKind kind, const std::string& name, Symbol* owner = nullptr);
    /* open a nested block scope, named <parent>.blockN */
    Scope* openBlock();
    /* enter an existing scope (e.g. a class scope created earlier) */
    void   enter(Scope* s) { current_ = s; }
    void   close()         { if (current_->parent) current_ = current_->parent; }

    /* add a symbol to the current scope; returns nullptr if the name is
       already declared in that same scope (a redeclaration) */
    Symbol* declare(const std::string& name, SymKind kind, const std::string& type, int line);
    /* same, but into an explicit scope */
    Symbol* declareIn(Scope* s, const std::string& name, SymKind kind,
                      const std::string& type, int line);

    /* look a name up from the current scope outward */
    Symbol* lookup(const std::string& name) const;
    /* look a name up in the current scope only */
    Symbol* lookupLocal(const std::string& name) const { return current_->find(name); }
    /* look up a class by name (classes live in the global scope) */
    Symbol* lookupClass(const std::string& name) const;

    /* nearest enclosing function/method/constructor, and class */
    Symbol* currentFunction() const;
    Symbol* currentClass() const;

    void print(FILE* out, bool tsv = false) const;   /* tsv: tab-separated, for tools */

    /* all symbols in declaration order, across every scope */
    std::vector<Symbol*> all() const;

private:
    Scope* global_;
    Scope* current_;
    std::vector<Symbol*> order_;
};

const char* kindName(SymKind k);

#endif
