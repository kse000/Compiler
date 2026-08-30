#include <stddef.h>  // for NULL

#ifndef TABLE_SYMBOLE_H
#define TABLE_SYMBOLE_H

#include <stdbool.h>

// Définition des catégories de symboles
typedef enum {
    VARIABLE_SYMBOL,
    CONSTANT_SYMBOL,
    FUNCTION_SYMBOL,
    RECORD_SYMBOL,      
    TABLE_SYMBOL,      
    TUPLE_SYMBOL, 
    KEYWORD_SYMBOL
} SymbolCategory;

// Définition des types de données
typedef enum {
    DATA_TYPE_TEXT,          
    DATA_TYPE_NUMBER,        
    DATA_TYPE_DECIMALNUMBER,
    DATA_TYPE_DOUBLENUMBER,  
    DATA_TYPE_LETTER,        
    DATA_TYPE_VERACITY,      
    DATA_TYPE_RECORD,        
    DATA_TYPE_TABLE,         
    DATA_TYPE_TUPLE,         
    DATA_TYPE_VOID 
} DataType;

// Définition des types de retour pour les fonctions
// typedef enum {
//     RETURN_TEXT,
//     RETURN_NUMBER,
//     RETURN_DEIMALNUMBER,
//     RETURN_DOUBLENUMBER,
//     RETURN_VERACITY,
//     RETURN_LETTER,
//     RETURN_VOID,
// } ReturnType;





// Définition de la portée
typedef struct Scope {
    char* name;
    struct Scope* parentScope;
    int scopeId;
} Scope;

// Définition de la structure des symboles
typedef struct Symbol {
    char* name;
    SymbolCategory category;
    union {
        struct {
            DataType dataType;
            bool isParameter;
            char* value;
        } variable;
        struct {
            DataType dataType;
            bool isParameter;
            char* value;
        } constant;
        struct {
            DataType returnType;
            int paramCount;
            struct Symbol* parameters;  // Linked list of parameters
        } function;
        struct {
            struct Symbol* fields;  // Linked list of field symbols
            int fieldCount;
        } record;
        struct {
            DataType elementType;
            int size;
            char** values;
        } table;
        struct {
            int size;
            DataType types[10];
            int typeCount;     
            char** values;
        } tuple;
        struct {
            char* keywordValue;
        } keyword;  
    } details;
    struct Scope* scope;
    struct Symbol* next;
} Symbol;

// Définition de la table des symboles
typedef struct {
    Symbol* variables;    
    Symbol* constants;    
    Symbol* functions;     
    Symbol* records;      
    Symbol* tables;         
    Symbol* tuples;         
    Symbol* keywords;     
    int totalSize;          
} SymbolTable;

// Prototypes des fonctions
const char* symbol_value(Symbol* symbol);
void symbol_set_value(Symbol* symbol, const char* value);
void symbol_set_type(Symbol* symbol, DataType newType);
DataType symbol_type(Symbol* symbol);
Scope* scope_create(char* scopeName, int scopeId, Scope* parentScope);
Symbol* symbol_create(char* name, SymbolCategory category, Scope* scope,
                      bool isParameter, DataType dataType, DataType returnType, char* value);
void symtab_insert(SymbolTable* table, Symbol* symbol);
Symbol* symtab_find(SymbolTable* table, char* name, Scope* scope);
void symtab_insert_if_absent(SymbolTable* table, char* name, SymbolCategory category, Scope* scope);
void symtab_dump(SymbolTable* table);


#endif // TABLE_SYMBOLE_H
