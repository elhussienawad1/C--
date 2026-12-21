/*
 * C-- (C Minus Minus) compiler driver
 * CMPN403 Languages and Compilers - Phase II
 *
 * Usage:
 *   ./compiler [options] file.cmm
 *
 * Options:
 *   -t          print the token stream before parsing
 *   -o <dir>    also write quads.txt, symbols.txt and errors.txt into <dir>
 *               (plus quads.tsv and symbols.tsv, tab-separated, for the GUI)
 *
 * Output (stdout): syntax errors, semantic errors and warnings, the
 * quadruples and the symbol table. Exit code 0 when there are no errors
 * (warnings allowed), 1 otherwise.
 */
#include <cstdio>
#include <cstring>
#include <string>
#include "ast.h"
#include "parser.tab.h"
#include "semantic.h"
#include "symtab.h"

extern FILE* yyin;
extern int   yylineno;
extern char* yytext;
extern int   lex_errors;
extern int   syntax_errors;
extern Node* program_root;
extern void  yyrestart(FILE*);
int          yylex(void);
const char*  token_name(int tok);

static void dump_tokens(FILE* f) {
    printf("==================== TOKENS ====================\n");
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

static void banner(FILE* out, const char* title) {
    fprintf(out, "==================== %s ====================\n", title);
}

int main(int argc, char** argv) {
    bool        show_tokens = false;
    const char* path        = nullptr;
    const char* outdir      = nullptr;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-t") == 0) show_tokens = true;
        else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) outdir = argv[++i];
        else path = argv[i];
    }
    if (!path) {
        fprintf(stderr, "Usage: %s [-t] [-o dir] <file.cmm>\n", argv[0]);
        return 2;
    }

    FILE* f = fopen(path, "r");
    if (!f) {
        perror(path);
        return 2;
    }
    yyin = f;

    if (show_tokens) dump_tokens(f);

    /* ---------- lexical + syntax analysis ---------- */
    fflush(stdout);
    banner(stderr, "SYNTAX ANALYSIS");
    int result = yyparse();
    fclose(f);
    int front_errors = lex_errors + syntax_errors + (result != 0 && syntax_errors == 0 ? 1 : 0);
    if (front_errors) {
        fprintf(stderr, "%d lexical/syntax error(s); semantic analysis and code generation skipped\n",
                front_errors);
        printf("Compilation failed\n");
        return 1;
    }
    fprintf(stderr, "No syntax errors\n\n");

    /* ---------- semantic analysis + quadruples ---------- */
    SymbolTable st;
    Analyzer    an(st);
    an.run(program_root);

    banner(stderr, "SEMANTIC ANALYSIS");
    an.printDiagnostics(stderr);
    fprintf(stderr, "%d semantic error(s), %d warning(s)\n\n", an.errorCount(), an.warningCount());
    fflush(stderr);

    banner(stdout, "QUADRUPLES");
    if (an.errorCount() == 0) an.printQuads(stdout);
    else printf("(not generated: the program has semantic errors)\n");
    printf("\n");

    banner(stdout, "SYMBOL TABLE");
    st.print(stdout);
    printf("\n");

    if (outdir) {
        std::string d = outdir;
        if (FILE* q = fopen((d + "/quads.txt").c_str(), "w")) {
            if (an.errorCount() == 0) an.printQuads(q);
            fclose(q);
        }
        if (FILE* s = fopen((d + "/symbols.txt").c_str(), "w")) { st.print(s); fclose(s); }
        if (FILE* e = fopen((d + "/errors.txt").c_str(), "w"))  { an.printDiagnostics(e); fclose(e); }
        /* tab-separated copies, read by the GUI (gui/cmm_gui.py) */
        if (FILE* q = fopen((d + "/quads.tsv").c_str(), "w")) {
            if (an.errorCount() == 0) an.printQuads(q, true);
            fclose(q);
        }
        if (FILE* s = fopen((d + "/symbols.tsv").c_str(), "w")) { st.print(s, true); fclose(s); }
    }

    if (an.errorCount() == 0) {
        printf("Compilation successful\n");
        return 0;
    }
    printf("Compilation failed\n");
    return 1;
}
