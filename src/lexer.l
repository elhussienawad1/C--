%{
/*
 * C-- (C Minus Minus) lexical analyzer
 *
 * Phase II: every token also records its line in yylloc so the parser can
 * attach exact line numbers to tree nodes (used in semantic error messages).
 */
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include "parser.tab.h"

#define YY_USER_ACTION  yylloc.first_line = yylloc.last_line = yylineno;

int lex_errors = 0;
static int comment_start_line = 0;

static void lex_error(const char* msg, const char* text) {
    fprintf(stderr, "Lexical error at line %d: %s '%s'\n", yylineno, msg, text);
    lex_errors++;
}

static std::string unescape(const char* s, size_t len) {
    std::string out;
    for (size_t i = 0; i < len; i++) {
        if (s[i] == '\\' && i + 1 < len) {
            switch (s[++i]) {
                case 'n':  out += '\n'; break;
                case 't':  out += '\t'; break;
                case 'r':  out += '\r'; break;
                case '0':  out += '\0'; break;
                case '\\': out += '\\'; break;
                case '\'': out += '\''; break;
                case '"':  out += '"';  break;
                default:   out += s[i]; break;
            }
        } else {
            out += s[i];
        }
    }
    return out;
}
%}

%option noyywrap nounput noinput yylineno

%x COMMENT

DIGIT    [0-9]
LETTER   [A-Za-z_]
ID       {LETTER}({LETTER}|{DIGIT})*
ESC      \\[ntr0\\'"]

%%

  /* ---------- whitespace and comments ---------- */
[ \t\r\n]+              { /* skip */ }
"//"[^\n]*              { /* single-line comment */ }
"/*"                    { comment_start_line = yylineno; BEGIN(COMMENT); }
<COMMENT>"*/"           { BEGIN(INITIAL); }
<COMMENT>[^*\n]+        { }
<COMMENT>"*"            { }
<COMMENT>\n             { }
<COMMENT><<EOF>>        {
                          fprintf(stderr, "Lexical error at line %d: unterminated block comment\n",
                                  comment_start_line);
                          lex_errors++;
                          BEGIN(INITIAL);
                          return 0;
                        }

  /* ---------- keywords: types ---------- */
"int"                   { return INT; }
"float"                 { return FLOAT; }
"char"                  { return CHAR; }
"bool"                  { return BOOL; }
"string"                { return STRING; }
"void"                  { return VOID; }
"const"                 { return CONST; }

  /* ---------- keywords: control flow ---------- */
"if"                    { return IF; }
"else"                  { return ELSE; }
"while"                 { return WHILE; }
"repeat"                { return REPEAT; }
"until"                 { return UNTIL; }
"for"                   { return FOR; }
"switch"                { return SWITCH; }
"case"                  { return CASE; }
"default"               { return DEFAULT; }
"break"                 { return BREAK; }
"continue"              { return CONTINUE; }
"return"                { return RETURN; }

  /* ---------- keywords: classes ---------- */
"class"                 { return CLASS; }
"public"                { return PUBLIC; }
"private"               { return PRIVATE; }

  /* ---------- keywords: misc ---------- */
"print"                 { return PRINT; }
"true"                  { return TRUE; }
"false"                 { return FALSE; }

  /* ---------- multi-character operators ---------- */
"=="                    { return EQ; }
"!="                    { return NE; }
"<="                    { return LE; }
">="                    { return GE; }
"&&"                    { return AND; }
"||"                    { return OR; }
"+="                    { return PLUS_ASSIGN; }
"-="                    { return MINUS_ASSIGN; }
"*="                    { return MUL_ASSIGN; }
"/="                    { return DIV_ASSIGN; }
"++"                    { return INC; }
"--"                    { return DEC; }

  /* ---------- single-character operators and punctuation ---------- */
[-+*/%<>=!(){};,:.]     { return yytext[0]; }

  /* ---------- literals ---------- */
{DIGIT}+"."{DIGIT}+     { yylval.fval = atof(yytext); return FLOAT_LIT; }
{DIGIT}+                { yylval.ival = atoi(yytext); return INT_LIT; }
{DIGIT}+{LETTER}({LETTER}|{DIGIT})* {
                          lex_error("invalid identifier (starts with a digit)", yytext);
                        }

\'([^'\\\n]|{ESC})\'    {
                          std::string v = unescape(yytext + 1, yyleng - 2);
                          yylval.cval = v[0];
                          return CHAR_LIT;
                        }
\'[^'\n]*\'?            { lex_error("invalid character literal", yytext); }

\"([^"\\\n]|\\.)*\"     {
                          std::string v = unescape(yytext + 1, yyleng - 2);
                          yylval.sval = strdup(v.c_str());
                          return STRING_LIT;
                        }
\"([^"\\\n]|\\.)*       { lex_error("unterminated string literal", yytext); }

  /* ---------- identifiers (after keywords so keywords win) ---------- */
{ID}                    { yylval.sval = strdup(yytext); return ID; }

  /* ---------- anything else ---------- */
.                       { lex_error("illegal character", yytext); }

%%
