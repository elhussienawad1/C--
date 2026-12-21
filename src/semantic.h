/*
 * C-- semantic analyzer and quadruple generator
 *
 * One walk over the AST does three jobs:
 *   1. fills the symbol table (symtab.h)
 *   2. checks the program's meaning and reports semantic errors/warnings
 *   3. emits the intermediate code as quadruples (op, arg1, arg2, result)
 *
 * The walk has four passes:
 *   pass 1  declare every class name           (classes can be used before
 *                                                their declaration as types)
 *   pass 2  declare every class's members       (methods can use fields
 *           (fields, methods, constructor)       declared after them)
 *   pass 3  declare every global function       (functions can call
 *           signature                            functions defined later)
 *   pass 4  walk the declarations in source order: global variables,
 *           function bodies and method bodies; generate the quadruples
 */
#ifndef CMM_SEMANTIC_H
#define CMM_SEMANTIC_H

#include <cstdio>
#include <string>
#include <vector>
#include "ast.h"
#include "symtab.h"

struct Quad {
    std::string op, arg1, arg2, result;
};

struct Diagnostic {
    int         line;
    bool        isError;
    std::string msg;
    int         seq;
};

class Analyzer {
public:
    explicit Analyzer(SymbolTable& st) : st(st) {}

    void run(Node* program);

    int  errorCount() const   { return errors; }
    int  warningCount() const { return warnings; }

    void printDiagnostics(FILE* out) const;
    void printQuads(FILE* out, bool tsv = false) const;

    const std::vector<Quad>& quads() const { return code; }

private:
    /* ---------- operands produced by expressions ---------- */
    struct Operand {
        std::string place;   /* variable / temporary / literal text  */
        std::string type;    /* "error" when the expression is invalid */
    };
    /* an assignable location: a variable, or a field of an object */
    struct LValue {
        bool        ok      = false;
        bool        isField = false;
        std::string base;    /* variable name, or the object's place  */
        std::string field;
        std::string type;
        Symbol*     sym = nullptr;
        std::string desc;    /* for messages: "variable 'x'", "attribute 'p.x'" */
    };
    struct LoopCtx {
        std::string breakLabel, continueLabel;   /* continueLabel empty for switch */
    };

    SymbolTable& st;
    std::vector<Quad> globalCode;   /* global variable initialization */
    std::vector<Quad> funcCode;     /* functions, classes and methods */
    std::vector<Quad> code;         /* final: globalCode + CALL main + funcCode */
    std::vector<Quad>* out = &globalCode;

    std::vector<Diagnostic> diags;
    int errors = 0, warnings = 0, seq = 0;
    int tempCount = 0, labelCount = 0;

    std::vector<LoopCtx> loops;
    std::vector<std::pair<Symbol*, Node*>> classNodes;   /* class -> its AST */
    std::vector<std::pair<Symbol*, Node*>> funcNodes;    /* func/method -> its AST */
    std::vector<std::pair<Symbol*, Node*>> fieldInits;   /* field -> initializer */
    std::vector<std::string> usedQNames;                 /* quad names in this function */

    /* diagnostics */
    void error(int line, const std::string& msg);
    void warn(int line, const std::string& msg);

    /* code emission */
    void        emit(const std::string& op, const std::string& a1 = "",
                     const std::string& a2 = "", const std::string& res = "");
    std::string newTemp()  { return "t" + std::to_string(++tempCount); }
    std::string newLabel() { return "L" + std::to_string(++labelCount); }

    /* types */
    bool isPrimitive(const std::string& t) const;
    bool isNumeric(const std::string& t) const;
    bool isClassType(const std::string& t) const;
    bool typeExists(const std::string& t) const;
    bool canConvert(const std::string& from, const std::string& to) const;
    std::string convert(const Operand& v, const std::string& to);
    std::string coerce(const Operand& v, const std::string& to, int line, const std::string& what);

    /* passes */
    void declareClass(Node* cls);
    void declareMembers(Symbol* cls, Node* node);
    Symbol* declareFunction(Node* f, Symbol* cls, bool isPublic);
    void genClass(Symbol* cls, Node* node);
    void genFunction(Symbol* fn, Node* node);
    void genClassInit(Symbol* cls);
    bool needsInit(Symbol* cls, std::vector<Symbol*>& visiting);
    void constructDefault(const std::string& place, Symbol* cls);

    /* declarations and statements */
    void declGroup(Node* group);
    void varDecl(Node* d);
    void stmt(Node* s);
    void block(Node* b, bool newScope);
    void closeScopeChecks(Scope* s);
    std::string uniqueQName(const std::string& name);
    bool alwaysReturns(Node* s) const;

    /* expressions */
    Operand expr(Node* e);
    Operand readLValue(const LValue& lv);
    LValue  lvalue(Node* e, bool forWrite);
    void    store(const LValue& lv, const std::string& value);
    Operand call(Node* e, bool wantValue);
    bool    args(Symbol* callee, const std::string& what, Node* call,
                 std::vector<std::string>& places);
    Symbol* member(Symbol* cls, const std::string& name, int line, bool wantMethod);
    void    markRead(Symbol* s, int line);
    std::string checkBool(const Operand& v, int line, const char* ctx);
};

#endif
