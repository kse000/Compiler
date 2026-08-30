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
#line 1 "natlang.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol_table.h"
#include "quadruplets.h"

int yylex();
void yyerror(const char *s);
void yyerrorSemantic(const char *s);

extern int lineno;
extern int ColoumNum;
extern int tokenColumn;

const char *source_name = "Test";

// Global symbol table and scope
SymbolTable symbolTable;
Scope* currentScope;
Scope* globalScope;
int scopeCounter = 0;

Symbol* currentFunction = NULL;
Symbol* currentRecord = NULL;

// Quadruplets
quadruplet* quad_head = NULL;
int qc = 1;
int ti = 0;

int tupleTypeCount = 0;
DataType tupleTypes[10];

// Stack for control structures (Inline from Prose)
typedef struct {
    int data[100];
    int top;
} Stack;

Stack stack;

void initStack(Stack* s) {
    s->top = -1;
}

void push(Stack* s, int value) {
    if (s->top < 99) {
        s->data[++s->top] = value;
    }
}

int pop(Stack* s) {
    if (s->top >= 0) {
        return s->data[s->top--];
    }
    return -1;
}

int isEmpty(Stack* s) {
    return s->top == -1;
}

// Helpers
char* newTemp() {
    char* temp = (char*)malloc(20);
    if (!temp) {
        fprintf(stderr, "FATAL: Memory allocation failed for temp\n");
        exit(EXIT_FAILURE);
    }
    snprintf(temp, 20, "T%d", ti++);
    return temp;
}

void enterScope(const char* scopeName) {
    char fullName[256];
    snprintf(fullName, sizeof(fullName), "%s_%d", scopeName, scopeCounter++);
    Scope* newScope = scope_create(fullName, scopeCounter, currentScope);
    currentScope = newScope;
    printf(">>> Entree dans la portee: %s\n", fullName);
}

void exitScope() {
    if (currentScope && currentScope->parentScope) {
        printf("<<< Sortie de la portee: %s\n", currentScope->name);
        currentScope = currentScope->parentScope;
    }
}

void yyerrorSemantic(const char *s) {
    fprintf(stderr, "Erreur Semantique ligne %d: %s\n", lineno, s);
}


#line 166 "natlang.tab.c"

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

#include "natlang.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_PROGRAM = 3,                    /* PROGRAM  */
  YYSYMBOL_ENDPROGRAM = 4,                 /* ENDPROGRAM  */
  YYSYMBOL_MAKE = 5,                       /* MAKE  */
  YYSYMBOL_PUT = 6,                        /* PUT  */
  YYSYMBOL_TEXT = 7,                       /* TEXT  */
  YYSYMBOL_INTEGER_TYPE = 8,               /* INTEGER_TYPE  */
  YYSYMBOL_REAL_TYPE = 9,                  /* REAL_TYPE  */
  YYSYMBOL_BOOL = 10,                      /* BOOL  */
  YYSYMBOL_RECORD = 11,                    /* RECORD  */
  YYSYMBOL_ARRAY = 12,                     /* ARRAY  */
  YYSYMBOL_GROUP = 13,                     /* GROUP  */
  YYSYMBOL_OF = 14,                        /* OF  */
  YYSYMBOL_IF = 15,                        /* IF  */
  YYSYMBOL_ELSE = 16,                      /* ELSE  */
  YYSYMBOL_REPEAT = 17,                    /* REPEAT  */
  YYSYMBOL_FROM = 18,                      /* FROM  */
  YYSYMBOL_TO = 19,                        /* TO  */
  YYSYMBOL_ACTION = 20,                    /* ACTION  */
  YYSYMBOL_WHILE = 21,                     /* WHILE  */
  YYSYMBOL_INPUT = 22,                     /* INPUT  */
  YYSYMBOL_OUTPUT = 23,                    /* OUTPUT  */
  YYSYMBOL_TRUE = 24,                      /* TRUE  */
  YYSYMBOL_FALSE = 25,                     /* FALSE  */
  YYSYMBOL_POWER = 26,                     /* POWER  */
  YYSYMBOL_EQUAL = 27,                     /* EQUAL  */
  YYSYMBOL_NOTEQUAL = 28,                  /* NOTEQUAL  */
  YYSYMBOL_LESS = 29,                      /* LESS  */
  YYSYMBOL_LESSEQUAL = 30,                 /* LESSEQUAL  */
  YYSYMBOL_GREATER = 31,                   /* GREATER  */
  YYSYMBOL_GREATEREQUAL = 32,              /* GREATEREQUAL  */
  YYSYMBOL_PLUS = 33,                      /* PLUS  */
  YYSYMBOL_MINUS = 34,                     /* MINUS  */
  YYSYMBOL_MULTIPLY = 35,                  /* MULTIPLY  */
  YYSYMBOL_DIVIDE = 36,                    /* DIVIDE  */
  YYSYMBOL_MODULO = 37,                    /* MODULO  */
  YYSYMBOL_AND = 38,                       /* AND  */
  YYSYMBOL_OR = 39,                        /* OR  */
  YYSYMBOL_NOT = 40,                       /* NOT  */
  YYSYMBOL_OPENPARENTHESES = 41,           /* OPENPARENTHESES  */
  YYSYMBOL_CLOSEPARENTHESES = 42,          /* CLOSEPARENTHESES  */
  YYSYMBOL_OPENBRACE = 43,                 /* OPENBRACE  */
  YYSYMBOL_CLOSEBRACE = 44,                /* CLOSEBRACE  */
  YYSYMBOL_OPENSQUAREBRACKET = 45,         /* OPENSQUAREBRACKET  */
  YYSYMBOL_CLOSESQUAREBRACKET = 46,        /* CLOSESQUAREBRACKET  */
  YYSYMBOL_COMMA = 47,                     /* COMMA  */
  YYSYMBOL_SEMICOLON = 48,                 /* SEMICOLON  */
  YYSYMBOL_PERIOD = 49,                    /* PERIOD  */
  YYSYMBOL_REAL = 50,                      /* REAL  */
  YYSYMBOL_INTEGER = 51,                   /* INTEGER  */
  YYSYMBOL_STRING = 52,                    /* STRING  */
  YYSYMBOL_IDENTIFIER = 53,                /* IDENTIFIER  */
  YYSYMBOL_COMMENT = 54,                   /* COMMENT  */
  YYSYMBOL_YYACCEPT = 55,                  /* $accept  */
  YYSYMBOL_Program = 56,                   /* Program  */
  YYSYMBOL_57_1 = 57,                      /* $@1  */
  YYSYMBOL_Statements = 58,                /* Statements  */
  YYSYMBOL_Statement = 59,                 /* Statement  */
  YYSYMBOL_Declaration = 60,               /* Declaration  */
  YYSYMBOL_61_2 = 61,                      /* $@2  */
  YYSYMBOL_Type = 62,                      /* Type  */
  YYSYMBOL_SimpleType = 63,                /* SimpleType  */
  YYSYMBOL_RecordFields = 64,              /* RecordFields  */
  YYSYMBOL_Assignment = 65,                /* Assignment  */
  YYSYMBOL_Expression = 66,                /* Expression  */
  YYSYMBOL_Term = 67,                      /* Term  */
  YYSYMBOL_Factor = 68,                    /* Factor  */
  YYSYMBOL_IfStatement = 69,               /* IfStatement  */
  YYSYMBOL_70_3 = 70,                      /* $@3  */
  YYSYMBOL_71_4 = 71,                      /* $@4  */
  YYSYMBOL_ElseBlock = 72,                 /* ElseBlock  */
  YYSYMBOL_73_5 = 73,                      /* $@5  */
  YYSYMBOL_ForLoop = 74,                   /* ForLoop  */
  YYSYMBOL_75_6 = 75,                      /* $@6  */
  YYSYMBOL_LoopBody = 76,                  /* LoopBody  */
  YYSYMBOL_WhileLoop = 77,                 /* WhileLoop  */
  YYSYMBOL_78_7 = 78,                      /* $@7  */
  YYSYMBOL_79_8 = 79,                      /* $@8  */
  YYSYMBOL_InputStatement = 80,            /* InputStatement  */
  YYSYMBOL_OutputStatement = 81            /* OutputStatement  */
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

#if !defined yyoverflow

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
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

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
#define YYFINAL  5
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   335

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  55
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  27
/* YYNRULES -- Number of rules.  */
#define YYNRULES  72
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  147

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   309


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
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   166,   166,   165,   182,   188,   190,   194,   195,   196,
     197,   198,   199,   200,   201,   207,   223,   240,   239,   251,
     263,   273,   277,   278,   279,   280,   284,   293,   307,   322,
     334,   351,   352,   359,   366,   373,   380,   387,   394,   401,
     408,   415,   422,   429,   436,   443,   450,   460,   464,   476,
     481,   486,   491,   496,   501,   502,   509,   523,   531,   522,
     553,   556,   555,   567,   566,   576,   583,   594,   598,   593,
     626,   630,   637
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "PROGRAM",
  "ENDPROGRAM", "MAKE", "PUT", "TEXT", "INTEGER_TYPE", "REAL_TYPE", "BOOL",
  "RECORD", "ARRAY", "GROUP", "OF", "IF", "ELSE", "REPEAT", "FROM", "TO",
  "ACTION", "WHILE", "INPUT", "OUTPUT", "TRUE", "FALSE", "POWER", "EQUAL",
  "NOTEQUAL", "LESS", "LESSEQUAL", "GREATER", "GREATEREQUAL", "PLUS",
  "MINUS", "MULTIPLY", "DIVIDE", "MODULO", "AND", "OR", "NOT",
  "OPENPARENTHESES", "CLOSEPARENTHESES", "OPENBRACE", "CLOSEBRACE",
  "OPENSQUAREBRACKET", "CLOSESQUAREBRACKET", "COMMA", "SEMICOLON",
  "PERIOD", "REAL", "INTEGER", "STRING", "IDENTIFIER", "COMMENT",
  "$accept", "Program", "$@1", "Statements", "Statement", "Declaration",
  "$@2", "Type", "SimpleType", "RecordFields", "Assignment", "Expression",
  "Term", "Factor", "IfStatement", "$@3", "$@4", "ElseBlock", "$@5",
  "ForLoop", "$@6", "LoopBody", "WhileLoop", "$@7", "$@8",
  "InputStatement", "OutputStatement", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-82)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      -1,     4,    14,   -82,   -82,   -82,   -82,     0,   -35,    85,
      85,     6,   -82,   -26,    85,    24,   -82,   -82,   -17,   -16,
     -82,   -82,   -82,   -15,   -14,   159,   -82,   -82,    98,    85,
      85,   -82,   -82,   -82,    -7,   126,   -82,   -82,   270,    85,
      85,     3,   270,   -82,   -82,   -82,   -82,   -82,   -82,   -82,
     -82,   -82,   -82,     8,    31,    33,   -82,   -82,   298,   253,
      85,    98,    98,    98,    98,    98,    98,    98,    98,    98,
      98,    98,    98,    98,    98,   -42,    15,   270,   235,    85,
      18,    11,     2,    85,   -82,   172,   -82,   -82,   -82,   -82,
     -82,   -82,   -82,   -82,   -82,   -82,   -82,   -82,   -82,   -82,
      85,    10,   -82,    46,   -82,   193,    13,    25,   -82,   270,
     -82,   214,   -82,    20,    85,   -82,   -82,     2,   -31,    56,
     -82,   -82,   154,    34,   -82,   -82,    22,     2,    60,    37,
     -82,   -82,   -82,     2,   -82,   -82,   -82,   -82,    62,   -82,
      43,    76,   -82,   -82,   -82,    90,   -82
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     4,     2,     1,     5,     0,     0,     0,
       0,     0,    67,     0,     0,     0,    14,     6,     0,     0,
       9,    10,    11,     0,     0,     0,    51,    52,     0,     0,
       0,    50,    49,    53,    48,     0,    31,    47,    57,     0,
       0,    70,    72,     3,     7,     8,    12,    13,    22,    23,
      24,    25,    17,     0,     0,    15,    21,    56,    46,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    28,     0,    63,     0,     0,
       0,     0,     0,     0,    54,     0,    37,    42,    43,    38,
      39,    40,    41,    32,    33,    34,    35,    36,    44,    45,
       0,     0,     5,     0,    68,     0,     0,     0,    20,    16,
      55,     0,    30,     0,     0,     5,    71,     0,     0,     0,
      29,    58,     0,     0,    26,    18,     0,     0,    60,     0,
       5,    64,    69,     0,    19,    61,    59,     5,     0,    27,
       0,     0,    66,     5,    65,     0,    62
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
     -82,   -82,   -82,   -43,   -82,   -82,   -82,   -81,   -82,   -82,
     -82,   -10,   249,    61,   -82,   -82,   -82,   -82,   -82,   -82,
     -82,   -82,   -82,   -82,   -82,   -82,   -82
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     2,     6,     7,    17,    18,    80,    55,    56,   118,
      19,    35,    36,    37,    20,    76,   128,   136,   140,    21,
     103,   131,    22,    40,   115,    23,    24
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      38,   108,     1,   100,    42,     8,     9,   101,     3,    48,
      49,    50,    51,   125,     5,    10,   126,    11,    25,    58,
      59,    12,    13,    14,    39,     8,     9,    41,    43,    77,
      78,    44,    45,    46,    47,    10,   124,    11,    60,     8,
       9,    12,    13,    14,    15,    82,   134,     4,    79,    10,
      85,    11,   139,    81,    16,    12,    13,    14,   102,   113,
      83,   106,   107,   112,   121,   114,   117,     8,     9,   105,
     127,   119,   123,   109,    16,   133,   135,    10,   132,    11,
     137,     8,     9,    12,    13,    14,   143,   138,    16,    57,
     111,    10,     0,    11,   141,     8,     9,    12,    13,    14,
     145,     0,     0,     0,   122,    10,   142,    11,     0,    26,
      27,    12,    13,    14,     0,     0,    16,     0,     0,    28,
     144,     0,    26,    27,     0,    29,    30,     0,     0,     0,
      16,     0,    28,     0,   146,    31,    32,    33,    34,    30,
       0,     0,     0,     0,    16,     0,     0,     0,    31,    32,
      33,    34,    61,    62,    63,    64,    65,    66,    67,    68,
      69,    70,    71,    72,    73,    74,    48,    49,    50,    51,
      52,    53,    54,     0,   129,     0,     0,     0,     0,    75,
      61,    62,    63,    64,    65,    66,    67,    68,    69,    70,
      71,    72,    73,    74,     0,     0,     0,   130,    61,    62,
      63,    64,    65,    66,    67,    68,    69,    70,    71,    72,
      73,    74,     0,     0,     0,     0,     0,     0,   110,    61,
      62,    63,    64,    65,    66,    67,    68,    69,    70,    71,
      72,    73,    74,     0,     0,     0,     0,     0,     0,   116,
      61,    62,    63,    64,    65,    66,    67,    68,    69,    70,
      71,    72,    73,    74,     0,     0,     0,     0,     0,     0,
     120,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      70,    71,    72,    73,    74,     0,     0,     0,   104,    61,
      62,    63,    64,    65,    66,    67,    68,    69,    70,    71,
      72,    73,    74,     0,     0,    84,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,    73,    74,
      86,    87,    88,    89,    90,    91,    92,    93,    94,    95,
      96,    97,    98,    99,    61,    62,    63,    64,    65,    66,
      67,    68,    69,    70,    71,    72
};

static const yytype_int16 yycheck[] =
{
      10,    82,     3,    45,    14,     5,     6,    49,     4,     7,
       8,     9,    10,    44,     0,    15,    47,    17,    53,    29,
      30,    21,    22,    23,    18,     5,     6,    53,     4,    39,
      40,    48,    48,    48,    48,    15,   117,    17,    45,     5,
       6,    21,    22,    23,    44,    14,   127,    43,    45,    15,
      60,    17,   133,    45,    54,    21,    22,    23,    43,   102,
      27,    43,    51,    53,    44,    19,    53,     5,     6,    79,
      14,    46,   115,    83,    54,    53,    16,    15,    44,    17,
      43,     5,     6,    21,    22,    23,    43,   130,    54,    28,
     100,    15,    -1,    17,   137,     5,     6,    21,    22,    23,
     143,    -1,    -1,    -1,   114,    15,    44,    17,    -1,    24,
      25,    21,    22,    23,    -1,    -1,    54,    -1,    -1,    34,
      44,    -1,    24,    25,    -1,    40,    41,    -1,    -1,    -1,
      54,    -1,    34,    -1,    44,    50,    51,    52,    53,    41,
      -1,    -1,    -1,    -1,    54,    -1,    -1,    -1,    50,    51,
      52,    53,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,     7,     8,     9,    10,
      11,    12,    13,    -1,    20,    -1,    -1,    -1,    -1,    53,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    -1,    -1,    -1,    43,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    -1,    -1,    -1,    -1,    -1,    -1,    46,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    -1,    -1,    -1,    -1,    -1,    -1,    46,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    -1,    -1,    -1,    -1,    -1,    -1,
      46,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    -1,    -1,    -1,    43,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    -1,    -1,    42,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      61,    62,    63,    64,    65,    66,    67,    68,    69,    70,
      71,    72,    73,    74,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,    56,     4,    43,     0,    57,    58,     5,     6,
      15,    17,    21,    22,    23,    44,    54,    59,    60,    65,
      69,    74,    77,    80,    81,    53,    24,    25,    34,    40,
      41,    50,    51,    52,    53,    66,    67,    68,    66,    18,
      78,    53,    66,     4,    48,    48,    48,    48,     7,     8,
       9,    10,    11,    12,    13,    62,    63,    68,    66,    66,
      45,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    53,    70,    66,    66,    45,
      61,    45,    14,    27,    42,    66,    67,    67,    67,    67,
      67,    67,    67,    67,    67,    67,    67,    67,    67,    67,
      45,    49,    43,    75,    43,    66,    43,    51,    62,    66,
      46,    66,    53,    58,    19,    79,    46,    53,    64,    46,
      46,    44,    66,    58,    62,    44,    47,    14,    71,    20,
      43,    76,    44,    53,    62,    16,    72,    43,    58,    62,
      73,    58,    44,    43,    44,    58,    44
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    55,    57,    56,    56,    58,    58,    59,    59,    59,
      59,    59,    59,    59,    59,    60,    60,    61,    60,    60,
      60,    62,    63,    63,    63,    63,    64,    64,    65,    65,
      65,    66,    66,    66,    66,    66,    66,    66,    66,    66,
      66,    66,    66,    66,    66,    66,    66,    67,    68,    68,
      68,    68,    68,    68,    68,    68,    68,    70,    71,    69,
      72,    73,    72,    75,    74,    76,    76,    78,    79,    77,
      80,    80,    81
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     6,     2,     0,     2,     2,     2,     1,
       1,     1,     2,     2,     1,     3,     5,     0,     7,     8,
       5,     1,     1,     1,     1,     1,     2,     4,     3,     6,
       5,     1,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     2,     1,     1,     1,
       1,     1,     1,     1,     3,     4,     2,     0,     0,     8,
       0,     0,     5,     0,     7,     4,     3,     0,     0,     7,
       2,     5,     2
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




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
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
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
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
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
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
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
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






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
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

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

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

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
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
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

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


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* $@1: %empty  */
#line 166 "natlang.y"
    {
        // Init logic
        // Global variables are 0-initialized in C.
        globalScope = scope_create("global", 0, NULL);
        currentScope = globalScope;
        symtab_insert_if_absent(&symbolTable, "true", CONSTANT_SYMBOL, globalScope);
        symtab_insert_if_absent(&symbolTable, "false", CONSTANT_SYMBOL, globalScope);
    }
#line 1377 "natlang.tab.c"
    break;

  case 3: /* Program: PROGRAM OPENBRACE $@1 Statements CLOSEBRACE ENDPROGRAM  */
#line 175 "natlang.y"
    {
        printf("\n=== Analyse syntaxique terminée avec succès ===\n");
        printf("\n=== Table des Symboles ===\n");
        symtab_dump(&symbolTable);
        printf("\n=== Code Intermediaire (Quadruplets) ===\n");
        printAllQuadruplets(quad_head);
    }
#line 1389 "natlang.tab.c"
    break;

  case 4: /* Program: PROGRAM ENDPROGRAM  */
#line 183 "natlang.y"
    {
        printf("\n=== Programme vide analysé avec succès ===\n");
    }
#line 1397 "natlang.tab.c"
    break;

  case 15: /* Declaration: MAKE IDENTIFIER Type  */
#line 208 "natlang.y"
    {
        Symbol* sym = symtab_find(&symbolTable, (yyvsp[-1].string), currentScope);
        if (sym != NULL) {
            char error[256];
            snprintf(error, sizeof(error), "Variable '%s' deja declaree dans cette portee", (yyvsp[-1].string));
            yyerrorSemantic(error);
        } else {
            // Natlang: Type is $3, Identifier is $2
            sym = symbol_create((yyvsp[-1].string), VARIABLE_SYMBOL, currentScope, 0, (yyvsp[0].int_val), DATA_TYPE_VOID, NULL);
            if (sym) {
                symtab_insert(&symbolTable, sym);
                printf("Variable '%s' declaree (type: %d)\n", (yyvsp[-1].string), (yyvsp[0].int_val));
            }
        }
    }
#line 1417 "natlang.tab.c"
    break;

  case 16: /* Declaration: MAKE IDENTIFIER Type EQUAL Expression  */
#line 224 "natlang.y"
    {
        Symbol* sym = symtab_find(&symbolTable, (yyvsp[-3].string), currentScope);
        if (sym != NULL) {
            char error[256];
            snprintf(error, sizeof(error), "Constante '%s' deja declaree dans cette portee", (yyvsp[-3].string));
            yyerrorSemantic(error);
        } else {
            // Une constante a besoin de sa valeur au moment de la declaration.
            sym = symbol_create((yyvsp[-3].string), CONSTANT_SYMBOL, currentScope, 0, (yyvsp[-2].int_val), DATA_TYPE_VOID, (yyvsp[0].expr).value);
            if (sym) {
                symtab_insert(&symbolTable, sym);
                printf("Constante '%s' declaree (type: %d)\n", (yyvsp[-3].string), (yyvsp[-2].int_val));
            }
        }
    }
#line 1437 "natlang.tab.c"
    break;

  case 17: /* $@2: %empty  */
#line 240 "natlang.y"
    {
        currentRecord = symbol_create((yyvsp[-1].string), RECORD_SYMBOL, currentScope, 0, DATA_TYPE_RECORD, DATA_TYPE_VOID, NULL);
        if (currentRecord) {
            symtab_insert(&symbolTable, currentRecord);
            printf("Record '%s' declare\n", (yyvsp[-1].string));
        }
    }
#line 1449 "natlang.tab.c"
    break;

  case 18: /* Declaration: MAKE IDENTIFIER RECORD $@2 OPENBRACE RecordFields CLOSEBRACE  */
#line 248 "natlang.y"
    {
        currentRecord = NULL;
    }
#line 1457 "natlang.tab.c"
    break;

  case 19: /* Declaration: MAKE IDENTIFIER ARRAY OPENSQUAREBRACKET INTEGER CLOSESQUAREBRACKET OF Type  */
#line 252 "natlang.y"
    {
        // Array declaration: MAKE ID ARRAY [SIZE] OF Type
        Symbol* array = symbol_create((yyvsp[-6].string), TABLE_SYMBOL, currentScope, 0, (yyvsp[0].int_val), DATA_TYPE_VOID, NULL);
        if (array) {
            array->details.table.size = (yyvsp[-3].int_val);
            array->details.table.values = NULL;

            symtab_insert(&symbolTable, array);
            printf("Array '%s' déclaré (taille: %d, type: %d)\n", (yyvsp[-6].string), (yyvsp[-3].int_val), (yyvsp[0].int_val));
        }
    }
#line 1473 "natlang.tab.c"
    break;

  case 20: /* Declaration: MAKE IDENTIFIER GROUP OF Type  */
#line 264 "natlang.y"
    {
        Symbol* group = symbol_create((yyvsp[-3].string), TUPLE_SYMBOL, currentScope, 0, DATA_TYPE_VOID, DATA_TYPE_VOID, NULL);
        if (group) {
             symtab_insert(&symbolTable, group);
        }
    }
#line 1484 "natlang.tab.c"
    break;

  case 21: /* Type: SimpleType  */
#line 273 "natlang.y"
               { (yyval.int_val) = (yyvsp[0].expr).type; }
#line 1490 "natlang.tab.c"
    break;

  case 22: /* SimpleType: TEXT  */
#line 277 "natlang.y"
         { (yyval.expr).type = DATA_TYPE_TEXT; }
#line 1496 "natlang.tab.c"
    break;

  case 23: /* SimpleType: INTEGER_TYPE  */
#line 278 "natlang.y"
                   { (yyval.expr).type = DATA_TYPE_NUMBER; }
#line 1502 "natlang.tab.c"
    break;

  case 24: /* SimpleType: REAL_TYPE  */
#line 279 "natlang.y"
                { (yyval.expr).type = DATA_TYPE_DECIMALNUMBER; }
#line 1508 "natlang.tab.c"
    break;

  case 25: /* SimpleType: BOOL  */
#line 280 "natlang.y"
           { (yyval.expr).type = DATA_TYPE_VERACITY; }
#line 1514 "natlang.tab.c"
    break;

  case 26: /* RecordFields: IDENTIFIER Type  */
#line 285 "natlang.y"
    {
        if (currentRecord) {
            currentRecord->details.record.fieldCount++;
            Symbol* field = symbol_create((yyvsp[-1].string), VARIABLE_SYMBOL, currentScope, 0, (yyvsp[0].int_val), DATA_TYPE_VOID, NULL);
            field->next = currentRecord->details.record.fields;
            currentRecord->details.record.fields = field;
        }
    }
#line 1527 "natlang.tab.c"
    break;

  case 27: /* RecordFields: RecordFields COMMA IDENTIFIER Type  */
#line 294 "natlang.y"
    {
         if (currentRecord) {
            currentRecord->details.record.fieldCount++;
            Symbol* field = symbol_create((yyvsp[-1].string), VARIABLE_SYMBOL, currentScope, 0, (yyvsp[0].int_val), DATA_TYPE_VOID, NULL);
            field->next = currentRecord->details.record.fields;
            currentRecord->details.record.fields = field;
        }
    }
#line 1540 "natlang.tab.c"
    break;

  case 28: /* Assignment: PUT Expression IDENTIFIER  */
#line 308 "natlang.y"
    {
        // PUT Expr IDENT -> IDENT = Expr
        Symbol* sym = symtab_find(&symbolTable, (yyvsp[0].string), currentScope);
        if (!sym) {
            yyerrorSemantic("Variable non declaree");
        } else {
             // Type Check
             if (sym->details.variable.dataType != (yyvsp[-1].expr).type && sym->details.variable.dataType != DATA_TYPE_VOID) {
                 // warning
             }
             // Symbol table stores metadata only; runtime values belong to memory/stack.
             insertQuadruplet(&quad_head, "=", (yyvsp[-1].expr).value, "", (yyvsp[0].string), qc++);
        }
    }
#line 1559 "natlang.tab.c"
    break;

  case 29: /* Assignment: PUT Expression IDENTIFIER OPENSQUAREBRACKET Expression CLOSESQUAREBRACKET  */
#line 323 "natlang.y"
    {
        // PUT Expr IDENT [ Index ] -> IDENT[Index] = Expr
        Symbol* sym = symtab_find(&symbolTable, (yyvsp[-3].string), currentScope);
        if (!sym) {
            yyerrorSemantic("Array non declare");
        } else {
             char indexStr[20];
             snprintf(indexStr, sizeof(indexStr), "%s", (yyvsp[-1].expr).value);
             insertQuadruplet(&quad_head, "[]=", (yyvsp[-4].expr).value, indexStr, (yyvsp[-3].string), qc++);
        }
    }
#line 1575 "natlang.tab.c"
    break;

  case 30: /* Assignment: PUT Expression IDENTIFIER PERIOD IDENTIFIER  */
#line 335 "natlang.y"
    {
        // PUT Expr IDENT . FIELD -> Record access
        Symbol* sym = symtab_find(&symbolTable, (yyvsp[-2].string), currentScope); // Record name
        if (!sym) {
             yyerrorSemantic("Record non declare");
        } else {
             char fieldAccess[256];
             snprintf(fieldAccess, sizeof(fieldAccess), "%s.%s", (yyvsp[-2].string), (yyvsp[0].string));
             insertQuadruplet(&quad_head, "=", (yyvsp[-3].expr).value, "", fieldAccess, qc++);
        }
    }
#line 1591 "natlang.tab.c"
    break;

  case 31: /* Expression: Term  */
#line 351 "natlang.y"
         { (yyval.expr) = (yyvsp[0].expr); }
#line 1597 "natlang.tab.c"
    break;

  case 32: /* Expression: Expression PLUS Term  */
#line 353 "natlang.y"
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "+", (yyvsp[-2].expr).value, (yyvsp[0].expr).value, temp, qc++);
        (yyval.expr).type = (yyvsp[-2].expr).type; 
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", temp);
    }
#line 1608 "natlang.tab.c"
    break;

  case 33: /* Expression: Expression MINUS Term  */
#line 360 "natlang.y"
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "-", (yyvsp[-2].expr).value, (yyvsp[0].expr).value, temp, qc++);
        (yyval.expr).type = (yyvsp[-2].expr).type;
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", temp);
    }
#line 1619 "natlang.tab.c"
    break;

  case 34: /* Expression: Expression MULTIPLY Term  */
#line 367 "natlang.y"
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "*", (yyvsp[-2].expr).value, (yyvsp[0].expr).value, temp, qc++);
        (yyval.expr).type = (yyvsp[-2].expr).type;
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", temp);
    }
#line 1630 "natlang.tab.c"
    break;

  case 35: /* Expression: Expression DIVIDE Term  */
#line 374 "natlang.y"
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "/", (yyvsp[-2].expr).value, (yyvsp[0].expr).value, temp, qc++);
        (yyval.expr).type = (yyvsp[-2].expr).type;
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", temp);
    }
#line 1641 "natlang.tab.c"
    break;

  case 36: /* Expression: Expression MODULO Term  */
#line 381 "natlang.y"
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "%", (yyvsp[-2].expr).value, (yyvsp[0].expr).value, temp, qc++);
        (yyval.expr).type = DATA_TYPE_NUMBER;
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", temp);
    }
#line 1652 "natlang.tab.c"
    break;

  case 37: /* Expression: Expression POWER Term  */
#line 388 "natlang.y"
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "^", (yyvsp[-2].expr).value, (yyvsp[0].expr).value, temp, qc++);
        (yyval.expr).type = DATA_TYPE_NUMBER;
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", temp);
    }
#line 1663 "natlang.tab.c"
    break;

  case 38: /* Expression: Expression LESS Term  */
#line 395 "natlang.y"
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "CMP_LT", (yyvsp[-2].expr).value, (yyvsp[0].expr).value, temp, qc++);
        (yyval.expr).type = DATA_TYPE_VERACITY;
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", temp);
    }
#line 1674 "natlang.tab.c"
    break;

  case 39: /* Expression: Expression LESSEQUAL Term  */
#line 402 "natlang.y"
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "CMP_LE", (yyvsp[-2].expr).value, (yyvsp[0].expr).value, temp, qc++);
        (yyval.expr).type = DATA_TYPE_VERACITY;
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", temp);
    }
#line 1685 "natlang.tab.c"
    break;

  case 40: /* Expression: Expression GREATER Term  */
#line 409 "natlang.y"
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "CMP_GT", (yyvsp[-2].expr).value, (yyvsp[0].expr).value, temp, qc++);
        (yyval.expr).type = DATA_TYPE_VERACITY;
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", temp);
    }
#line 1696 "natlang.tab.c"
    break;

  case 41: /* Expression: Expression GREATEREQUAL Term  */
#line 416 "natlang.y"
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "CMP_GE", (yyvsp[-2].expr).value, (yyvsp[0].expr).value, temp, qc++);
        (yyval.expr).type = DATA_TYPE_VERACITY;
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", temp);
    }
#line 1707 "natlang.tab.c"
    break;

  case 42: /* Expression: Expression EQUAL Term  */
#line 423 "natlang.y"
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "CMP_EQ", (yyvsp[-2].expr).value, (yyvsp[0].expr).value, temp, qc++);
        (yyval.expr).type = DATA_TYPE_VERACITY;
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", temp);
    }
#line 1718 "natlang.tab.c"
    break;

  case 43: /* Expression: Expression NOTEQUAL Term  */
#line 430 "natlang.y"
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "CMP_NE", (yyvsp[-2].expr).value, (yyvsp[0].expr).value, temp, qc++);
        (yyval.expr).type = DATA_TYPE_VERACITY;
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", temp);
    }
#line 1729 "natlang.tab.c"
    break;

  case 44: /* Expression: Expression AND Term  */
#line 437 "natlang.y"
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "AND", (yyvsp[-2].expr).value, (yyvsp[0].expr).value, temp, qc++);
        (yyval.expr).type = DATA_TYPE_VERACITY;
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", temp);
    }
#line 1740 "natlang.tab.c"
    break;

  case 45: /* Expression: Expression OR Term  */
#line 444 "natlang.y"
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "OR", (yyvsp[-2].expr).value, (yyvsp[0].expr).value, temp, qc++);
        (yyval.expr).type = DATA_TYPE_VERACITY;
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", temp);
    }
#line 1751 "natlang.tab.c"
    break;

  case 46: /* Expression: NOT Expression  */
#line 451 "natlang.y"
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "NOT", (yyvsp[0].expr).value, "", temp, qc++);
        (yyval.expr).type = DATA_TYPE_VERACITY;
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", temp);
    }
#line 1762 "natlang.tab.c"
    break;

  case 47: /* Term: Factor  */
#line 460 "natlang.y"
           { (yyval.expr) = (yyvsp[0].expr); }
#line 1768 "natlang.tab.c"
    break;

  case 48: /* Factor: IDENTIFIER  */
#line 465 "natlang.y"
    {
        Symbol* sym = symtab_find(&symbolTable, (yyvsp[0].string), currentScope);
        if (!sym) {
            yyerrorSemantic("Warning: Identifiant non declare");
            snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", (yyvsp[0].string));
            (yyval.expr).type = DATA_TYPE_VOID; // Unknown
        } else {
            snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", (yyvsp[0].string));
            (yyval.expr).type = sym->details.variable.dataType;
        }
    }
#line 1784 "natlang.tab.c"
    break;

  case 49: /* Factor: INTEGER  */
#line 477 "natlang.y"
    {
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%d", (yyvsp[0].int_val));
        (yyval.expr).type = DATA_TYPE_NUMBER;
    }
#line 1793 "natlang.tab.c"
    break;

  case 50: /* Factor: REAL  */
#line 482 "natlang.y"
    {
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%f", (yyvsp[0].float_val));
        (yyval.expr).type = DATA_TYPE_DECIMALNUMBER;
    }
#line 1802 "natlang.tab.c"
    break;

  case 51: /* Factor: TRUE  */
#line 487 "natlang.y"
    {
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "true");
        (yyval.expr).type = DATA_TYPE_VERACITY;
    }
#line 1811 "natlang.tab.c"
    break;

  case 52: /* Factor: FALSE  */
#line 492 "natlang.y"
    {
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "false");
        (yyval.expr).type = DATA_TYPE_VERACITY;
    }
#line 1820 "natlang.tab.c"
    break;

  case 53: /* Factor: STRING  */
#line 497 "natlang.y"
    {
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", (yyvsp[0].string));
        (yyval.expr).type = DATA_TYPE_TEXT;
    }
#line 1829 "natlang.tab.c"
    break;

  case 54: /* Factor: OPENPARENTHESES Expression CLOSEPARENTHESES  */
#line 501 "natlang.y"
                                                  { (yyval.expr) = (yyvsp[-1].expr); }
#line 1835 "natlang.tab.c"
    break;

  case 55: /* Factor: IDENTIFIER OPENSQUAREBRACKET Expression CLOSESQUAREBRACKET  */
#line 503 "natlang.y"
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "[]", (yyvsp[-3].string), (yyvsp[-1].expr).value, temp, qc++);
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", temp);
        (yyval.expr).type = DATA_TYPE_NUMBER; 
    }
#line 1846 "natlang.tab.c"
    break;

  case 56: /* Factor: MINUS Factor  */
#line 510 "natlang.y"
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "NEG", (yyvsp[0].expr).value, "", temp, qc++);
        snprintf((yyval.expr).value, sizeof((yyval.expr).value), "%s", temp);
        (yyval.expr).type = (yyvsp[0].expr).type;
    }
#line 1857 "natlang.tab.c"
    break;

  case 57: /* $@3: %empty  */
#line 523 "natlang.y"
    {
        // Start IF
        push(&stack, qc); 
        // JZ: jump if condition is false. Destination patched later.
        insertQuadruplet(&quad_head, "JZ", (yyvsp[0].expr).value, "", "???", qc++);  
        enterScope("if");
    }
#line 1869 "natlang.tab.c"
    break;

  case 58: /* $@4: %empty  */
#line 531 "natlang.y"
    {
        exitScope();
        // Else Jump
        int ifJumpIdx = pop(&stack);
        push(&stack, qc); // Push index of BR (to jump over else)
        insertQuadruplet(&quad_head, "JMP", "", "", "???", qc++);
        
        // Patch the basic IF jump (BZ) to here (start of else) 
        char patch[20];
        snprintf(patch, sizeof(patch), "%d", qc);
        updateQuadruplet(quad_head, patch, ifJumpIdx);
    }
#line 1886 "natlang.tab.c"
    break;

  case 59: /* IfStatement: IF Expression $@3 OPENBRACE Statements CLOSEBRACE $@4 ElseBlock  */
#line 544 "natlang.y"
    {
        // End of Else
        int elseJumpIdx = pop(&stack);
        char patch[20];
        snprintf(patch, sizeof(patch), "%d", qc);
        updateQuadruplet(quad_head, patch, elseJumpIdx);
    }
#line 1898 "natlang.tab.c"
    break;

  case 61: /* $@5: %empty  */
#line 556 "natlang.y"
    {
        enterScope("else");
    }
#line 1906 "natlang.tab.c"
    break;

  case 62: /* ElseBlock: ELSE $@5 OPENBRACE Statements CLOSEBRACE  */
#line 560 "natlang.y"
    {
        exitScope();
    }
#line 1914 "natlang.tab.c"
    break;

  case 63: /* $@6: %empty  */
#line 567 "natlang.y"
    {
        char* iterator = newTemp();
        insertQuadruplet(&quad_head, "MOV", (yyvsp[0].expr).value, "", iterator, qc++);
        push(&stack, qc); // Start Label
    }
#line 1924 "natlang.tab.c"
    break;

  case 65: /* LoopBody: ACTION OPENBRACE Statements CLOSEBRACE  */
#line 577 "natlang.y"
    {
        int startLabel = pop(&stack);
        char labelStr[20];
        snprintf(labelStr, sizeof(labelStr), "%d", startLabel);
        insertQuadruplet(&quad_head, "JMP", "", "", labelStr, qc++);
    }
#line 1935 "natlang.tab.c"
    break;

  case 66: /* LoopBody: OPENBRACE Statements CLOSEBRACE  */
#line 584 "natlang.y"
    {
        int startLabel = pop(&stack);
        char labelStr[20];
        snprintf(labelStr, sizeof(labelStr), "%d", startLabel);
        insertQuadruplet(&quad_head, "JMP", "", "", labelStr, qc++);
    }
#line 1946 "natlang.tab.c"
    break;

  case 67: /* $@7: %empty  */
#line 594 "natlang.y"
    {
        push(&stack, qc); // Start Label
    }
#line 1954 "natlang.tab.c"
    break;

  case 68: /* $@8: %empty  */
#line 598 "natlang.y"
    {
        // Branch if condition is false
        // Condition value is in $3.value (Expression is $3 because of WHILE and Action above ... wait counting symbols)
        // Rule: WHILE {action} Expression OPENBRACE
        // $1=WHILE, $2=Action, $3=Expression. Correct.
        // Standard Convention: (JZ, condition, , label)
        insertQuadruplet(&quad_head, "JZ", (yyvsp[-1].expr).value, "", "???", qc++);
        push(&stack, qc-1); // Push patch index
    }
#line 1968 "natlang.tab.c"
    break;

  case 69: /* WhileLoop: WHILE $@7 Expression OPENBRACE $@8 Statements CLOSEBRACE  */
#line 608 "natlang.y"
    {
        int branchIdx = pop(&stack);
        int startLabel = pop(&stack);
        
        char labelStr[20];
        snprintf(labelStr, sizeof(labelStr), "%d", startLabel);
        insertQuadruplet(&quad_head, "JMP", "", "", labelStr, qc++);
        
        // Patch Exit
        char patch[20];
        snprintf(patch, sizeof(patch), "%d", qc);
        updateQuadruplet(quad_head, patch, branchIdx);
    }
#line 1986 "natlang.tab.c"
    break;

  case 70: /* InputStatement: INPUT IDENTIFIER  */
#line 627 "natlang.y"
    {
        insertQuadruplet(&quad_head, "READ", (yyvsp[0].string), "", "", qc++);
    }
#line 1994 "natlang.tab.c"
    break;

  case 71: /* InputStatement: INPUT IDENTIFIER OPENSQUAREBRACKET Expression CLOSESQUAREBRACKET  */
#line 631 "natlang.y"
    {
        insertQuadruplet(&quad_head, "READ", (yyvsp[-3].string), (yyvsp[-1].expr).value, "", qc++);
    }
#line 2002 "natlang.tab.c"
    break;

  case 72: /* OutputStatement: OUTPUT Expression  */
#line 638 "natlang.y"
    {
        insertQuadruplet(&quad_head, "WRITE", (yyvsp[0].expr).value, "", "", qc++);
    }
#line 2010 "natlang.tab.c"
    break;


#line 2014 "natlang.tab.c"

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
      yyerror (YY_("syntax error"));
    }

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
                      yytoken, &yylval);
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


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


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
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 643 "natlang.y"



void yyerror(const char *s) {
    // Audit Requirement: File "Test", line 4, character 56: syntax error
    fprintf(stderr, "File \"%s\", line %d, character %d: %s\n", source_name, lineno, tokenColumn, s);
}

int main() {
    printf("=== Début de l'analyse syntaxique NATLANG ===\n\n");
    yyparse();
    return 0;
}
