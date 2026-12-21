/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "src/parser.y"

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

#line 101 "build/parser.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_INT = 3,                        /* INT  */
  YYSYMBOL_FLOAT = 4,                      /* FLOAT  */
  YYSYMBOL_CHAR = 5,                       /* CHAR  */
  YYSYMBOL_BOOL = 6,                       /* BOOL  */
  YYSYMBOL_STRING = 7,                     /* STRING  */
  YYSYMBOL_VOID = 8,                       /* VOID  */
  YYSYMBOL_CONST = 9,                      /* CONST  */
  YYSYMBOL_IF = 10,                        /* IF  */
  YYSYMBOL_ELSE = 11,                      /* ELSE  */
  YYSYMBOL_WHILE = 12,                     /* WHILE  */
  YYSYMBOL_REPEAT = 13,                    /* REPEAT  */
  YYSYMBOL_UNTIL = 14,                     /* UNTIL  */
  YYSYMBOL_FOR = 15,                       /* FOR  */
  YYSYMBOL_SWITCH = 16,                    /* SWITCH  */
  YYSYMBOL_CASE = 17,                      /* CASE  */
  YYSYMBOL_DEFAULT = 18,                   /* DEFAULT  */
  YYSYMBOL_BREAK = 19,                     /* BREAK  */
  YYSYMBOL_CONTINUE = 20,                  /* CONTINUE  */
  YYSYMBOL_RETURN = 21,                    /* RETURN  */
  YYSYMBOL_CLASS = 22,                     /* CLASS  */
  YYSYMBOL_PUBLIC = 23,                    /* PUBLIC  */
  YYSYMBOL_PRIVATE = 24,                   /* PRIVATE  */
  YYSYMBOL_PRINT = 25,                     /* PRINT  */
  YYSYMBOL_TRUE = 26,                      /* TRUE  */
  YYSYMBOL_FALSE = 27,                     /* FALSE  */
  YYSYMBOL_EQ = 28,                        /* EQ  */
  YYSYMBOL_NE = 29,                        /* NE  */
  YYSYMBOL_LE = 30,                        /* LE  */
  YYSYMBOL_GE = 31,                        /* GE  */
  YYSYMBOL_AND = 32,                       /* AND  */
  YYSYMBOL_OR = 33,                        /* OR  */
  YYSYMBOL_PLUS_ASSIGN = 34,               /* PLUS_ASSIGN  */
  YYSYMBOL_MINUS_ASSIGN = 35,              /* MINUS_ASSIGN  */
  YYSYMBOL_MUL_ASSIGN = 36,                /* MUL_ASSIGN  */
  YYSYMBOL_DIV_ASSIGN = 37,                /* DIV_ASSIGN  */
  YYSYMBOL_INC = 38,                       /* INC  */
  YYSYMBOL_DEC = 39,                       /* DEC  */
  YYSYMBOL_ID = 40,                        /* ID  */
  YYSYMBOL_STRING_LIT = 41,                /* STRING_LIT  */
  YYSYMBOL_INT_LIT = 42,                   /* INT_LIT  */
  YYSYMBOL_FLOAT_LIT = 43,                 /* FLOAT_LIT  */
  YYSYMBOL_CHAR_LIT = 44,                  /* CHAR_LIT  */
  YYSYMBOL_45_ = 45,                       /* '<'  */
  YYSYMBOL_46_ = 46,                       /* '>'  */
  YYSYMBOL_47_ = 47,                       /* '+'  */
  YYSYMBOL_48_ = 48,                       /* '-'  */
  YYSYMBOL_49_ = 49,                       /* '*'  */
  YYSYMBOL_50_ = 50,                       /* '/'  */
  YYSYMBOL_51_ = 51,                       /* '%'  */
  YYSYMBOL_UMINUS = 52,                    /* UMINUS  */
  YYSYMBOL_53_ = 53,                       /* '!'  */
  YYSYMBOL_54_ = 54,                       /* ';'  */
  YYSYMBOL_55_ = 55,                       /* '}'  */
  YYSYMBOL_56_ = 56,                       /* ','  */
  YYSYMBOL_57_ = 57,                       /* '='  */
  YYSYMBOL_58_ = 58,                       /* '('  */
  YYSYMBOL_59_ = 59,                       /* ')'  */
  YYSYMBOL_60_ = 60,                       /* '{'  */
  YYSYMBOL_61_ = 61,                       /* ':'  */
  YYSYMBOL_62_ = 62,                       /* '.'  */
  YYSYMBOL_YYACCEPT = 63,                  /* $accept  */
  YYSYMBOL_program = 64,                   /* program  */
  YYSYMBOL_top_decls = 65,                 /* top_decls  */
  YYSYMBOL_top_decl = 66,                  /* top_decl  */
  YYSYMBOL_type = 67,                      /* type  */
  YYSYMBOL_prim_type = 68,                 /* prim_type  */
  YYSYMBOL_var_decl = 69,                  /* var_decl  */
  YYSYMBOL_decl_items = 70,                /* decl_items  */
  YYSYMBOL_decl_item = 71,                 /* decl_item  */
  YYSYMBOL_local_var_decl = 72,            /* local_var_decl  */
  YYSYMBOL_local_decl_items = 73,          /* local_decl_items  */
  YYSYMBOL_local_decl_item = 74,           /* local_decl_item  */
  YYSYMBOL_const_decl = 75,                /* const_decl  */
  YYSYMBOL_const_items = 76,               /* const_items  */
  YYSYMBOL_const_item = 77,                /* const_item  */
  YYSYMBOL_func_decl = 78,                 /* func_decl  */
  YYSYMBOL_params = 79,                    /* params  */
  YYSYMBOL_param_list = 80,                /* param_list  */
  YYSYMBOL_param = 81,                     /* param  */
  YYSYMBOL_class_decl = 82,                /* class_decl  */
  YYSYMBOL_members = 83,                   /* members  */
  YYSYMBOL_member = 84,                    /* member  */
  YYSYMBOL_block = 85,                     /* block  */
  YYSYMBOL_stmts = 86,                     /* stmts  */
  YYSYMBOL_stmt = 87,                      /* stmt  */
  YYSYMBOL_simple_stmt = 88,               /* simple_stmt  */
  YYSYMBOL_if_stmt = 89,                   /* if_stmt  */
  YYSYMBOL_for_init = 90,                  /* for_init  */
  YYSYMBOL_for_update = 91,                /* for_update  */
  YYSYMBOL_opt_expr = 92,                  /* opt_expr  */
  YYSYMBOL_cases = 93,                     /* cases  */
  YYSYMBOL_case_clause = 94,               /* case_clause  */
  YYSYMBOL_case_label = 95,                /* case_label  */
  YYSYMBOL_lvalue = 96,                    /* lvalue  */
  YYSYMBOL_call = 97,                      /* call  */
  YYSYMBOL_args = 98,                      /* args  */
  YYSYMBOL_arg_list = 99,                  /* arg_list  */
  YYSYMBOL_expr = 100,                     /* expr  */
  YYSYMBOL_literal = 101                   /* literal  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if 1

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   514

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  63
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  39
/* YYNRULES -- Number of rules.  */
#define YYNRULES  124
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  237

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   300


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    53,     2,     2,     2,    51,     2,     2,
      58,    59,    49,    47,    56,    48,    62,    50,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    61,    54,
      45,    57,    46,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    60,     2,    55,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      52
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    86,    86,    90,    91,    95,    96,    97,    98,    99,
     100,   106,   107,   111,   112,   113,   114,   115,   122,   129,
     130,   134,   135,   140,   147,   148,   152,   153,   160,   167,
     168,   172,   178,   182,   189,   190,   194,   195,   199,   205,
     209,   210,   214,   215,   216,   217,   218,   219,   224,   230,
     234,   235,   239,   240,   241,   242,   243,   244,   246,   248,
     250,   251,   252,   253,   254,   255,   256,   261,   262,   263,
     264,   265,   266,   267,   268,   272,   273,   274,   278,   279,
     280,   284,   285,   289,   290,   294,   295,   299,   300,   304,
     305,   306,   312,   313,   317,   318,   325,   326,   330,   331,
     335,   336,   337,   338,   339,   340,   341,   342,   343,   344,
     345,   346,   347,   348,   349,   350,   351,   352,   353,   357,
     358,   359,   360,   361,   362
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "INT", "FLOAT", "CHAR",
  "BOOL", "STRING", "VOID", "CONST", "IF", "ELSE", "WHILE", "REPEAT",
  "UNTIL", "FOR", "SWITCH", "CASE", "DEFAULT", "BREAK", "CONTINUE",
  "RETURN", "CLASS", "PUBLIC", "PRIVATE", "PRINT", "TRUE", "FALSE", "EQ",
  "NE", "LE", "GE", "AND", "OR", "PLUS_ASSIGN", "MINUS_ASSIGN",
  "MUL_ASSIGN", "DIV_ASSIGN", "INC", "DEC", "ID", "STRING_LIT", "INT_LIT",
  "FLOAT_LIT", "CHAR_LIT", "'<'", "'>'", "'+'", "'-'", "'*'", "'/'", "'%'",
  "UMINUS", "'!'", "';'", "'}'", "','", "'='", "'('", "')'", "'{'", "':'",
  "'.'", "$accept", "program", "top_decls", "top_decl", "type",
  "prim_type", "var_decl", "decl_items", "decl_item", "local_var_decl",
  "local_decl_items", "local_decl_item", "const_decl", "const_items",
  "const_item", "func_decl", "params", "param_list", "param", "class_decl",
  "members", "member", "block", "stmts", "stmt", "simple_stmt", "if_stmt",
  "for_init", "for_update", "opt_expr", "cases", "case_clause",
  "case_label", "lvalue", "call", "args", "arg_list", "expr", "literal", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-218)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-89)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -218,     7,    78,  -218,   -42,  -218,  -218,  -218,  -218,  -218,
     -17,    67,     6,  -218,  -218,    22,  -218,   -16,   -13,  -218,
    -218,  -218,  -218,     9,    25,    15,    38,    35,  -218,  -218,
    -218,    67,    20,    41,  -218,  -218,   259,    67,    59,    64,
      46,    50,  -218,   259,    25,    21,  -218,  -218,    51,  -218,
    -218,  -218,  -218,   259,   259,   259,    48,  -218,   425,  -218,
      49,    54,  -218,  -218,    56,    67,   425,  -218,    63,    58,
      61,    68,    71,    73,    74,  -218,  -218,   259,  -218,  -218,
     290,    95,   259,   259,   259,   259,   259,   259,   259,   259,
     259,   259,   259,   259,   259,    56,  -218,  -218,  -218,  -218,
    -218,  -218,    67,  -218,  -218,  -218,    77,    85,   425,  -218,
      84,   193,   193,   463,   463,   456,   432,   463,   463,    39,
      39,  -218,  -218,  -218,  -218,   249,    87,  -218,   259,   259,
      93,    90,    91,    56,    92,    94,    97,    99,   240,    96,
     -25,  -218,   115,   103,   104,  -218,  -218,   105,  -218,   380,
    -218,    56,   425,   102,  -218,   259,   259,   148,   127,   259,
    -218,  -218,  -218,   398,   259,    44,  -218,   107,  -218,  -218,
    -218,  -218,   259,   259,   259,   259,  -218,  -218,   259,  -218,
    -218,   297,   322,   118,  -218,  -218,   125,   329,  -218,   354,
     259,   115,   425,   425,   425,   425,   425,    56,    56,   259,
     259,   128,   133,   130,  -218,   180,  -218,   361,   139,   425,
    -218,  -218,  -218,     0,   145,   162,    14,  -218,  -218,  -218,
    -218,   154,    -8,   153,  -218,  -218,    56,  -218,  -218,   173,
     156,  -218,  -218,  -218,  -218,   165,   191
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       3,     0,     0,     1,     0,    13,    14,    15,    16,    17,
       0,     0,     0,    12,     4,     0,    11,     0,     0,     7,
       8,     9,    10,     0,     0,     0,    21,    18,    19,     5,
       6,    34,     0,    28,    29,    40,     0,    34,     0,     0,
       0,    35,    36,     0,     0,     0,   123,   124,    92,   122,
     119,   120,   121,     0,     0,     0,   117,   118,    22,   116,
       0,    21,    20,    38,     0,     0,    31,    30,     0,     0,
       0,    12,     0,     0,     0,    46,    41,    96,   113,   114,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    50,    33,    37,    48,
      42,    43,    34,    39,    44,    45,     0,    97,    98,   115,
      93,   102,   103,   106,   107,   101,   100,   104,   105,   108,
     109,   110,   111,   112,    32,     0,     0,    94,     0,    96,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      92,    49,     0,     0,     0,    65,    51,     0,    55,     0,
      74,     0,    99,     0,    66,     0,     0,     0,    78,     0,
      60,    61,    62,     0,     0,    21,    26,    23,    24,    52,
      53,    54,     0,     0,     0,     0,    72,    73,     0,    47,
      95,     0,     0,     0,    79,    80,     0,     0,    63,     0,
      96,     0,    68,    69,    70,    71,    67,     0,     0,     0,
      83,     0,     0,     0,    25,    75,    56,     0,     0,    84,
      85,    64,    27,     0,     0,    81,     0,    76,    77,    57,
      82,     0,     0,     0,    59,    86,     0,    89,    91,     0,
       0,    50,    58,    90,    50,     0,     0
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -218,  -218,  -218,  -218,    -2,  -218,   174,  -218,     1,    60,
    -218,    36,    19,  -218,   182,   183,   -34,  -218,   164,  -218,
    -218,  -218,   -53,  -217,  -218,  -152,    17,  -218,  -218,  -218,
    -218,  -218,  -218,  -123,  -121,  -124,  -218,   -35,  -218
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     1,     2,    14,    39,    16,    17,    27,   166,   143,
     167,   168,   144,    33,    34,    19,    40,    41,    42,    20,
      45,    76,   145,   125,   146,   147,   148,   186,   221,   208,
     216,   225,   230,    56,    57,   106,   107,   108,    59
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      15,    58,   149,    60,   150,   153,   185,     3,    66,    24,
     131,    97,    21,    22,   235,   -12,    28,   236,    78,    79,
      80,    18,    68,    23,     5,     6,     7,     8,     9,    10,
      11,   222,   223,    77,   227,   149,   228,   150,    29,    62,
     229,    30,   124,    15,    69,    70,    25,   111,   112,   113,
     114,   115,   116,   117,   118,   119,   120,   121,   122,   123,
      96,    71,    26,   220,    74,    32,   203,    31,   126,   224,
       5,     6,     7,     8,     9,    35,    72,    43,    -2,     4,
     157,     5,     6,     7,     8,     9,    10,    11,    92,    93,
      94,    38,   149,   152,   150,    36,    37,    44,   179,    61,
      12,    36,   190,   163,    63,    64,    65,    13,    95,    77,
      81,    36,   149,   149,   150,   150,    96,    99,    13,   100,
     181,   182,   101,   142,   187,   103,   102,   104,   105,   189,
       5,     6,     7,     8,     9,   110,   127,   192,   193,   194,
     195,   128,   129,   196,   205,   206,   151,   154,   155,   156,
     158,   160,   159,   161,   164,   165,   142,   169,   170,   171,
     217,   180,   183,   191,   207,   209,   130,   140,     5,     6,
       7,     8,     9,   232,    11,   131,   199,   132,   133,   200,
     134,   135,   -88,   -88,   136,   137,   138,   211,   210,   212,
     139,   213,   130,   215,     5,     6,     7,     8,     9,   219,
      11,   131,    48,   132,   133,   140,   134,   135,   -87,   -87,
     136,   137,   138,   226,   231,   233,   139,   234,   184,    73,
     -88,   -89,   -89,    84,    85,    96,    67,   204,    75,    98,
     218,   140,     0,   142,   142,     0,     0,     0,    88,    89,
      90,    91,    92,    93,    94,     0,   -87,     0,     0,     0,
     130,    96,     5,     6,     7,     8,     9,     0,    11,   131,
       0,   132,   133,     0,   134,   135,    46,    47,   136,   137,
     138,     0,     0,     0,   139,     0,     0,     0,     0,     0,
      48,    49,    50,    51,    52,    46,    47,     0,    53,   140,
       0,     0,     0,    54,   162,     0,     0,     0,    55,    48,
      49,    50,    51,    52,   141,     0,     0,    53,     0,    96,
       0,     0,    54,     0,     0,     0,     0,    55,    82,    83,
      84,    85,    86,    87,     0,    82,    83,    84,    85,    86,
      87,     0,     0,     0,     0,    88,    89,    90,    91,    92,
      93,    94,    88,    89,    90,    91,    92,    93,    94,   109,
      82,    83,    84,    85,    86,    87,   197,    82,    83,    84,
      85,    86,    87,     0,     0,     0,     0,    88,    89,    90,
      91,    92,    93,    94,    88,    89,    90,    91,    92,    93,
      94,   198,    82,    83,    84,    85,    86,    87,   201,    82,
      83,    84,    85,    86,    87,     0,     0,     0,     0,    88,
      89,    90,    91,    92,    93,    94,    88,    89,    90,    91,
      92,    93,    94,   202,   172,   173,   174,   175,   176,   177,
     214,     0,     0,     0,     0,     0,    82,    83,    84,    85,
      86,    87,     0,     0,     0,     0,     0,   178,     0,     0,
       0,     0,    81,    88,    89,    90,    91,    92,    93,    94,
       0,     0,   188,    82,    83,    84,    85,    86,    87,     0,
      82,    83,    84,    85,    86,     0,     0,     0,     0,     0,
      88,    89,    90,    91,    92,    93,    94,    88,    89,    90,
      91,    92,    93,    94,    82,    83,    84,    85,     0,     0,
       0,     0,     0,   -89,   -89,     0,     0,     0,     0,     0,
       0,    88,    89,    90,    91,    92,    93,    94,   -89,   -89,
      90,    91,    92,    93,    94
};

static const yytype_int16 yycheck[] =
{
       2,    36,   125,    37,   125,   129,   158,     0,    43,    11,
      10,    64,    54,    55,   231,    40,    15,   234,    53,    54,
      55,     2,     1,    40,     3,     4,     5,     6,     7,     8,
       9,    17,    18,    58,    42,   158,    44,   158,    54,    38,
      48,    54,    95,    45,    23,    24,    40,    82,    83,    84,
      85,    86,    87,    88,    89,    90,    91,    92,    93,    94,
      60,    40,    40,   215,    45,    40,   190,    58,   102,    55,
       3,     4,     5,     6,     7,    60,    55,    57,     0,     1,
     133,     3,     4,     5,     6,     7,     8,     9,    49,    50,
      51,    56,   215,   128,   215,    57,    58,    56,   151,    40,
      22,    57,    58,   138,    40,    59,    56,    40,    59,    58,
      62,    57,   235,   236,   235,   236,    60,    54,    40,    61,
     155,   156,    61,   125,   159,    54,    58,    54,    54,   164,
       3,     4,     5,     6,     7,    40,    59,   172,   173,   174,
     175,    56,    58,   178,   197,   198,    59,    54,    58,    58,
      58,    54,    58,    54,    58,    40,   158,    54,    54,    54,
     213,    59,    14,    56,   199,   200,     1,    40,     3,     4,
       5,     6,     7,   226,     9,    10,    58,    12,    13,    54,
      15,    16,    17,    18,    19,    20,    21,    54,    60,    59,
      25,    11,     1,    54,     3,     4,     5,     6,     7,    54,
       9,    10,    40,    12,    13,    40,    15,    16,    17,    18,
      19,    20,    21,    59,    61,    42,    25,    61,   158,    45,
      55,    28,    29,    30,    31,    60,    44,   191,    45,    65,
     213,    40,    -1,   235,   236,    -1,    -1,    -1,    45,    46,
      47,    48,    49,    50,    51,    -1,    55,    -1,    -1,    -1,
       1,    60,     3,     4,     5,     6,     7,    -1,     9,    10,
      -1,    12,    13,    -1,    15,    16,    26,    27,    19,    20,
      21,    -1,    -1,    -1,    25,    -1,    -1,    -1,    -1,    -1,
      40,    41,    42,    43,    44,    26,    27,    -1,    48,    40,
      -1,    -1,    -1,    53,    54,    -1,    -1,    -1,    58,    40,
      41,    42,    43,    44,    55,    -1,    -1,    48,    -1,    60,
      -1,    -1,    53,    -1,    -1,    -1,    -1,    58,    28,    29,
      30,    31,    32,    33,    -1,    28,    29,    30,    31,    32,
      33,    -1,    -1,    -1,    -1,    45,    46,    47,    48,    49,
      50,    51,    45,    46,    47,    48,    49,    50,    51,    59,
      28,    29,    30,    31,    32,    33,    59,    28,    29,    30,
      31,    32,    33,    -1,    -1,    -1,    -1,    45,    46,    47,
      48,    49,    50,    51,    45,    46,    47,    48,    49,    50,
      51,    59,    28,    29,    30,    31,    32,    33,    59,    28,
      29,    30,    31,    32,    33,    -1,    -1,    -1,    -1,    45,
      46,    47,    48,    49,    50,    51,    45,    46,    47,    48,
      49,    50,    51,    59,    34,    35,    36,    37,    38,    39,
      59,    -1,    -1,    -1,    -1,    -1,    28,    29,    30,    31,
      32,    33,    -1,    -1,    -1,    -1,    -1,    57,    -1,    -1,
      -1,    -1,    62,    45,    46,    47,    48,    49,    50,    51,
      -1,    -1,    54,    28,    29,    30,    31,    32,    33,    -1,
      28,    29,    30,    31,    32,    -1,    -1,    -1,    -1,    -1,
      45,    46,    47,    48,    49,    50,    51,    45,    46,    47,
      48,    49,    50,    51,    28,    29,    30,    31,    -1,    -1,
      -1,    -1,    -1,    30,    31,    -1,    -1,    -1,    -1,    -1,
      -1,    45,    46,    47,    48,    49,    50,    51,    45,    46,
      47,    48,    49,    50,    51
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    64,    65,     0,     1,     3,     4,     5,     6,     7,
       8,     9,    22,    40,    66,    67,    68,    69,    75,    78,
      82,    54,    55,    40,    67,    40,    40,    70,    71,    54,
      54,    58,    40,    76,    77,    60,    57,    58,    56,    67,
      79,    80,    81,    57,    56,    83,    26,    27,    40,    41,
      42,    43,    44,    48,    53,    58,    96,    97,   100,   101,
      79,    40,    71,    40,    59,    56,   100,    77,     1,    23,
      24,    40,    55,    69,    75,    78,    84,    58,   100,   100,
     100,    62,    28,    29,    30,    31,    32,    33,    45,    46,
      47,    48,    49,    50,    51,    59,    60,    85,    81,    54,
      61,    61,    58,    54,    54,    54,    98,    99,   100,    59,
      40,   100,   100,   100,   100,   100,   100,   100,   100,   100,
     100,   100,   100,   100,    85,    86,    79,    59,    56,    58,
       1,    10,    12,    13,    15,    16,    19,    20,    21,    25,
      40,    55,    67,    72,    75,    85,    87,    88,    89,    96,
      97,    59,   100,    98,    54,    58,    58,    85,    58,    58,
      54,    54,    54,   100,    58,    40,    71,    73,    74,    54,
      54,    54,    34,    35,    36,    37,    38,    39,    57,    85,
      59,   100,   100,    14,    72,    88,    90,   100,    54,   100,
      58,    56,   100,   100,   100,   100,   100,    59,    59,    58,
      54,    59,    59,    98,    74,    85,    85,   100,    92,   100,
      60,    54,    59,    11,    59,    54,    93,    85,    89,    54,
      88,    91,    17,    18,    55,    94,    59,    42,    44,    48,
      95,    61,    85,    42,    61,    86,    86
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    63,    64,    65,    65,    66,    66,    66,    66,    66,
      66,    67,    67,    68,    68,    68,    68,    68,    69,    70,
      70,    71,    71,    72,    73,    73,    74,    74,    75,    76,
      76,    77,    78,    78,    79,    79,    80,    80,    81,    82,
      83,    83,    84,    84,    84,    84,    84,    84,    84,    85,
      86,    86,    87,    87,    87,    87,    87,    87,    87,    87,
      87,    87,    87,    87,    87,    87,    87,    88,    88,    88,
      88,    88,    88,    88,    88,    89,    89,    89,    90,    90,
      90,    91,    91,    92,    92,    93,    93,    94,    94,    95,
      95,    95,    96,    96,    97,    97,    98,    98,    99,    99,
     100,   100,   100,   100,   100,   100,   100,   100,   100,   100,
     100,   100,   100,   100,   100,   100,   100,   100,   100,   101,
     101,   101,   101,   101,   101
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     0,     2,     2,     2,     1,     1,     2,
       2,     1,     1,     1,     1,     1,     1,     1,     2,     1,
       3,     1,     3,     2,     1,     3,     1,     4,     3,     1,
       3,     3,     6,     6,     0,     1,     1,     3,     2,     6,
       0,     2,     2,     2,     2,     2,     1,     5,     2,     3,
       0,     2,     2,     2,     2,     1,     5,     7,     9,     7,
       2,     2,     2,     3,     5,     1,     2,     3,     3,     3,
       3,     3,     2,     2,     1,     5,     7,     7,     0,     1,
       1,     0,     1,     0,     1,     0,     2,     4,     3,     1,
       2,     1,     1,     3,     4,     6,     0,     1,     1,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     2,     2,     3,     1,     1,     1,     1,
       1,     1,     1,     1,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]));
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
  YYLTYPE *yylloc;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  int yyn = yypact[+*yyctx->yyssp];
  if (!yypact_value_is_default (yyn))
    {
      /* Start YYX at -YYN if negative to avoid negative indexes in
         YYCHECK.  In other words, skip the first -YYN actions for
         this state because they are default actions.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;
      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yyx;
      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
        if (yycheck[yyx + yyn] == yyx && yyx != YYSYMBOL_YYerror
            && !yytable_value_is_error (yytable[yyx + yyn]))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = YY_CAST (yysymbol_kind_t, yyx);
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif

#ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYPTRDIFF_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYPTRDIFF_T yyn = 0;
      char const *yyp = yystr;
      for (;;)
        switch (*++yyp)
          {
          case '\'':
          case ',':
            goto do_not_strip_quotes;

          case '\\':
            if (*++yyp != '\\')
              goto do_not_strip_quotes;
            else
              goto append;

          append:
          default:
            if (yyres)
              yyres[yyn] = *yyp;
            yyn++;
            break;

          case '"':
            if (yyres)
              yyres[yyn] = '\0';
            return yyn;
          }
    do_not_strip_quotes: ;
    }

  if (yyres)
    return yystpcpy (yyres, yystr) - yyres;
  else
    return yystrlen (yystr);
}
#endif


static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yytnamerr (YY_NULLPTR, yytname[yyarg[yyi]]);
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yytname[yyarg[yyi++]]);
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      yyerror_range[1] = yylloc;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END
  *++yylsp = yylloc;

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: top_decls  */
#line 86 "src/parser.y"
                                    { program_root = (yyvsp[0].node); }
#line 1793 "build/parser.tab.c"
    break;

  case 3: /* top_decls: %empty  */
#line 90 "src/parser.y"
                                    { (yyval.node) = list_node(NK::Program, 1); }
#line 1799 "build/parser.tab.c"
    break;

  case 4: /* top_decls: top_decls top_decl  */
#line 91 "src/parser.y"
                                    { (yyval.node) = push((yyvsp[-1].node), (yyvsp[0].node)); }
#line 1805 "build/parser.tab.c"
    break;

  case 5: /* top_decl: var_decl ';'  */
#line 95 "src/parser.y"
                                    { (yyval.node) = (yyvsp[-1].node); }
#line 1811 "build/parser.tab.c"
    break;

  case 6: /* top_decl: const_decl ';'  */
#line 96 "src/parser.y"
                                    { (yyval.node) = (yyvsp[-1].node); }
#line 1817 "build/parser.tab.c"
    break;

  case 7: /* top_decl: func_decl  */
#line 97 "src/parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 1823 "build/parser.tab.c"
    break;

  case 8: /* top_decl: class_decl  */
#line 98 "src/parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 1829 "build/parser.tab.c"
    break;

  case 9: /* top_decl: error ';'  */
#line 99 "src/parser.y"
                                    { (yyval.node) = nullptr; yyerrok; }
#line 1835 "build/parser.tab.c"
    break;

  case 10: /* top_decl: error '}'  */
#line 100 "src/parser.y"
                                    { (yyval.node) = nullptr; yyerrok; }
#line 1841 "build/parser.tab.c"
    break;

  case 11: /* type: prim_type  */
#line 106 "src/parser.y"
                                    { (yyval.sval) = (yyvsp[0].sval); }
#line 1847 "build/parser.tab.c"
    break;

  case 12: /* type: ID  */
#line 107 "src/parser.y"
                                    { (yyval.sval) = (yyvsp[0].sval); }
#line 1853 "build/parser.tab.c"
    break;

  case 13: /* prim_type: INT  */
#line 111 "src/parser.y"
                                    { (yyval.sval) = strdup("int"); }
#line 1859 "build/parser.tab.c"
    break;

  case 14: /* prim_type: FLOAT  */
#line 112 "src/parser.y"
                                    { (yyval.sval) = strdup("float"); }
#line 1865 "build/parser.tab.c"
    break;

  case 15: /* prim_type: CHAR  */
#line 113 "src/parser.y"
                                    { (yyval.sval) = strdup("char"); }
#line 1871 "build/parser.tab.c"
    break;

  case 16: /* prim_type: BOOL  */
#line 114 "src/parser.y"
                                    { (yyval.sval) = strdup("bool"); }
#line 1877 "build/parser.tab.c"
    break;

  case 17: /* prim_type: STRING  */
#line 115 "src/parser.y"
                                    { (yyval.sval) = strdup("string"); }
#line 1883 "build/parser.tab.c"
    break;

  case 18: /* var_decl: type decl_items  */
#line 122 "src/parser.y"
                                    {
                                      for (Node* d : (yyvsp[0].node)->list) d->type = (yyvsp[-1].sval);
                                      (yyval.node) = (yyvsp[0].node);
                                    }
#line 1892 "build/parser.tab.c"
    break;

  case 19: /* decl_items: decl_item  */
#line 129 "src/parser.y"
                                    { (yyval.node) = push(list_node(NK::DeclGroup, (yylsp[0]).first_line), (yyvsp[0].node)); }
#line 1898 "build/parser.tab.c"
    break;

  case 20: /* decl_items: decl_items ',' decl_item  */
#line 130 "src/parser.y"
                                    { (yyval.node) = push((yyvsp[-2].node), (yyvsp[0].node)); }
#line 1904 "build/parser.tab.c"
    break;

  case 21: /* decl_item: ID  */
#line 134 "src/parser.y"
                                    { (yyval.node) = mk(NK::VarDecl, (yylsp[0]).first_line); (yyval.node)->name = (yyvsp[0].sval); }
#line 1910 "build/parser.tab.c"
    break;

  case 22: /* decl_item: ID '=' expr  */
#line 135 "src/parser.y"
                                    { (yyval.node) = mk(NK::VarDecl, (yylsp[-2]).first_line, (yyvsp[0].node)); (yyval.node)->name = (yyvsp[-2].sval); }
#line 1916 "build/parser.tab.c"
    break;

  case 23: /* local_var_decl: type local_decl_items  */
#line 140 "src/parser.y"
                                    {
                                      for (Node* d : (yyvsp[0].node)->list) d->type = (yyvsp[-1].sval);
                                      (yyval.node) = (yyvsp[0].node);
                                    }
#line 1925 "build/parser.tab.c"
    break;

  case 24: /* local_decl_items: local_decl_item  */
#line 147 "src/parser.y"
                                    { (yyval.node) = push(list_node(NK::DeclGroup, (yylsp[0]).first_line), (yyvsp[0].node)); }
#line 1931 "build/parser.tab.c"
    break;

  case 25: /* local_decl_items: local_decl_items ',' local_decl_item  */
#line 148 "src/parser.y"
                                           { (yyval.node) = push((yyvsp[-2].node), (yyvsp[0].node)); }
#line 1937 "build/parser.tab.c"
    break;

  case 26: /* local_decl_item: decl_item  */
#line 152 "src/parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 1943 "build/parser.tab.c"
    break;

  case 27: /* local_decl_item: ID '(' args ')'  */
#line 153 "src/parser.y"
                                    {
                                      (yyval.node) = mk(NK::VarDecl, (yylsp[-3]).first_line);
                                      (yyval.node)->name = (yyvsp[-3].sval); (yyval.node)->hasArgs = true; (yyval.node)->list = (yyvsp[-1].node)->list;
                                    }
#line 1952 "build/parser.tab.c"
    break;

  case 28: /* const_decl: CONST type const_items  */
#line 160 "src/parser.y"
                                    {
                                      for (Node* d : (yyvsp[0].node)->list) { d->type = (yyvsp[-1].sval); d->isConst = true; }
                                      (yyval.node) = (yyvsp[0].node);
                                    }
#line 1961 "build/parser.tab.c"
    break;

  case 29: /* const_items: const_item  */
#line 167 "src/parser.y"
                                    { (yyval.node) = push(list_node(NK::DeclGroup, (yylsp[0]).first_line), (yyvsp[0].node)); }
#line 1967 "build/parser.tab.c"
    break;

  case 30: /* const_items: const_items ',' const_item  */
#line 168 "src/parser.y"
                                    { (yyval.node) = push((yyvsp[-2].node), (yyvsp[0].node)); }
#line 1973 "build/parser.tab.c"
    break;

  case 31: /* const_item: ID '=' expr  */
#line 172 "src/parser.y"
                                    { (yyval.node) = mk(NK::VarDecl, (yylsp[-2]).first_line, (yyvsp[0].node)); (yyval.node)->name = (yyvsp[-2].sval); }
#line 1979 "build/parser.tab.c"
    break;

  case 32: /* func_decl: type ID '(' params ')' block  */
#line 178 "src/parser.y"
                                    {
                                      (yyval.node) = mk(NK::Func, (yylsp[-4]).first_line, (yyvsp[0].node));
                                      (yyval.node)->name = (yyvsp[-4].sval); (yyval.node)->type = (yyvsp[-5].sval); (yyval.node)->list = (yyvsp[-2].node)->list;
                                    }
#line 1988 "build/parser.tab.c"
    break;

  case 33: /* func_decl: VOID ID '(' params ')' block  */
#line 182 "src/parser.y"
                                    {
                                      (yyval.node) = mk(NK::Func, (yylsp[-4]).first_line, (yyvsp[0].node));
                                      (yyval.node)->name = (yyvsp[-4].sval); (yyval.node)->type = "void"; (yyval.node)->list = (yyvsp[-2].node)->list;
                                    }
#line 1997 "build/parser.tab.c"
    break;

  case 34: /* params: %empty  */
#line 189 "src/parser.y"
                                    { (yyval.node) = list_node(NK::Block, 0); }
#line 2003 "build/parser.tab.c"
    break;

  case 35: /* params: param_list  */
#line 190 "src/parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 2009 "build/parser.tab.c"
    break;

  case 36: /* param_list: param  */
#line 194 "src/parser.y"
                                    { (yyval.node) = push(list_node(NK::Block, (yylsp[0]).first_line), (yyvsp[0].node)); }
#line 2015 "build/parser.tab.c"
    break;

  case 37: /* param_list: param_list ',' param  */
#line 195 "src/parser.y"
                                    { (yyval.node) = push((yyvsp[-2].node), (yyvsp[0].node)); }
#line 2021 "build/parser.tab.c"
    break;

  case 38: /* param: type ID  */
#line 199 "src/parser.y"
                                    { (yyval.node) = mk(NK::Param, (yylsp[0]).first_line); (yyval.node)->type = (yyvsp[-1].sval); (yyval.node)->name = (yyvsp[0].sval); }
#line 2027 "build/parser.tab.c"
    break;

  case 39: /* class_decl: CLASS ID '{' members '}' ';'  */
#line 205 "src/parser.y"
                                    { (yyval.node) = (yyvsp[-2].node); (yyval.node)->name = (yyvsp[-4].sval); (yyval.node)->line = (yylsp[-4]).first_line; }
#line 2033 "build/parser.tab.c"
    break;

  case 40: /* members: %empty  */
#line 209 "src/parser.y"
                                    { (yyval.node) = list_node(NK::Class, 0); }
#line 2039 "build/parser.tab.c"
    break;

  case 41: /* members: members member  */
#line 210 "src/parser.y"
                                    { (yyval.node) = push((yyvsp[-1].node), (yyvsp[0].node)); }
#line 2045 "build/parser.tab.c"
    break;

  case 42: /* member: PUBLIC ':'  */
#line 214 "src/parser.y"
                                    { (yyval.node) = mk(NK::Access, (yylsp[-1]).first_line); (yyval.node)->isPublic = true; }
#line 2051 "build/parser.tab.c"
    break;

  case 43: /* member: PRIVATE ':'  */
#line 215 "src/parser.y"
                                    { (yyval.node) = mk(NK::Access, (yylsp[-1]).first_line); (yyval.node)->isPublic = false; }
#line 2057 "build/parser.tab.c"
    break;

  case 44: /* member: var_decl ';'  */
#line 216 "src/parser.y"
                                    { (yyval.node) = (yyvsp[-1].node); }
#line 2063 "build/parser.tab.c"
    break;

  case 45: /* member: const_decl ';'  */
#line 217 "src/parser.y"
                                    { (yyval.node) = (yyvsp[-1].node); }
#line 2069 "build/parser.tab.c"
    break;

  case 46: /* member: func_decl  */
#line 218 "src/parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 2075 "build/parser.tab.c"
    break;

  case 47: /* member: ID '(' params ')' block  */
#line 219 "src/parser.y"
                                    {                                   /* constructor    */
                                      (yyval.node) = mk(NK::Func, (yylsp[-4]).first_line, (yyvsp[0].node));
                                      (yyval.node)->name = (yyvsp[-4].sval); (yyval.node)->type = "void";
                                      (yyval.node)->list = (yyvsp[-2].node)->list; (yyval.node)->isCtor = true;
                                    }
#line 2085 "build/parser.tab.c"
    break;

  case 48: /* member: error ';'  */
#line 224 "src/parser.y"
                                    { (yyval.node) = nullptr; yyerrok; }
#line 2091 "build/parser.tab.c"
    break;

  case 49: /* block: '{' stmts '}'  */
#line 230 "src/parser.y"
                                    { (yyval.node) = (yyvsp[-1].node); (yyval.node)->line = (yylsp[-2]).first_line; }
#line 2097 "build/parser.tab.c"
    break;

  case 50: /* stmts: %empty  */
#line 234 "src/parser.y"
                                    { (yyval.node) = list_node(NK::Block, yylineno); }
#line 2103 "build/parser.tab.c"
    break;

  case 51: /* stmts: stmts stmt  */
#line 235 "src/parser.y"
                                    { (yyval.node) = push((yyvsp[-1].node), (yyvsp[0].node)); }
#line 2109 "build/parser.tab.c"
    break;

  case 52: /* stmt: local_var_decl ';'  */
#line 239 "src/parser.y"
                                    { (yyval.node) = (yyvsp[-1].node); }
#line 2115 "build/parser.tab.c"
    break;

  case 53: /* stmt: const_decl ';'  */
#line 240 "src/parser.y"
                                    { (yyval.node) = (yyvsp[-1].node); }
#line 2121 "build/parser.tab.c"
    break;

  case 54: /* stmt: simple_stmt ';'  */
#line 241 "src/parser.y"
                                    { (yyval.node) = (yyvsp[-1].node); }
#line 2127 "build/parser.tab.c"
    break;

  case 55: /* stmt: if_stmt  */
#line 242 "src/parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 2133 "build/parser.tab.c"
    break;

  case 56: /* stmt: WHILE '(' expr ')' block  */
#line 243 "src/parser.y"
                                    { (yyval.node) = mk(NK::While, (yylsp[-4]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 2139 "build/parser.tab.c"
    break;

  case 57: /* stmt: REPEAT block UNTIL '(' expr ')' ';'  */
#line 245 "src/parser.y"
                                    { (yyval.node) = mk(NK::Repeat, (yylsp[-6]).first_line, (yyvsp[-5].node), (yyvsp[-2].node)); (yyval.node)->line = (yylsp[-4]).first_line; }
#line 2145 "build/parser.tab.c"
    break;

  case 58: /* stmt: FOR '(' for_init ';' opt_expr ';' for_update ')' block  */
#line 247 "src/parser.y"
                                    { (yyval.node) = mk(NK::For, (yylsp[-8]).first_line, (yyvsp[-6].node), (yyvsp[-4].node), (yyvsp[-2].node), (yyvsp[0].node)); }
#line 2151 "build/parser.tab.c"
    break;

  case 59: /* stmt: SWITCH '(' expr ')' '{' cases '}'  */
#line 249 "src/parser.y"
                                    { (yyval.node) = (yyvsp[-1].node); (yyval.node)->k = NK::Switch; (yyval.node)->a = (yyvsp[-4].node); (yyval.node)->line = (yylsp[-6]).first_line; }
#line 2157 "build/parser.tab.c"
    break;

  case 60: /* stmt: BREAK ';'  */
#line 250 "src/parser.y"
                                    { (yyval.node) = mk(NK::Break, (yylsp[-1]).first_line); }
#line 2163 "build/parser.tab.c"
    break;

  case 61: /* stmt: CONTINUE ';'  */
#line 251 "src/parser.y"
                                    { (yyval.node) = mk(NK::Continue, (yylsp[-1]).first_line); }
#line 2169 "build/parser.tab.c"
    break;

  case 62: /* stmt: RETURN ';'  */
#line 252 "src/parser.y"
                                    { (yyval.node) = mk(NK::Return, (yylsp[-1]).first_line); }
#line 2175 "build/parser.tab.c"
    break;

  case 63: /* stmt: RETURN expr ';'  */
#line 253 "src/parser.y"
                                    { (yyval.node) = mk(NK::Return, (yylsp[-2]).first_line, (yyvsp[-1].node)); }
#line 2181 "build/parser.tab.c"
    break;

  case 64: /* stmt: PRINT '(' expr ')' ';'  */
#line 254 "src/parser.y"
                                    { (yyval.node) = mk(NK::Print, (yylsp[-4]).first_line, (yyvsp[-2].node)); }
#line 2187 "build/parser.tab.c"
    break;

  case 65: /* stmt: block  */
#line 255 "src/parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 2193 "build/parser.tab.c"
    break;

  case 66: /* stmt: error ';'  */
#line 256 "src/parser.y"
                                    { (yyval.node) = nullptr; yyerrok; }
#line 2199 "build/parser.tab.c"
    break;

  case 67: /* simple_stmt: lvalue '=' expr  */
#line 261 "src/parser.y"
                                    { (yyval.node) = mk(NK::Assign, (yylsp[-1]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); (yyval.node)->name = "="; }
#line 2205 "build/parser.tab.c"
    break;

  case 68: /* simple_stmt: lvalue PLUS_ASSIGN expr  */
#line 262 "src/parser.y"
                                    { (yyval.node) = mk(NK::Assign, (yylsp[-1]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); (yyval.node)->name = "+="; }
#line 2211 "build/parser.tab.c"
    break;

  case 69: /* simple_stmt: lvalue MINUS_ASSIGN expr  */
#line 263 "src/parser.y"
                                    { (yyval.node) = mk(NK::Assign, (yylsp[-1]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); (yyval.node)->name = "-="; }
#line 2217 "build/parser.tab.c"
    break;

  case 70: /* simple_stmt: lvalue MUL_ASSIGN expr  */
#line 264 "src/parser.y"
                                    { (yyval.node) = mk(NK::Assign, (yylsp[-1]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); (yyval.node)->name = "*="; }
#line 2223 "build/parser.tab.c"
    break;

  case 71: /* simple_stmt: lvalue DIV_ASSIGN expr  */
#line 265 "src/parser.y"
                                    { (yyval.node) = mk(NK::Assign, (yylsp[-1]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); (yyval.node)->name = "/="; }
#line 2229 "build/parser.tab.c"
    break;

  case 72: /* simple_stmt: lvalue INC  */
#line 266 "src/parser.y"
                                    { (yyval.node) = mk(NK::Assign, (yylsp[0]).first_line, (yyvsp[-1].node)); (yyval.node)->name = "++"; }
#line 2235 "build/parser.tab.c"
    break;

  case 73: /* simple_stmt: lvalue DEC  */
#line 267 "src/parser.y"
                                    { (yyval.node) = mk(NK::Assign, (yylsp[0]).first_line, (yyvsp[-1].node)); (yyval.node)->name = "--"; }
#line 2241 "build/parser.tab.c"
    break;

  case 74: /* simple_stmt: call  */
#line 268 "src/parser.y"
                                    { (yyval.node) = mk(NK::ExprStmt, (yylsp[0]).first_line, (yyvsp[0].node)); }
#line 2247 "build/parser.tab.c"
    break;

  case 75: /* if_stmt: IF '(' expr ')' block  */
#line 272 "src/parser.y"
                                            { (yyval.node) = mk(NK::If, (yylsp[-4]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 2253 "build/parser.tab.c"
    break;

  case 76: /* if_stmt: IF '(' expr ')' block ELSE block  */
#line 273 "src/parser.y"
                                            { (yyval.node) = mk(NK::If, (yylsp[-6]).first_line, (yyvsp[-4].node), (yyvsp[-2].node), (yyvsp[0].node)); }
#line 2259 "build/parser.tab.c"
    break;

  case 77: /* if_stmt: IF '(' expr ')' block ELSE if_stmt  */
#line 274 "src/parser.y"
                                            { (yyval.node) = mk(NK::If, (yylsp[-6]).first_line, (yyvsp[-4].node), (yyvsp[-2].node), (yyvsp[0].node)); }
#line 2265 "build/parser.tab.c"
    break;

  case 78: /* for_init: %empty  */
#line 278 "src/parser.y"
                                    { (yyval.node) = nullptr; }
#line 2271 "build/parser.tab.c"
    break;

  case 79: /* for_init: local_var_decl  */
#line 279 "src/parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 2277 "build/parser.tab.c"
    break;

  case 80: /* for_init: simple_stmt  */
#line 280 "src/parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 2283 "build/parser.tab.c"
    break;

  case 81: /* for_update: %empty  */
#line 284 "src/parser.y"
                                    { (yyval.node) = nullptr; }
#line 2289 "build/parser.tab.c"
    break;

  case 82: /* for_update: simple_stmt  */
#line 285 "src/parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 2295 "build/parser.tab.c"
    break;

  case 83: /* opt_expr: %empty  */
#line 289 "src/parser.y"
                                    { (yyval.node) = nullptr; }
#line 2301 "build/parser.tab.c"
    break;

  case 84: /* opt_expr: expr  */
#line 290 "src/parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 2307 "build/parser.tab.c"
    break;

  case 85: /* cases: %empty  */
#line 294 "src/parser.y"
                                    { (yyval.node) = list_node(NK::Switch, yylineno); }
#line 2313 "build/parser.tab.c"
    break;

  case 86: /* cases: cases case_clause  */
#line 295 "src/parser.y"
                                    { (yyval.node) = push((yyvsp[-1].node), (yyvsp[0].node)); }
#line 2319 "build/parser.tab.c"
    break;

  case 87: /* case_clause: CASE case_label ':' stmts  */
#line 299 "src/parser.y"
                                    { (yyval.node) = mk(NK::Case, (yylsp[-3]).first_line, (yyvsp[-2].node)); (yyval.node)->list = (yyvsp[0].node)->list; }
#line 2325 "build/parser.tab.c"
    break;

  case 88: /* case_clause: DEFAULT ':' stmts  */
#line 300 "src/parser.y"
                                    { (yyval.node) = mk(NK::Case, (yylsp[-2]).first_line);     (yyval.node)->list = (yyvsp[0].node)->list; }
#line 2331 "build/parser.tab.c"
    break;

  case 89: /* case_label: INT_LIT  */
#line 304 "src/parser.y"
                                    { (yyval.node) = mk(NK::IntLit, (yylsp[0]).first_line);  (yyval.node)->ival = (yyvsp[0].ival); }
#line 2337 "build/parser.tab.c"
    break;

  case 90: /* case_label: '-' INT_LIT  */
#line 305 "src/parser.y"
                                    { (yyval.node) = mk(NK::IntLit, (yylsp[-1]).first_line);  (yyval.node)->ival = -(yyvsp[0].ival); }
#line 2343 "build/parser.tab.c"
    break;

  case 91: /* case_label: CHAR_LIT  */
#line 306 "src/parser.y"
                                    { (yyval.node) = mk(NK::CharLit, (yylsp[0]).first_line); (yyval.node)->ival = (yyvsp[0].cval); }
#line 2349 "build/parser.tab.c"
    break;

  case 92: /* lvalue: ID  */
#line 312 "src/parser.y"
                                    { (yyval.node) = mk(NK::Ident, (yylsp[0]).first_line); (yyval.node)->name = (yyvsp[0].sval); }
#line 2355 "build/parser.tab.c"
    break;

  case 93: /* lvalue: lvalue '.' ID  */
#line 313 "src/parser.y"
                                    { (yyval.node) = mk(NK::Member, (yylsp[0]).first_line, (yyvsp[-2].node)); (yyval.node)->name = (yyvsp[0].sval); }
#line 2361 "build/parser.tab.c"
    break;

  case 94: /* call: ID '(' args ')'  */
#line 317 "src/parser.y"
                                    { (yyval.node) = mk(NK::Call, (yylsp[-3]).first_line); (yyval.node)->name = (yyvsp[-3].sval); (yyval.node)->list = (yyvsp[-1].node)->list; }
#line 2367 "build/parser.tab.c"
    break;

  case 95: /* call: lvalue '.' ID '(' args ')'  */
#line 318 "src/parser.y"
                                    {
                                      (yyval.node) = mk(NK::MethodCall, (yylsp[-3]).first_line, (yyvsp[-5].node));
                                      (yyval.node)->name = (yyvsp[-3].sval); (yyval.node)->list = (yyvsp[-1].node)->list;
                                    }
#line 2376 "build/parser.tab.c"
    break;

  case 96: /* args: %empty  */
#line 325 "src/parser.y"
                                    { (yyval.node) = list_node(NK::Block, 0); }
#line 2382 "build/parser.tab.c"
    break;

  case 97: /* args: arg_list  */
#line 326 "src/parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 2388 "build/parser.tab.c"
    break;

  case 98: /* arg_list: expr  */
#line 330 "src/parser.y"
                                    { (yyval.node) = push(list_node(NK::Block, (yylsp[0]).first_line), (yyvsp[0].node)); }
#line 2394 "build/parser.tab.c"
    break;

  case 99: /* arg_list: arg_list ',' expr  */
#line 331 "src/parser.y"
                                    { (yyval.node) = push((yyvsp[-2].node), (yyvsp[0].node)); }
#line 2400 "build/parser.tab.c"
    break;

  case 100: /* expr: expr OR expr  */
#line 335 "src/parser.y"
                                    { (yyval.node) = mk(NK::Binary, (yylsp[-1]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); (yyval.node)->name = "||"; }
#line 2406 "build/parser.tab.c"
    break;

  case 101: /* expr: expr AND expr  */
#line 336 "src/parser.y"
                                    { (yyval.node) = mk(NK::Binary, (yylsp[-1]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); (yyval.node)->name = "&&"; }
#line 2412 "build/parser.tab.c"
    break;

  case 102: /* expr: expr EQ expr  */
#line 337 "src/parser.y"
                                    { (yyval.node) = mk(NK::Binary, (yylsp[-1]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); (yyval.node)->name = "=="; }
#line 2418 "build/parser.tab.c"
    break;

  case 103: /* expr: expr NE expr  */
#line 338 "src/parser.y"
                                    { (yyval.node) = mk(NK::Binary, (yylsp[-1]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); (yyval.node)->name = "!="; }
#line 2424 "build/parser.tab.c"
    break;

  case 104: /* expr: expr '<' expr  */
#line 339 "src/parser.y"
                                    { (yyval.node) = mk(NK::Binary, (yylsp[-1]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); (yyval.node)->name = "<"; }
#line 2430 "build/parser.tab.c"
    break;

  case 105: /* expr: expr '>' expr  */
#line 340 "src/parser.y"
                                    { (yyval.node) = mk(NK::Binary, (yylsp[-1]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); (yyval.node)->name = ">"; }
#line 2436 "build/parser.tab.c"
    break;

  case 106: /* expr: expr LE expr  */
#line 341 "src/parser.y"
                                    { (yyval.node) = mk(NK::Binary, (yylsp[-1]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); (yyval.node)->name = "<="; }
#line 2442 "build/parser.tab.c"
    break;

  case 107: /* expr: expr GE expr  */
#line 342 "src/parser.y"
                                    { (yyval.node) = mk(NK::Binary, (yylsp[-1]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); (yyval.node)->name = ">="; }
#line 2448 "build/parser.tab.c"
    break;

  case 108: /* expr: expr '+' expr  */
#line 343 "src/parser.y"
                                    { (yyval.node) = mk(NK::Binary, (yylsp[-1]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); (yyval.node)->name = "+"; }
#line 2454 "build/parser.tab.c"
    break;

  case 109: /* expr: expr '-' expr  */
#line 344 "src/parser.y"
                                    { (yyval.node) = mk(NK::Binary, (yylsp[-1]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); (yyval.node)->name = "-"; }
#line 2460 "build/parser.tab.c"
    break;

  case 110: /* expr: expr '*' expr  */
#line 345 "src/parser.y"
                                    { (yyval.node) = mk(NK::Binary, (yylsp[-1]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); (yyval.node)->name = "*"; }
#line 2466 "build/parser.tab.c"
    break;

  case 111: /* expr: expr '/' expr  */
#line 346 "src/parser.y"
                                    { (yyval.node) = mk(NK::Binary, (yylsp[-1]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); (yyval.node)->name = "/"; }
#line 2472 "build/parser.tab.c"
    break;

  case 112: /* expr: expr '%' expr  */
#line 347 "src/parser.y"
                                    { (yyval.node) = mk(NK::Binary, (yylsp[-1]).first_line, (yyvsp[-2].node), (yyvsp[0].node)); (yyval.node)->name = "%"; }
#line 2478 "build/parser.tab.c"
    break;

  case 113: /* expr: '-' expr  */
#line 348 "src/parser.y"
                                    { (yyval.node) = mk(NK::Unary, (yylsp[-1]).first_line, (yyvsp[0].node)); (yyval.node)->name = "-"; }
#line 2484 "build/parser.tab.c"
    break;

  case 114: /* expr: '!' expr  */
#line 349 "src/parser.y"
                                    { (yyval.node) = mk(NK::Unary, (yylsp[-1]).first_line, (yyvsp[0].node)); (yyval.node)->name = "!"; }
#line 2490 "build/parser.tab.c"
    break;

  case 115: /* expr: '(' expr ')'  */
#line 350 "src/parser.y"
                                    { (yyval.node) = (yyvsp[-1].node); }
#line 2496 "build/parser.tab.c"
    break;

  case 116: /* expr: literal  */
#line 351 "src/parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 2502 "build/parser.tab.c"
    break;

  case 117: /* expr: lvalue  */
#line 352 "src/parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 2508 "build/parser.tab.c"
    break;

  case 118: /* expr: call  */
#line 353 "src/parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 2514 "build/parser.tab.c"
    break;

  case 119: /* literal: INT_LIT  */
#line 357 "src/parser.y"
                                    { (yyval.node) = mk(NK::IntLit, (yylsp[0]).first_line);   (yyval.node)->ival = (yyvsp[0].ival); }
#line 2520 "build/parser.tab.c"
    break;

  case 120: /* literal: FLOAT_LIT  */
#line 358 "src/parser.y"
                                    { (yyval.node) = mk(NK::FloatLit, (yylsp[0]).first_line); (yyval.node)->fval = (yyvsp[0].fval); }
#line 2526 "build/parser.tab.c"
    break;

  case 121: /* literal: CHAR_LIT  */
#line 359 "src/parser.y"
                                    { (yyval.node) = mk(NK::CharLit, (yylsp[0]).first_line);  (yyval.node)->ival = (yyvsp[0].cval); }
#line 2532 "build/parser.tab.c"
    break;

  case 122: /* literal: STRING_LIT  */
#line 360 "src/parser.y"
                                    { (yyval.node) = mk(NK::StrLit, (yylsp[0]).first_line);   (yyval.node)->sval = (yyvsp[0].sval); }
#line 2538 "build/parser.tab.c"
    break;

  case 123: /* literal: TRUE  */
#line 361 "src/parser.y"
                                    { (yyval.node) = mk(NK::BoolLit, (yylsp[0]).first_line);  (yyval.node)->ival = 1; }
#line 2544 "build/parser.tab.c"
    break;

  case 124: /* literal: FALSE  */
#line 362 "src/parser.y"
                                    { (yyval.node) = mk(NK::BoolLit, (yylsp[0]).first_line);  (yyval.node)->ival = 0; }
#line 2550 "build/parser.tab.c"
    break;


#line 2554 "build/parser.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;
  *++yylsp = yyloc;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yytoken, &yylloc};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  yyerror_range[1] = yylloc;
  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval, &yylloc);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval, &yylloc);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 365 "src/parser.y"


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
