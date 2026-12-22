%{
/*
 * C-- (C Minus Minus) parser - Phase II
 *
 * The action rules build an abstract syntax tree (ast.h). The semantic
 * analyzer (semantic.cpp) then walks the tree, fills the symbol table and
 * produces the quadruples.
 *
 * Syntax errors are reported with the line, the offending lexeme, what was
 * found and what was expected. The "error" productions let the parser
 * recover and keep going, so several syntax errors are reported in one run.
 */
#include <cstdio>
#include <cstdlib>
#include <cstring>      /* strdup: not pulled in implicitly on Linux */
#include <string>
#include "ast.h"

int  yylex(void);
void yyerror(const char* msg);

extern int   yylineno;
extern char* yytext;

Node* program_root  = nullptr;
int   syntax_errors = 0;

static Node* list_node(NK k, int line) { return new Node(k, line); }
static Node* push(Node* l, Node* x)     { if (x) l->list.push_back(x); return l; }
%}

%code requires {
#include "ast.h"
}

%union {
    char*  sval;
    int    ival;
    double fval;
    char   cval;
    Node*  node;
}

%locations
%define parse.error verbose

/* ---------- tokens ---------- */
%token INT FLOAT CHAR BOOL STRING VOID CONST
%token IF ELSE WHILE REPEAT UNTIL FOR SWITCH CASE DEFAULT BREAK CONTINUE RETURN
%token CLASS PUBLIC PRIVATE
%token PRINT TRUE FALSE
%token EQ NE LE GE AND OR
%token PLUS_ASSIGN MINUS_ASSIGN MUL_ASSIGN DIV_ASSIGN INC DEC

%token <sval> ID STRING_LIT
%token <ival> INT_LIT
%token <fval> FLOAT_LIT
%token <cval> CHAR_LIT

%type <sval> type prim_type
%type <node> top_decls top_decl var_decl decl_items decl_item
%type <node> local_var_decl local_decl_items local_decl_item
%type <node> const_decl const_items const_item
%type <node> func_decl params param_list param
%type <node> class_decl members member
%type <node> block stmts stmt simple_stmt if_stmt for_init for_update opt_expr
%type <node> cases case_clause case_label
%type <node> lvalue call args arg_list expr literal

/* ---------- operator precedence (lowest to highest) ---------- */
%left OR
%left AND
%nonassoc EQ NE
%nonassoc '<' '>' LE GE
%left '+' '-'
%left '*' '/' '%'
%precedence UMINUS '!'

%token-table
%start program

%%

/* ================= program structure ================= */

program
    : top_decls                     { program_root = $1; }
    ;

top_decls
    : %empty                        { $$ = list_node(NK::Program, 1); }
    | top_decls top_decl            { $$ = push($1, $2); }
    ;

top_decl
    : var_decl ';'                  { $$ = $1; }
    | const_decl ';'                { $$ = $1; }
    | func_decl                     { $$ = $1; }
    | class_decl                    { $$ = $1; }
    | error ';'                     { $$ = nullptr; yyerrok; }   /* recovery */
    | error '}'                     { $$ = nullptr; yyerrok; }   /* recovery */
    ;

/* ================= types ================= */

type
    : prim_type                     { $$ = $1; }
    | ID                            { $$ = $1; }   /* class type, e.g. Point */
    ;

prim_type
    : INT                           { $$ = strdup("int"); }
    | FLOAT                         { $$ = strdup("float"); }
    | CHAR                          { $$ = strdup("char"); }
    | BOOL                          { $$ = strdup("bool"); }
    | STRING                        { $$ = strdup("string"); }
    ;

/* ================= declarations ================= */

/* global variables and class fields: no constructor-call initializer */
var_decl
    : type decl_items               {
                                      for (Node* d : $2->list) d->type = $1;
                                      $$ = $2;
                                    }
    ;

decl_items
    : decl_item                     { $$ = push(list_node(NK::DeclGroup, @1.first_line), $1); }
    | decl_items ',' decl_item      { $$ = push($1, $3); }
    ;

decl_item
    : ID                            { $$ = mk(NK::VarDecl, @1.first_line); $$->name = $1; }
    | ID '=' expr                   { $$ = mk(NK::VarDecl, @1.first_line, $3); $$->name = $1; }
    ;

/* local variables: may also construct objects, e.g. Point p(1, 2); */
local_var_decl
    : type local_decl_items         {
                                      for (Node* d : $2->list) d->type = $1;
                                      $$ = $2;
                                    }
    ;

local_decl_items
    : local_decl_item               { $$ = push(list_node(NK::DeclGroup, @1.first_line), $1); }
    | local_decl_items ',' local_decl_item { $$ = push($1, $3); }
    ;

local_decl_item
    : decl_item                     { $$ = $1; }
    | ID '(' args ')'               {
                                      $$ = mk(NK::VarDecl, @1.first_line);
                                      $$->name = $1; $$->hasArgs = true; $$->list = $3->list;
                                    }
    ;

const_decl
    : CONST type const_items        {
                                      for (Node* d : $3->list) { d->type = $2; d->isConst = true; }
                                      $$ = $3;
                                    }
    ;

const_items
    : const_item                    { $$ = push(list_node(NK::DeclGroup, @1.first_line), $1); }
    | const_items ',' const_item    { $$ = push($1, $3); }
    ;

const_item
    : ID '=' expr                   { $$ = mk(NK::VarDecl, @1.first_line, $3); $$->name = $1; }
    ;

/* ================= functions ================= */

func_decl
    : type ID '(' params ')' block  {
                                      $$ = mk(NK::Func, @2.first_line, $6);
                                      $$->name = $2; $$->type = $1; $$->list = $4->list;
                                    }
    | VOID ID '(' params ')' block  {
                                      $$ = mk(NK::Func, @2.first_line, $6);
                                      $$->name = $2; $$->type = "void"; $$->list = $4->list;
                                    }
    ;

params
    : %empty                        { $$ = list_node(NK::Block, 0); }
    | param_list                    { $$ = $1; }
    ;

param_list
    : param                         { $$ = push(list_node(NK::Block, @1.first_line), $1); }
    | param_list ',' param          { $$ = push($1, $3); }
    ;

param
    : type ID                       { $$ = mk(NK::Param, @2.first_line); $$->type = $1; $$->name = $2; }
    ;

/* ================= classes ================= */

class_decl
    : CLASS ID '{' members '}' ';'  { $$ = $4; $$->name = $2; $$->line = @2.first_line; }
    ;

members
    : %empty                        { $$ = list_node(NK::Class, 0); }
    | members member                { $$ = push($1, $2); }
    ;

member
    : PUBLIC ':'                    { $$ = mk(NK::Access, @1.first_line); $$->isPublic = true; }
    | PRIVATE ':'                   { $$ = mk(NK::Access, @1.first_line); $$->isPublic = false; }
    | var_decl ';'                  { $$ = $1; }                        /* field          */
    | const_decl ';'                { $$ = $1; }                        /* constant field */
    | func_decl                     { $$ = $1; }                        /* method         */
    | ID '(' params ')' block       {                                   /* constructor    */
                                      $$ = mk(NK::Func, @1.first_line, $5);
                                      $$->name = $1; $$->type = "void";
                                      $$->list = $3->list; $$->isCtor = true;
                                    }
    | error ';'                     { $$ = nullptr; yyerrok; }          /* recovery */
    ;

/* ================= statements ================= */

block
    : '{' stmts '}'                 { $$ = $2; $$->line = @1.first_line; }
    ;

stmts
    : %empty                        { $$ = list_node(NK::Block, yylineno); }
    | stmts stmt                    { $$ = push($1, $2); }
    ;

stmt
    : local_var_decl ';'            { $$ = $1; }
    | const_decl ';'                { $$ = $1; }
    | simple_stmt ';'               { $$ = $1; }
    | if_stmt                       { $$ = $1; }
    | WHILE '(' expr ')' block      { $$ = mk(NK::While, @1.first_line, $3, $5); }
    | REPEAT block UNTIL '(' expr ')' ';'
                                    { $$ = mk(NK::Repeat, @1.first_line, $2, $5); $$->line = @3.first_line; }
    | FOR '(' for_init ';' opt_expr ';' for_update ')' block
                                    { $$ = mk(NK::For, @1.first_line, $3, $5, $7, $9); }
    | SWITCH '(' expr ')' '{' cases '}'
                                    { $$ = $6; $$->k = NK::Switch; $$->a = $3; $$->line = @1.first_line; }
    | BREAK ';'                     { $$ = mk(NK::Break, @1.first_line); }
    | CONTINUE ';'                  { $$ = mk(NK::Continue, @1.first_line); }
    | RETURN ';'                    { $$ = mk(NK::Return, @1.first_line); }
    | RETURN expr ';'               { $$ = mk(NK::Return, @1.first_line, $2); }
    | PRINT '(' expr ')' ';'        { $$ = mk(NK::Print, @1.first_line, $3); }
    | block                         { $$ = $1; }
    | error ';'                     { $$ = nullptr; yyerrok; }          /* recovery */
    ;

/* statements that are also allowed in for-loop headers */
simple_stmt
    : lvalue '=' expr               { $$ = mk(NK::Assign, @2.first_line, $1, $3); $$->name = "="; }
    | lvalue PLUS_ASSIGN expr       { $$ = mk(NK::Assign, @2.first_line, $1, $3); $$->name = "+="; }
    | lvalue MINUS_ASSIGN expr      { $$ = mk(NK::Assign, @2.first_line, $1, $3); $$->name = "-="; }
    | lvalue MUL_ASSIGN expr        { $$ = mk(NK::Assign, @2.first_line, $1, $3); $$->name = "*="; }
    | lvalue DIV_ASSIGN expr        { $$ = mk(NK::Assign, @2.first_line, $1, $3); $$->name = "/="; }
    | lvalue INC                    { $$ = mk(NK::Assign, @2.first_line, $1); $$->name = "++"; }
    | lvalue DEC                    { $$ = mk(NK::Assign, @2.first_line, $1); $$->name = "--"; }
    | call                          { $$ = mk(NK::ExprStmt, @1.first_line, $1); }
    ;

if_stmt
    : IF '(' expr ')' block                 { $$ = mk(NK::If, @1.first_line, $3, $5); }
    | IF '(' expr ')' block ELSE block      { $$ = mk(NK::If, @1.first_line, $3, $5, $7); }
    | IF '(' expr ')' block ELSE if_stmt    { $$ = mk(NK::If, @1.first_line, $3, $5, $7); }
    ;

for_init
    : %empty                        { $$ = nullptr; }
    | local_var_decl                { $$ = $1; }
    | simple_stmt                   { $$ = $1; }
    ;

for_update
    : %empty                        { $$ = nullptr; }
    | simple_stmt                   { $$ = $1; }
    ;

opt_expr
    : %empty                        { $$ = nullptr; }
    | expr                          { $$ = $1; }
    ;

cases
    : %empty                        { $$ = list_node(NK::Switch, yylineno); }
    | cases case_clause             { $$ = push($1, $2); }
    ;

case_clause
    : CASE case_label ':' stmts     { $$ = mk(NK::Case, @1.first_line, $2); $$->list = $4->list; }
    | DEFAULT ':' stmts             { $$ = mk(NK::Case, @1.first_line);     $$->list = $3->list; }
    ;

case_label
    : INT_LIT                       { $$ = mk(NK::IntLit, @1.first_line);  $$->ival = $1; }
    | '-' INT_LIT                   { $$ = mk(NK::IntLit, @1.first_line);  $$->ival = -$2; }
    | CHAR_LIT                      { $$ = mk(NK::CharLit, @1.first_line); $$->ival = $1; }
    ;

/* ================= expressions ================= */

lvalue
    : ID                            { $$ = mk(NK::Ident, @1.first_line); $$->name = $1; }
    | lvalue '.' ID                 { $$ = mk(NK::Member, @3.first_line, $1); $$->name = $3; }
    ;

call
    : ID '(' args ')'               { $$ = mk(NK::Call, @1.first_line); $$->name = $1; $$->list = $3->list; }
    | lvalue '.' ID '(' args ')'    {
                                      $$ = mk(NK::MethodCall, @3.first_line, $1);
                                      $$->name = $3; $$->list = $5->list;
                                    }
    ;

args
    : %empty                        { $$ = list_node(NK::Block, 0); }
    | arg_list                      { $$ = $1; }
    ;

arg_list
    : expr                          { $$ = push(list_node(NK::Block, @1.first_line), $1); }
    | arg_list ',' expr             { $$ = push($1, $3); }
    ;

expr
    : expr OR expr                  { $$ = mk(NK::Binary, @2.first_line, $1, $3); $$->name = "||"; }
    | expr AND expr                 { $$ = mk(NK::Binary, @2.first_line, $1, $3); $$->name = "&&"; }
    | expr EQ expr                  { $$ = mk(NK::Binary, @2.first_line, $1, $3); $$->name = "=="; }
    | expr NE expr                  { $$ = mk(NK::Binary, @2.first_line, $1, $3); $$->name = "!="; }
    | expr '<' expr                 { $$ = mk(NK::Binary, @2.first_line, $1, $3); $$->name = "<"; }
    | expr '>' expr                 { $$ = mk(NK::Binary, @2.first_line, $1, $3); $$->name = ">"; }
    | expr LE expr                  { $$ = mk(NK::Binary, @2.first_line, $1, $3); $$->name = "<="; }
    | expr GE expr                  { $$ = mk(NK::Binary, @2.first_line, $1, $3); $$->name = ">="; }
    | expr '+' expr                 { $$ = mk(NK::Binary, @2.first_line, $1, $3); $$->name = "+"; }
    | expr '-' expr                 { $$ = mk(NK::Binary, @2.first_line, $1, $3); $$->name = "-"; }
    | expr '*' expr                 { $$ = mk(NK::Binary, @2.first_line, $1, $3); $$->name = "*"; }
    | expr '/' expr                 { $$ = mk(NK::Binary, @2.first_line, $1, $3); $$->name = "/"; }
    | expr '%' expr                 { $$ = mk(NK::Binary, @2.first_line, $1, $3); $$->name = "%"; }
    | '-' expr %prec UMINUS         { $$ = mk(NK::Unary, @1.first_line, $2); $$->name = "-"; }
    | '!' expr                      { $$ = mk(NK::Unary, @1.first_line, $2); $$->name = "!"; }
    | '(' expr ')'                  { $$ = $2; }
    | literal                       { $$ = $1; }
    | lvalue                        { $$ = $1; }
    | call                          { $$ = $1; }
    ;

literal
    : INT_LIT                       { $$ = mk(NK::IntLit, @1.first_line);   $$->ival = $1; }
    | FLOAT_LIT                     { $$ = mk(NK::FloatLit, @1.first_line); $$->fval = $1; }
    | CHAR_LIT                      { $$ = mk(NK::CharLit, @1.first_line);  $$->ival = $1; }
    | STRING_LIT                    { $$ = mk(NK::StrLit, @1.first_line);   $$->sval = $1; }
    | TRUE                          { $$ = mk(NK::BoolLit, @1.first_line);  $$->ival = 1; }
    | FALSE                         { $$ = mk(NK::BoolLit, @1.first_line);  $$->ival = 0; }
    ;

%%

/*
 * Syntax error handler. Bison's verbose message looks like
 *   "syntax error, unexpected ID, expecting ';' or ','"
 * We drop the "syntax error, " prefix and add the line and the lexeme.
 */
/* friendlier names for token codes in bison's messages */
static std::string pretty(const std::string& tok) {
    static const char* names[][2] = {
        {"ID", "identifier"}, {"INT_LIT", "integer literal"}, {"FLOAT_LIT", "float literal"},
        {"CHAR_LIT", "char literal"}, {"STRING_LIT", "string literal"},
        {"EQ", "'=='"}, {"NE", "'!='"}, {"LE", "'<='"}, {"GE", "'>='"}, {"AND", "'&&'"},
        {"OR", "'||'"}, {"PLUS_ASSIGN", "'+='"}, {"MINUS_ASSIGN", "'-='"},
        {"MUL_ASSIGN", "'*='"}, {"DIV_ASSIGN", "'/='"}, {"INC", "'++'"}, {"DEC", "'--'"},
    };
    for (auto& n : names)
        if (tok == n[0]) return n[1];
    bool keyword = !tok.empty();
    for (char c : tok) if (c < 'A' || c > 'Z') keyword = false;
    if (keyword) {                       /* INT -> 'int', WHILE -> 'while' */
        std::string k = "'";
        for (char c : tok) k += (char)(c - 'A' + 'a');
        return k + "'";
    }
    return tok;
}

static std::string prettify(const std::string& m) {
    std::string out, word;
    for (size_t i = 0; i <= m.size(); i++) {
        char c = i < m.size() ? m[i] : ' ';
        if ((c >= 'A' && c <= 'Z') || c == '_') { word += c; continue; }
        out += pretty(word); word.clear();
        if (i < m.size()) out += c;
    }
    return out;
}

/*
 * Syntax error handler. Bison's verbose message looks like
 *   "syntax error, unexpected ID, expecting ';' or ','"
 * We report it as
 *   "Syntax error at line 4 near 'x': unexpected identifier, expecting ';' or ','"
 * The "error" productions in the grammar then resynchronize at the next
 * ';' or '}' so parsing continues and later errors are reported too.
 */
void yyerror(const char* msg) {
    syntax_errors++;
    std::string m = msg;
    const std::string prefix = "syntax error, ";
    if (m.compare(0, prefix.size(), prefix) == 0) m = m.substr(prefix.size());
    m = prettify(m);

    if (yytext && yytext[0] != '\0')
        fprintf(stderr, "Syntax error at line %d near '%s': %s\n", yylineno, yytext, m.c_str());
    else
        fprintf(stderr, "Syntax error at line %d: %s\n", yylineno, m.c_str());
}

/* Name of a token code, used by the -t token dump in main.cpp. */
const char* token_name(int tok) {
    return yytname[YYTRANSLATE(tok)];
}
