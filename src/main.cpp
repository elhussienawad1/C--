/*
 * C-- (C Minus Minus) compiler driver
 * CMPN403 Languages and Compilers - Phase I
 *
 * Usage:
 *   ./compiler file.cmm       parse the file and report the result
 *   ./compiler -t file.cmm    also print the token stream before parsing
 */
#include <cstdio>
#include <cstring>
#include "parser.tab.h"

extern FILE* yyin;
extern int   yylineno;
extern char* yytext;
extern int   lex_errors;
extern void  yyrestart(FILE*);
int          yylex(void);
const char*  token_name(int tok);

static void dump_tokens(FILE* f) {
    printf("%-6s %-16s %s\n", "LINE", "TOKEN", "LEXEME");
    int tok;
    while ((tok = yylex()) != 0)
        printf("%-6d %-16s %s\n", yylineno, token_name(tok), yytext);
    printf("\n");

    /* rewind so the parser starts from the beginning */
    rewind(f);
    yyrestart(f);
    yylineno   = 1;
    lex_errors = 0;
}

int main(int argc, char** argv) {
    bool        show_tokens = false;
    const char* path        = nullptr;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-t") == 0) show_tokens = true;
        else                            path = argv[i];
    }
    if (!path) {
        fprintf(stderr, "Usage: %s [-t] <file.cmm>\n", argv[0]);
        return 2;
    }

    FILE* f = fopen(path, "r");
    if (!f) {
        perror(path);
        return 2;
    }
    yyin = f;

    if (show_tokens) dump_tokens(f);

    int result = yyparse();
    fclose(f);

    if (result == 0 && lex_errors == 0) {
        printf("Parse successful\n");
        return 0;
    }
    printf("Parse failed\n");
    return 1;
}
