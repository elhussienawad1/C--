/*
 * C-- abstract syntax tree
 *
 * The parser (parser.y) builds this tree with its action rules; the
 * semantic analyzer / quadruple generator (semantic.cpp) walks it.
 * Building a tree first lets the analyzer see every class member and
 * function signature before checking bodies, so functions may call
 * functions defined later and methods may use fields declared later.
 */
#ifndef CMM_AST_H
#define CMM_AST_H

#include <string>
#include <vector>

enum class NK {
    /* structure */
    Program,      /* list = top-level declarations                            */
    DeclGroup,    /* list = VarDecl nodes from one "int a, b = 1;" line        */
    VarDecl,      /* name, type, isConst, a = initializer, hasArgs + list=args  */
    Func,         /* name, type = return type, list = Params, a = body Block   */
                  /* isCtor = constructor                                       */
    Param,        /* name, type                                                 */
    Class,        /* name, list = members (DeclGroup / Func / Access)           */
    Access,       /* isPublic: a "public:" or "private:" label                  */

    /* statements */
    Block,        /* list = statements                                          */
    If,           /* a = cond, b = then block, c = else (Block / If / null)     */
    While,        /* a = cond, b = body                                         */
    Repeat,       /* a = body, b = cond                                         */
    For,          /* a = init (DeclGroup / Assign / ExprStmt / null),           */
                  /* b = cond (null = true), c = update (null), d = body        */
    Switch,       /* a = expr, list = Case nodes                                */
    Case,         /* a = label literal (null = default), list = statements      */
    Break, Continue,
    Return,       /* a = value (nullable)                                       */
    Print,        /* a = value                                                  */
    Assign,       /* name = op ("=", "+=", "-=", "*=", "/=", "++", "--")        */
                  /* a = lvalue, b = value (null for ++ / --)                   */
    ExprStmt,     /* a = call                                                   */

    /* expressions */
    Binary,       /* name = operator, a, b                                      */
    Unary,        /* name = operator ("-" or "!"), a                            */
    IntLit, FloatLit, CharLit, StrLit, BoolLit,
    Ident,        /* name                                                       */
    Member,       /* a = object expression, name = field                        */
    Call,         /* name = function, list = args                               */
    MethodCall,   /* a = object expression, name = method, list = args          */
};

struct Node {
    NK          k;
    int         line = 0;
    std::string name;      /* identifier / operator                    */
    std::string type;      /* declared type name                       */
    int         ival = 0;  /* IntLit, BoolLit, CharLit                 */
    double      fval = 0;  /* FloatLit                                 */
    std::string sval;      /* StrLit value, or literal source text     */
    bool        isConst  = false;
    bool        hasArgs  = false;
    bool        isPublic = false;
    bool        isCtor   = false;
    Node*       a = nullptr;
    Node*       b = nullptr;
    Node*       c = nullptr;
    Node*       d = nullptr;
    std::vector<Node*> list;

    Node(NK kind, int ln) : k(kind), line(ln) {}
};

inline Node* mk(NK k, int line, Node* a = nullptr, Node* b = nullptr,
                Node* c = nullptr, Node* d = nullptr) {
    Node* n = new Node(k, line);
    n->a = a; n->b = b; n->c = c; n->d = d;
    return n;
}

#endif
