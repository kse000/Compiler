%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "natlang.tab.h"


int ColoumNum=0;
int lineno=1;
int tokenColumn=1;
extern const char *source_name;

%}

ALPHA [a-zA-Z]
DIGIT [0-9]
ALPHANUM {ALPHA}|{DIGIT}|_
identifier {ALPHA}{ALPHANUM}*
DELIM ([ \t])
REAL_NUM (([0-9]*\.{DIGIT}+)|({DIGIT}+\.[0-9]*))
INTEGER_NUM {DIGIT}+

/* Keywords for program structure */
PROGRAM "Program"
ENDPROGRAM "EndProgram"

/* Keywords for declaration */
MAKE "make"
PUT "put"

/* Keywords for data types */
TEXT "Text"
INTEGER_TYPE "Integer"
REAL_TYPE "Real"
BOOL "Bool"

/* Keywords for structured types */
RECORD "record"
ARRAY "Array"
GROUP "Group"
OF "of"

/* Keywords for control structures */
IF "if"
ELSE "else"
REPEAT "repeat"
FROM "from"
TO "to"
ACTION "action"
WHILE "while"

/* Keywords for I/O */
INPUT "Input"
OUTPUT "Output"

/* Boolean literals */
TRUE "true"
FALSE "false"

/* Operators */
POWER "**"
EQUAL "="
NOTEQUAL "!="
LESS "<"
LESSEQUAL "<="
GREATER ">"
GREATEREQUAL ">="
PLUS \+
MINUS -
MULTIPLY \*
DIVIDE \/
MODULO "%"

/* Logical operators */
AND "AND"
OR "OR"
NOT "NOT"

/* Delimiters */
LINEBREAK "\n"|"\r\n"|"\r"
OPENPARENTHESES "("
CLOSEPARENTHESES ")"
OPENBRACE "{"
CLOSEBRACE "}"
COMMA ","
SEMICOLON ";"
PERIOD "."
OPENSQUAREBRACKET "["
CLOSESQUAREBRACKET "]"

/* Comments */
SINGLELINE_COMMENT "#"[^\n\r]*
MULTILINE_COMMENT "#["([^\]]|"]"[^#])*"]#"

/* String literals */
STRING \"[^\"]*\"

%%

{LINEBREAK} {
    lineno++;
    ColoumNum=0;
}

{SINGLELINE_COMMENT} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return COMMENT;
}

{MULTILINE_COMMENT} {
    tokenColumn = ColoumNum + 1;
    for(int i = 0; i < yyleng; i++) {
        if(yytext[i] == '\n') {
            lineno++;
            ColoumNum = 0;
        } else {
            ColoumNum++;
        }
    }
    return COMMENT;
}

{PROGRAM} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return PROGRAM;
}

{ENDPROGRAM} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return ENDPROGRAM;
}

{MAKE} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return MAKE;
}

{PUT} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return PUT;
}

{TEXT} {
    tokenColumn = ColoumNum + 1;
    strcpy(yylval.string, "Text");
    ColoumNum += yyleng;
    return TEXT;
}

{INTEGER_TYPE} {
    tokenColumn = ColoumNum + 1;
    strcpy(yylval.string, "Integer");
    ColoumNum += yyleng;
    return INTEGER_TYPE;
}

{REAL_TYPE} {
    tokenColumn = ColoumNum + 1;
    strcpy(yylval.string, "Real");
    ColoumNum += yyleng;
    return REAL_TYPE;
}

{BOOL} {
    tokenColumn = ColoumNum + 1;
    strcpy(yylval.string, "Bool");
    ColoumNum += yyleng;
    return BOOL;
}

{RECORD} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return RECORD;
}

{ARRAY} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return ARRAY;
}

{GROUP} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return GROUP;
}

{OF} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return OF;
}

{IF} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return IF;
}

{ELSE} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return ELSE;
}

{REPEAT} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return REPEAT;
}

{FROM} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return FROM;
}

{TO} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return TO;
}

{ACTION} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return ACTION;
}

{WHILE} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return WHILE;
}

{INPUT} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return INPUT;
}

{OUTPUT} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return OUTPUT;
}

{TRUE} {
    tokenColumn = ColoumNum + 1;
    strcpy(yylval.string, "true");
    ColoumNum += yyleng;
    return TRUE;
}

{FALSE} {
    tokenColumn = ColoumNum + 1;
    strcpy(yylval.string, "false");
    ColoumNum += yyleng;
    return FALSE;
}

{AND} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return AND;
}

{OR} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return OR;
}

{NOT} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return NOT;
}

{POWER} {
    tokenColumn = ColoumNum + 1;
    strcpy(yylval.string, yytext);
    ColoumNum += yyleng;
    return POWER;
}

{PLUS} {
    tokenColumn = ColoumNum + 1;
    strcpy(yylval.string, yytext);
    ColoumNum += yyleng;
    return PLUS;
}

{MINUS} {
    tokenColumn = ColoumNum + 1;
    strcpy(yylval.string, yytext);
    ColoumNum += yyleng;
    return MINUS;
}

{MULTIPLY} {
    tokenColumn = ColoumNum + 1;
    strcpy(yylval.string, yytext);
    ColoumNum += yyleng;
    return MULTIPLY;
}

{DIVIDE} {
    tokenColumn = ColoumNum + 1;
    strcpy(yylval.string, yytext);
    ColoumNum += yyleng;
    return DIVIDE;
}

{MODULO} {
    tokenColumn = ColoumNum + 1;
    strcpy(yylval.string, yytext);
    ColoumNum += yyleng;
    return MODULO;
}

{EQUAL} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return EQUAL;
}

{NOTEQUAL} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return NOTEQUAL;
}

{LESSEQUAL} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return LESSEQUAL;
}

{GREATEREQUAL} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return GREATEREQUAL;
}

{LESS} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return LESS;
}

{GREATER} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return GREATER;
}

{OPENPARENTHESES} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return OPENPARENTHESES;
}

{CLOSEPARENTHESES} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return CLOSEPARENTHESES;
}

{OPENBRACE} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return OPENBRACE;
}

{CLOSEBRACE} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return CLOSEBRACE;
}

{OPENSQUAREBRACKET} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return OPENSQUAREBRACKET;
}

{CLOSESQUAREBRACKET} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return CLOSESQUAREBRACKET;
}

{COMMA} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return COMMA;
}

{SEMICOLON} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return SEMICOLON;
}

{PERIOD} {
    tokenColumn = ColoumNum + 1;
    ColoumNum += yyleng;
    return PERIOD;
}

{REAL_NUM} {
    tokenColumn = ColoumNum + 1;
    yylval.float_val = atof(yytext);
    ColoumNum += yyleng;
    return REAL;
}

{INTEGER_NUM} {
    tokenColumn = ColoumNum + 1;
    yylval.int_val = atoi(yytext);
    ColoumNum += yyleng;
    return INTEGER;
}

{STRING} {
    tokenColumn = ColoumNum + 1;
    // SECURITY: Safe string copy with bounds check
    strncpy(yylval.string, yytext, 255);
    yylval.string[255] = '\0'; // Ensure null termination
    ColoumNum += yyleng;
    return STRING;
}

{identifier} {
    tokenColumn = ColoumNum + 1;
    // SECURITY: Safe string copy for identifiers
    if (yyleng > 255) {
         printf("Erreur: Identifiant trop long a la ligne %d (max 255)\n", lineno);
         // Truncate
         strncpy(yylval.string, yytext, 255);
         yylval.string[255] = '\0';
    } else {
         strncpy(yylval.string, yytext, 255);
         yylval.string[255] = '\0';
    }
    ColoumNum += yyleng;
    return IDENTIFIER;
}

[ \t]+ { 
    ColoumNum += yyleng;
    /* skip whitespace */ 
}

. {
    tokenColumn = ColoumNum + 1;
    printf("File \"%s\", line %d, character %d: lexical error\n", 
           source_name, lineno, tokenColumn);
    ColoumNum += yyleng;
}

%%

int yywrap() {
    return 1;
}
