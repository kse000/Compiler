%{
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

%}

%union {
    int int_val;
    float float_val;
    char string[256];
    struct {
        int type;       // Mapped to DataType
        char value[256];
    } expr;
}

/* Keywords for program structure */
%token PROGRAM ENDPROGRAM

/* Keywords for declaration */
%token MAKE PUT

/* Keywords for data types */
%token TEXT INTEGER_TYPE REAL_TYPE BOOL

/* Keywords for structured types */
%token RECORD ARRAY GROUP OF

/* Keywords for control structures */
%token IF ELSE REPEAT FROM TO ACTION WHILE

/* Keywords for I/O */
%token INPUT OUTPUT

/* Boolean literals */
%token TRUE FALSE

/* Operators */
%token POWER EQUAL NOTEQUAL LESS LESSEQUAL GREATER GREATEREQUAL
%token PLUS MINUS MULTIPLY DIVIDE MODULO

/* Logical operators */
%token AND OR NOT

/* Delimiters */
%token OPENPARENTHESES CLOSEPARENTHESES
%token OPENBRACE CLOSEBRACE
%token OPENSQUAREBRACKET CLOSESQUAREBRACKET
%token COMMA SEMICOLON PERIOD

/* Literals and identifiers */
%token <float_val> REAL  /* Used directly in lexer */
%token <int_val> INTEGER /* Used directly in lexer */
%token <string> STRING IDENTIFIER

/* Comments handled in Lexer */
%token COMMENT

/* Precedence */
%left OR
%left AND
%right NOT
%left EQUAL NOTEQUAL
%left LESS GREATER LESSEQUAL GREATEREQUAL
%left PLUS MINUS
%left MULTIPLY DIVIDE MODULO
%right POWER

/* Semantic Types */
%type <int_val> Type
%type <expr> Expression Term Factor SimpleType

%%

Program:
    PROGRAM OPENBRACE 
    {
        // Init logic
        // Global variables are 0-initialized in C.
        globalScope = scope_create("global", 0, NULL);
        currentScope = globalScope;
        symtab_insert_if_absent(&symbolTable, "true", CONSTANT_SYMBOL, globalScope);
        symtab_insert_if_absent(&symbolTable, "false", CONSTANT_SYMBOL, globalScope);
    }
    Statements CLOSEBRACE ENDPROGRAM
    {
        printf("\n=== Analyse syntaxique terminée avec succès ===\n");
        printf("\n=== Table des Symboles ===\n");
        symtab_dump(&symbolTable);
        printf("\n=== Code Intermediaire (Quadruplets) ===\n");
        printAllQuadruplets(quad_head);
    }
    | PROGRAM ENDPROGRAM
    {
        printf("\n=== Programme vide analysé avec succès ===\n");
    }
    ;

Statements:
    /* empty */
    | Statements Statement
    ;

Statement:
    Declaration SEMICOLON
    | Assignment SEMICOLON
    | IfStatement
    | ForLoop
    | WhileLoop
    | InputStatement SEMICOLON
    | OutputStatement SEMICOLON
    | COMMENT
    ;

/* --- DECLARATIONS --- */

Declaration:
    MAKE IDENTIFIER Type
    {
        Symbol* sym = symtab_find(&symbolTable, $2, currentScope);
        if (sym != NULL) {
            char error[256];
            snprintf(error, sizeof(error), "Variable '%s' deja declaree dans cette portee", $2);
            yyerrorSemantic(error);
        } else {
            // Natlang: Type is $3, Identifier is $2
            sym = symbol_create($2, VARIABLE_SYMBOL, currentScope, 0, $3, DATA_TYPE_VOID, NULL);
            if (sym) {
                symtab_insert(&symbolTable, sym);
                printf("Variable '%s' declaree (type: %d)\n", $2, $3);
            }
        }
    }
    | MAKE IDENTIFIER Type EQUAL Expression
    {
        Symbol* sym = symtab_find(&symbolTable, $2, currentScope);
        if (sym != NULL) {
            char error[256];
            snprintf(error, sizeof(error), "Constante '%s' deja declaree dans cette portee", $2);
            yyerrorSemantic(error);
        } else {
            // Une constante a besoin de sa valeur au moment de la declaration.
            sym = symbol_create($2, CONSTANT_SYMBOL, currentScope, 0, $3, DATA_TYPE_VOID, $5.value);
            if (sym) {
                symtab_insert(&symbolTable, sym);
                printf("Constante '%s' declaree (type: %d)\n", $2, $3);
            }
        }
    }
    | MAKE IDENTIFIER RECORD 
    {
        currentRecord = symbol_create($2, RECORD_SYMBOL, currentScope, 0, DATA_TYPE_RECORD, DATA_TYPE_VOID, NULL);
        if (currentRecord) {
            symtab_insert(&symbolTable, currentRecord);
            printf("Record '%s' declare\n", $2);
        }
    }
    OPENBRACE RecordFields CLOSEBRACE
    {
        currentRecord = NULL;
    }
    | MAKE IDENTIFIER ARRAY OPENSQUAREBRACKET INTEGER CLOSESQUAREBRACKET OF Type
    {
        // Array declaration: MAKE ID ARRAY [SIZE] OF Type
        Symbol* array = symbol_create($2, TABLE_SYMBOL, currentScope, 0, $8, DATA_TYPE_VOID, NULL);
        if (array) {
            array->details.table.size = $5;
            array->details.table.values = NULL;

            symtab_insert(&symbolTable, array);
            printf("Array '%s' déclaré (taille: %d, type: %d)\n", $2, $5, $8);
        }
    }
    | MAKE IDENTIFIER GROUP OF Type
    {
        Symbol* group = symbol_create($2, TUPLE_SYMBOL, currentScope, 0, DATA_TYPE_VOID, DATA_TYPE_VOID, NULL);
        if (group) {
             symtab_insert(&symbolTable, group);
        }
    }
    ;

Type:
    SimpleType { $$ = $1.type; }
    ;

SimpleType:
    TEXT { $$.type = DATA_TYPE_TEXT; }
    | INTEGER_TYPE { $$.type = DATA_TYPE_NUMBER; }
    | REAL_TYPE { $$.type = DATA_TYPE_DECIMALNUMBER; }
    | BOOL { $$.type = DATA_TYPE_VERACITY; }
    ;

RecordFields:
    IDENTIFIER Type
    {
        if (currentRecord) {
            currentRecord->details.record.fieldCount++;
            Symbol* field = symbol_create($1, VARIABLE_SYMBOL, currentScope, 0, $2, DATA_TYPE_VOID, NULL);
            field->next = currentRecord->details.record.fields;
            currentRecord->details.record.fields = field;
        }
    }
    | RecordFields COMMA IDENTIFIER Type
    {
         if (currentRecord) {
            currentRecord->details.record.fieldCount++;
            Symbol* field = symbol_create($3, VARIABLE_SYMBOL, currentScope, 0, $4, DATA_TYPE_VOID, NULL);
            field->next = currentRecord->details.record.fields;
            currentRecord->details.record.fields = field;
        }
    }
    ;

/* --- ASSIGNMENTS --- */

Assignment:
    PUT Expression IDENTIFIER
    {
        // PUT Expr IDENT -> IDENT = Expr
        Symbol* sym = symtab_find(&symbolTable, $3, currentScope);
        if (!sym) {
            yyerrorSemantic("Variable non declaree");
        } else {
             // Type Check
             if (sym->details.variable.dataType != $2.type && sym->details.variable.dataType != DATA_TYPE_VOID) {
                 // warning
             }
             // Symbol table stores metadata only; runtime values belong to memory/stack.
             insertQuadruplet(&quad_head, "=", $2.value, "", $3, qc++);
        }
    }
    | PUT Expression IDENTIFIER OPENSQUAREBRACKET Expression CLOSESQUAREBRACKET
    {
        // PUT Expr IDENT [ Index ] -> IDENT[Index] = Expr
        Symbol* sym = symtab_find(&symbolTable, $3, currentScope);
        if (!sym) {
            yyerrorSemantic("Array non declare");
        } else {
             char indexStr[20];
             snprintf(indexStr, sizeof(indexStr), "%s", $5.value);
             insertQuadruplet(&quad_head, "[]=", $2.value, indexStr, $3, qc++);
        }
    }
    | PUT Expression IDENTIFIER PERIOD IDENTIFIER
    {
        // PUT Expr IDENT . FIELD -> Record access
        Symbol* sym = symtab_find(&symbolTable, $3, currentScope); // Record name
        if (!sym) {
             yyerrorSemantic("Record non declare");
        } else {
             char fieldAccess[256];
             snprintf(fieldAccess, sizeof(fieldAccess), "%s.%s", $3, $5);
             insertQuadruplet(&quad_head, "=", $2.value, "", fieldAccess, qc++);
        }
    }
    ;

/* --- EXPRESSIONS --- */

Expression:
    Term { $$ = $1; }
    | Expression PLUS Term
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "+", $1.value, $3.value, temp, qc++);
        $$.type = $1.type; 
        snprintf($$.value, sizeof($$.value), "%s", temp);
    }
    | Expression MINUS Term
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "-", $1.value, $3.value, temp, qc++);
        $$.type = $1.type;
        snprintf($$.value, sizeof($$.value), "%s", temp);
    }
    | Expression MULTIPLY Term
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "*", $1.value, $3.value, temp, qc++);
        $$.type = $1.type;
        snprintf($$.value, sizeof($$.value), "%s", temp);
    }
    | Expression DIVIDE Term
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "/", $1.value, $3.value, temp, qc++);
        $$.type = $1.type;
        snprintf($$.value, sizeof($$.value), "%s", temp);
    }
    | Expression MODULO Term
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "%", $1.value, $3.value, temp, qc++);
        $$.type = DATA_TYPE_NUMBER;
        snprintf($$.value, sizeof($$.value), "%s", temp);
    }
    | Expression POWER Term
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "^", $1.value, $3.value, temp, qc++);
        $$.type = DATA_TYPE_NUMBER;
        snprintf($$.value, sizeof($$.value), "%s", temp);
    }
    | Expression LESS Term
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "CMP_LT", $1.value, $3.value, temp, qc++);
        $$.type = DATA_TYPE_VERACITY;
        snprintf($$.value, sizeof($$.value), "%s", temp);
    }
    | Expression LESSEQUAL Term
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "CMP_LE", $1.value, $3.value, temp, qc++);
        $$.type = DATA_TYPE_VERACITY;
        snprintf($$.value, sizeof($$.value), "%s", temp);
    }
    | Expression GREATER Term
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "CMP_GT", $1.value, $3.value, temp, qc++);
        $$.type = DATA_TYPE_VERACITY;
        snprintf($$.value, sizeof($$.value), "%s", temp);
    }
    | Expression GREATEREQUAL Term
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "CMP_GE", $1.value, $3.value, temp, qc++);
        $$.type = DATA_TYPE_VERACITY;
        snprintf($$.value, sizeof($$.value), "%s", temp);
    }
    | Expression EQUAL Term
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "CMP_EQ", $1.value, $3.value, temp, qc++);
        $$.type = DATA_TYPE_VERACITY;
        snprintf($$.value, sizeof($$.value), "%s", temp);
    }
    | Expression NOTEQUAL Term
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "CMP_NE", $1.value, $3.value, temp, qc++);
        $$.type = DATA_TYPE_VERACITY;
        snprintf($$.value, sizeof($$.value), "%s", temp);
    }
    | Expression AND Term
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "AND", $1.value, $3.value, temp, qc++);
        $$.type = DATA_TYPE_VERACITY;
        snprintf($$.value, sizeof($$.value), "%s", temp);
    }
    | Expression OR Term
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "OR", $1.value, $3.value, temp, qc++);
        $$.type = DATA_TYPE_VERACITY;
        snprintf($$.value, sizeof($$.value), "%s", temp);
    }
    | NOT Expression
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "NOT", $2.value, "", temp, qc++);
        $$.type = DATA_TYPE_VERACITY;
        snprintf($$.value, sizeof($$.value), "%s", temp);
    }
    ;

Term:
    Factor { $$ = $1; }
    ;

Factor:
    IDENTIFIER
    {
        Symbol* sym = symtab_find(&symbolTable, $1, currentScope);
        if (!sym) {
            yyerrorSemantic("Warning: Identifiant non declare");
            snprintf($$.value, sizeof($$.value), "%s", $1);
            $$.type = DATA_TYPE_VOID; // Unknown
        } else {
            snprintf($$.value, sizeof($$.value), "%s", $1);
            $$.type = sym->details.variable.dataType;
        }
    }
    | INTEGER
    {
        snprintf($$.value, sizeof($$.value), "%d", $1);
        $$.type = DATA_TYPE_NUMBER;
    }
    | REAL
    {
        snprintf($$.value, sizeof($$.value), "%f", $1);
        $$.type = DATA_TYPE_DECIMALNUMBER;
    }
    | TRUE
    {
        snprintf($$.value, sizeof($$.value), "true");
        $$.type = DATA_TYPE_VERACITY;
    }
    | FALSE
    {
        snprintf($$.value, sizeof($$.value), "false");
        $$.type = DATA_TYPE_VERACITY;
    }
    | STRING
    {
        snprintf($$.value, sizeof($$.value), "%s", $1);
        $$.type = DATA_TYPE_TEXT;
    }
    | OPENPARENTHESES Expression CLOSEPARENTHESES { $$ = $2; }
    | IDENTIFIER OPENSQUAREBRACKET Expression CLOSESQUAREBRACKET
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "[]", $1, $3.value, temp, qc++);
        snprintf($$.value, sizeof($$.value), "%s", temp);
        $$.type = DATA_TYPE_NUMBER; 
    }
    | MINUS Factor
    {
        char* temp = newTemp();
        insertQuadruplet(&quad_head, "NEG", $2.value, "", temp, qc++);
        snprintf($$.value, sizeof($$.value), "%s", temp);
        $$.type = $2.type;
    }
    ;

/* --- CONTROL STRUCTURES --- */

IfStatement:
    // IF Expression { Statements } ELSE { Statements }
    IF Expression 
    {
        // Start IF
        push(&stack, qc); 
        // JZ: jump if condition is false. Destination patched later.
        insertQuadruplet(&quad_head, "JZ", $2.value, "", "???", qc++);  
        enterScope("if");
    }
    OPENBRACE Statements CLOSEBRACE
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
    ElseBlock
    {
        // End of Else
        int elseJumpIdx = pop(&stack);
        char patch[20];
        snprintf(patch, sizeof(patch), "%d", qc);
        updateQuadruplet(quad_head, patch, elseJumpIdx);
    }
    ;

ElseBlock:
    /* empty */
    | ELSE 
    {
        enterScope("else");
    }
    OPENBRACE Statements CLOSEBRACE
    {
        exitScope();
    }
    ;

ForLoop:
    REPEAT FROM Expression
    {
        char* iterator = newTemp();
        insertQuadruplet(&quad_head, "MOV", $3.value, "", iterator, qc++);
        push(&stack, qc); // Start Label
    }
    TO Expression LoopBody
    ;

LoopBody:
    ACTION OPENBRACE Statements CLOSEBRACE
    {
        int startLabel = pop(&stack);
        char labelStr[20];
        snprintf(labelStr, sizeof(labelStr), "%d", startLabel);
        insertQuadruplet(&quad_head, "JMP", "", "", labelStr, qc++);
    }
    | OPENBRACE Statements CLOSEBRACE
    {
        int startLabel = pop(&stack);
        char labelStr[20];
        snprintf(labelStr, sizeof(labelStr), "%d", startLabel);
        insertQuadruplet(&quad_head, "JMP", "", "", labelStr, qc++);
    }
    ;

WhileLoop:
    WHILE 
    {
        push(&stack, qc); // Start Label
    }
    Expression OPENBRACE 
    {
        // Branch if condition is false
        // Condition value is in $3.value (Expression is $3 because of WHILE and Action above ... wait counting symbols)
        // Rule: WHILE {action} Expression OPENBRACE
        // $1=WHILE, $2=Action, $3=Expression. Correct.
        // Standard Convention: (JZ, condition, , label)
        insertQuadruplet(&quad_head, "JZ", $3.value, "", "???", qc++);
        push(&stack, qc-1); // Push patch index
    }
    Statements CLOSEBRACE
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
    ;

/* --- I/O --- */

InputStatement:
    INPUT IDENTIFIER
    {
        insertQuadruplet(&quad_head, "READ", $2, "", "", qc++);
    }
    | INPUT IDENTIFIER OPENSQUAREBRACKET Expression CLOSESQUAREBRACKET
    {
        insertQuadruplet(&quad_head, "READ", $2, $4.value, "", qc++);
    }
    ;

OutputStatement:
    OUTPUT Expression
    {
        insertQuadruplet(&quad_head, "WRITE", $2.value, "", "", qc++);
    }
    ;

%%


void yyerror(const char *s) {
    // Audit Requirement: File "Test", line 4, character 56: syntax error
    fprintf(stderr, "File \"%s\", line %d, character %d: %s\n", source_name, lineno, tokenColumn, s);
}

int main() {
    printf("=== Début de l'analyse syntaxique NATLANG ===\n\n");
    yyparse();
    return 0;
}
