%{
/*
 * C-- (C Minus Minus) parser
 */
#include <cstdio>
#include <cstdlib>

int yylex(void);
void yyerror(const char* msg);

extern int   yylineno;
extern char* yytext;
%}

%union {
    char*  sval;
    int    ival;
    double fval;
    char   cval;
}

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
    : top_decls
    ;

top_decls
    : %empty
    | top_decls top_decl
    ;

top_decl
    : var_decl ';'
    | const_decl ';'
    | func_decl
    | class_decl
    ;

/* ================= types ================= */

type
    : prim_type
    | ID                      /* class type, e.g. Point */
    ;

prim_type
    : INT
    | FLOAT
    | CHAR
    | BOOL
    | STRING
    ;

/* ================= declarations ================= */

/* global variables and class fields: no constructor-call initializer */
var_decl
    : type decl_items
    ;

decl_items
    : decl_item
    | decl_items ',' decl_item
    ;

decl_item
    : ID
    | ID '=' expr
    ;

/* local variables: may also construct objects, e.g. Point p(1, 2); */
local_var_decl
    : type local_decl_items
    ;

local_decl_items
    : local_decl_item
    | local_decl_items ',' local_decl_item
    ;

local_decl_item
    : decl_item
    | ID '(' args ')'
    ;

const_decl
    : CONST type const_items
    ;

const_items
    : const_item
    | const_items ',' const_item
    ;

const_item
    : ID '=' expr
    ;

/* ================= functions ================= */

func_decl
    : type ID '(' params ')' block
    | VOID ID '(' params ')' block
    ;

params
    : %empty
    | param_list
    ;

param_list
    : param
    | param_list ',' param
    ;

param
    : type ID
    ;

/* ================= classes ================= */

class_decl
    : CLASS ID '{' members '}' ';'
    ;

members
    : %empty
    | members member
    ;

member
    : PUBLIC ':'
    | PRIVATE ':'
    | var_decl ';'                          /* field */
    | const_decl ';'                        /* constant field */
    | func_decl                             /* method */
    | ID '(' params ')' block               /* constructor */
    ;

/* ================= statements ================= */

block
    : '{' stmts '}'
    ;

stmts
    : %empty
    | stmts stmt
    ;

stmt
    : local_var_decl ';'
    | const_decl ';'
    | simple_stmt ';'
    | if_stmt
    | WHILE '(' expr ')' block
    | REPEAT block UNTIL '(' expr ')' ';'
    | FOR '(' for_init ';' opt_expr ';' for_update ')' block
    | SWITCH '(' expr ')' '{' cases '}'
    | BREAK ';'
    | CONTINUE ';'
    | RETURN ';'
    | RETURN expr ';'
    | PRINT '(' expr ')' ';'
    | block
    ;

/* statements that are also allowed in for-loop headers */
simple_stmt
    : lvalue '=' expr
    | lvalue PLUS_ASSIGN expr
    | lvalue MINUS_ASSIGN expr
    | lvalue MUL_ASSIGN expr
    | lvalue DIV_ASSIGN expr
    | lvalue INC
    | lvalue DEC
    | call
    ;

if_stmt
    : IF '(' expr ')' block
    | IF '(' expr ')' block ELSE block
    | IF '(' expr ')' block ELSE if_stmt
    ;

for_init
    : %empty
    | local_var_decl
    | simple_stmt
    ;

for_update
    : %empty
    | simple_stmt
    ;

opt_expr
    : %empty
    | expr
    ;

cases
    : %empty
    | cases case_clause
    ;

case_clause
    : CASE case_label ':' stmts
    | DEFAULT ':' stmts
    ;

case_label
    : INT_LIT
    | '-' INT_LIT
    | CHAR_LIT
    ;

/* ================= expressions ================= */

lvalue
    : ID
    | lvalue '.' ID                         /* member access: p.x, a.b.c */
    ;

call
    : ID '(' args ')'                       /* function call */
    | lvalue '.' ID '(' args ')'            /* method call: p.move(1, 2) */
    ;

args
    : %empty
    | arg_list
    ;

arg_list
    : expr
    | arg_list ',' expr
    ;

expr
    : expr OR expr
    | expr AND expr
    | expr EQ expr
    | expr NE expr
    | expr '<' expr
    | expr '>' expr
    | expr LE expr
    | expr GE expr
    | expr '+' expr
    | expr '-' expr
    | expr '*' expr
    | expr '/' expr
    | expr '%' expr
    | '-' expr %prec UMINUS
    | '!' expr
    | '(' expr ')'
    | literal
    | lvalue
    | call
    ;

literal
    : INT_LIT
    | FLOAT_LIT
    | CHAR_LIT
    | STRING_LIT
    | TRUE
    | FALSE
    ;

%%

void yyerror(const char* msg) {
    if (yytext && yytext[0] != '\0')
        fprintf(stderr, "Syntax error at line %d near '%s'\n", yylineno, yytext);
    else
        fprintf(stderr, "Syntax error at line %d: unexpected end of file\n", yylineno);
}

/* Name of a token code, used by the -t token dump in main.cpp. */
const char* token_name(int tok) {
    return yytname[YYTRANSLATE(tok)];
}
