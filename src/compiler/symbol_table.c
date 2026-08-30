#include "symbol_table.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

const char* symbol_value(Symbol* symbol) {
    if (!symbol) {
        fprintf(stderr, "Error: Symbol is NULL, cannot retrieve value.\n");
        return NULL;
    }

    switch (symbol->category) {
        case VARIABLE_SYMBOL:
            return symbol->details.variable.value;

        case CONSTANT_SYMBOL:
            return symbol->details.constant.value;

        default:
            fprintf(stderr, "Error: This symbol category does not have a value.\n");
            return NULL;
    }
}

void symbol_set_value(Symbol* symbol, const char* value) {
    if (symbol == NULL || value == NULL) return;
    (void)value;
    
    switch (symbol->category) {
        case VARIABLE_SYMBOL:
            // Variable values live in runtime memory (stack/activation records), not in the symbol table.
            break;
            
        case CONSTANT_SYMBOL:
            if (symbol->details.constant.value == NULL) {
                // First assignment allowed
                symbol->details.constant.value = strdup(value);
            } else {
                // REQUIREMENT: Constants cannot be modified
                fprintf(stderr, "Erreur Semantique: Impossible de modifier une constante ('%s')\n", symbol->name);
            }
            break;
            
        default:
            break;
    }
}

void symbol_set_type(Symbol* symbol, DataType newType) {
    if (!symbol) {
        fprintf(stderr, "Error: Symbol is NULL, cannot set type.\n");
        return;
    }

    switch (symbol->category) {
        case VARIABLE_SYMBOL:
            symbol->details.variable.dataType = newType;
            break;

        case CONSTANT_SYMBOL:
            symbol->details.constant.dataType = newType;
            break;

        case FUNCTION_SYMBOL:
            symbol->details.function.returnType = newType;
            break;

        case TABLE_SYMBOL:
            symbol->details.table.elementType = newType;
            break;

       case TUPLE_SYMBOL:
            symbol->details.tuple.size = 0;
            symbol->details.tuple.typeCount = 0;
            for (int i = 0; i < 10; i++) {
                symbol->details.tuple.types[i] = DATA_TYPE_VOID;
            }
            break;

        default:
            fprintf(stderr, "Error: Unknown symbol category, cannot set type.\n");
    }
}

DataType symbol_type(Symbol* symbol) {
    if (!symbol) {
        return DATA_TYPE_VOID;
    }

    switch (symbol->category) {
        case VARIABLE_SYMBOL:
            return symbol->details.variable.dataType;

        case CONSTANT_SYMBOL:
            return symbol->details.constant.dataType;

        case FUNCTION_SYMBOL:
            return symbol->details.function.returnType;

        case TABLE_SYMBOL:
            return symbol->details.table.elementType;

        case TUPLE_SYMBOL:
            return DATA_TYPE_TUPLE;

        case RECORD_SYMBOL:
            return DATA_TYPE_RECORD;

        default:
            return DATA_TYPE_VOID;
    }
}

Scope* scope_create(char* scopeName, int scopeId, Scope* parentScope) {
    Scope* scope = (Scope*)malloc(sizeof(Scope));
    if (!scope) {
        perror("Erreur d'allocation pour la portée");
        exit(EXIT_FAILURE);
    }
    scope->name = strdup(scopeName);
    scope->scopeId = scopeId;
    scope->parentScope = parentScope;
    return scope;
}

Symbol* symbol_create(char* name, SymbolCategory category, Scope* scope,
                      bool isParameter, DataType dataType, DataType returnType, char* value) {
    Symbol* newSymbol = (Symbol*)malloc(sizeof(Symbol));
    if (!newSymbol) {
        perror("Erreur d'allocation pour le symbole");
        exit(EXIT_FAILURE);
    }

    newSymbol->name = strdup(name);
    newSymbol->category = category;
    newSymbol->scope = scope;
    newSymbol->next = NULL;

    switch (category) {
        case VARIABLE_SYMBOL:
            newSymbol->details.variable.isParameter = isParameter;
            newSymbol->details.variable.dataType = dataType;
            newSymbol->details.variable.value = value ? strdup(value) : NULL;
            break;

        case CONSTANT_SYMBOL:
            newSymbol->details.constant.isParameter = isParameter;
            newSymbol->details.constant.dataType = dataType;
            newSymbol->details.constant.value = value ? strdup(value) : NULL;
            break;

        case FUNCTION_SYMBOL:
            newSymbol->details.function.returnType = returnType;
            newSymbol->details.function.paramCount = 0;
            newSymbol->details.function.parameters = NULL;
            break;

        case RECORD_SYMBOL:
            newSymbol->details.record.fields = NULL;
            newSymbol->details.record.fieldCount = 0;
            break;

        case TABLE_SYMBOL:
            newSymbol->details.table.elementType = dataType;
            newSymbol->details.table.size = 0;
            break;

        case TUPLE_SYMBOL:
            newSymbol->details.tuple.size = 0;
            //newSymbol->details.tuple.elementType = dataType;
            break;

        case KEYWORD_SYMBOL:
            newSymbol->details.keyword.keywordValue = value ? strdup(value) : NULL;
            break;

        default:
            fprintf(stderr, "Error: Unknown symbol category.\n");
            free(newSymbol->name);
            free(newSymbol);
            return NULL;
    }

    return newSymbol;
}

void symtab_insert(SymbolTable* table, Symbol* symbol) {
    if (!table || !symbol) {
        fprintf(stderr, "Table ou symbole invalide\n");
        return;
    }

    Symbol** list = NULL;

    switch (symbol->category) {
        case VARIABLE_SYMBOL:
            list = &(table->variables);
            break;
        case CONSTANT_SYMBOL:
            list = &(table->constants);
            break;
        case FUNCTION_SYMBOL:
            list = &(table->functions);
            break;
        case RECORD_SYMBOL:
            list = &(table->records);
            break;
        case TABLE_SYMBOL:
            list = &(table->tables);
            break;
        case TUPLE_SYMBOL:
            list = &(table->tuples);
            break;
        case KEYWORD_SYMBOL:
            list = &(table->keywords);
            break;
        default:
            fprintf(stderr, "Catégorie de symbole inconnue\n");
            return;
    }

    if (list) {
        symbol->next = *list;
        *list = symbol;
        table->totalSize++;
    }
}

Symbol* symtab_find(SymbolTable* table, char* name, Scope* scope) {
    if (!table || !name) {
        return NULL;
    }

    while (scope) {
        Symbol* categories[] = {
            table->variables,
            table->constants,
            table->functions,
            table->records,
            table->tables,
            table->tuples,
            table->keywords
        };

        for (int i = 0; i < 7; i++) {
            Symbol* current = categories[i];
            while (current) {
                if (strcmp(current->name, name) == 0 && current->scope == scope) {
                    return current;
                }
                current = current->next;
            }
        }
        scope = scope->parentScope;
    }
    return NULL;
}

void symtab_insert_if_absent(SymbolTable* table, char* name, SymbolCategory category, Scope* scope) {
    Symbol* existingSymbol = symtab_find(table, name, scope);
    if (existingSymbol) {
        fprintf(stderr, "Erreur : Le symbole '%s' existe déjà dans la portée '%s'\n", name, scope->name);
        return;
    }

    Symbol* newSymbol = symbol_create(name, category, scope, false, DATA_TYPE_NUMBER, DATA_TYPE_VOID, NULL);
    symtab_insert(table, newSymbol);
}

void symtab_dump(SymbolTable* table) {
    if (!table) {
        fprintf(stderr, "Error: Symbol table is NULL.\n");
        return;
    }

    printf("\n");
    printf("================== SYMBOL TABLE ==================\n");
    printf("Total Symbols: %d\n\n", table->totalSize);

    // Print Variables avec portée
    printf("--- VARIABLES ---\n");
    Symbol* current = table->variables;
    if (!current) {
        printf("  (none)\n");
    }
    while (current) {
        printf("  Name: %-15s | Scope: %-20s | Type: %-15s | Value: %s\n",
               current->name,
               current->scope ? current->scope->name : "NULL",
               (current->details.variable.dataType == DATA_TYPE_TEXT) ? "Text" :
               (current->details.variable.dataType == DATA_TYPE_NUMBER) ? "Number" :
               (current->details.variable.dataType == DATA_TYPE_DECIMALNUMBER) ? "DecimalNumber" :
               (current->details.variable.dataType == DATA_TYPE_DOUBLENUMBER) ? "DoubleNumber" :
               (current->details.variable.dataType == DATA_TYPE_LETTER) ? "Letter" :
               (current->details.variable.dataType == DATA_TYPE_VERACITY) ? "Veracity" : "Unknown",
               "(runtime)");
        current = current->next;
    }

    // Print Constants avec portée
    printf("\n--- CONSTANTS ---\n");
    current = table->constants;
    if (!current) {
        printf("  (none)\n");
    }
    while (current) {
        printf("  Name: %-15s | Scope: %-20s | Type: %-15s | Value: %s\n",
               current->name,
               current->scope ? current->scope->name : "NULL",
               (current->details.constant.dataType == DATA_TYPE_TEXT) ? "Text" :
               (current->details.constant.dataType == DATA_TYPE_NUMBER) ? "Number" :
               (current->details.constant.dataType == DATA_TYPE_DECIMALNUMBER) ? "DecimalNumber" :
               (current->details.constant.dataType == DATA_TYPE_DOUBLENUMBER) ? "DoubleNumber" :
               (current->details.constant.dataType == DATA_TYPE_LETTER) ? "Letter" :
               (current->details.constant.dataType == DATA_TYPE_VERACITY) ? "Veracity" : "Unknown",
               current->details.constant.value ? current->details.constant.value : "NULL");
        current = current->next;
    }

    // Print Functions avec portée
    printf("\n--- FUNCTIONS ---\n");
    current = table->functions;
    if (!current) {
        printf("  (none)\n");
    }
    while (current) {
        printf("  Name: %-15s | Scope: %-20s | Return Type: %-15s | Params: %d\n",
               current->name,
               current->scope ? current->scope->name : "NULL",
               (current->details.function.returnType == DATA_TYPE_VOID) ? "Void" :
               (current->details.function.returnType == DATA_TYPE_NUMBER) ? "Number" :
               (current->details.function.returnType == DATA_TYPE_TEXT) ? "Text" : "Unknown",
               current->details.function.paramCount);
        current = current->next;
    }

    // Print Records avec portée et champs
    printf("\n--- RECORDS ---\n");
    current = table->records;
    if (!current) {
        printf("  (none)\n");
    }
    while (current) {
        printf("  Record: %-15s | Scope: %-20s | Fields: %d\n",
               current->name,
               current->scope ? current->scope->name : "NULL",
               current->details.record.fieldCount);
        
        // Afficher tous les champs du record
        Symbol* field = current->details.record.fields;
        while (field) {
            printf("    -> Field: %-12s | Type: %-15s\n",
                   field->name,
                   (field->details.variable.dataType == DATA_TYPE_TEXT) ? "Text" :
                   (field->details.variable.dataType == DATA_TYPE_NUMBER) ? "Number" :
                   (field->details.variable.dataType == DATA_TYPE_DECIMALNUMBER) ? "DecimalNumber" :
                   (field->details.variable.dataType == DATA_TYPE_DOUBLENUMBER) ? "DoubleNumber" :
                   (field->details.variable.dataType == DATA_TYPE_LETTER) ? "Letter" :
                   (field->details.variable.dataType == DATA_TYPE_VERACITY) ? "Veracity" : "Unknown");
            field = field->next;
        }
        
        current = current->next;
    }

    // Print Tables avec portée
    printf("\n--- TABLES ---\n");
    current = table->tables;
    if (!current) {
        printf("  (none)\n");
    }
    while (current) {
        printf("  Table: %-15s | Scope: %-20s | Element Type: %-15s | Size: %d\n",
               current->name,
               current->scope ? current->scope->name : "NULL",
               (current->details.table.elementType == DATA_TYPE_TEXT) ? "Text" :
               (current->details.table.elementType == DATA_TYPE_NUMBER) ? "Number" :
               (current->details.table.elementType == DATA_TYPE_DECIMALNUMBER) ? "DecimalNumber" :
               (current->details.table.elementType == DATA_TYPE_LETTER) ? "Letter" : "Unknown",
               current->details.table.size);

        if (current->details.table.values != NULL) {
            for (int i = 0; i < current->details.table.size; i++) {
                 if (current->details.table.values[i] != NULL) {
                     printf("    -> [%d] = %s\n", i, current->details.table.values[i]);
                 } else {
                     printf("    -> [%d] = (empty)\n", i);
                 }
            }
        }

        current = current->next;
    }

    // Print Tuples avec portée et types
    printf("\n--- TUPLES ---\n");
    current = table->tuples;
    if (!current) {
        printf("  (none)\n");
    }
    while (current) {
        printf("  Tuple: %-15s | Scope: %-20s | Types: (",
               current->name,
               current->scope ? current->scope->name : "NULL");
        
        // Afficher tous les types du tuple
        for (int i = 0; i < current->details.tuple.typeCount; i++) {
            const char* typeName = 
                (current->details.tuple.types[i] == DATA_TYPE_TEXT) ? "Text" :
                (current->details.tuple.types[i] == DATA_TYPE_NUMBER) ? "Number" :
                (current->details.tuple.types[i] == DATA_TYPE_DECIMALNUMBER) ? "DecimalNumber" :
                (current->details.tuple.types[i] == DATA_TYPE_DOUBLENUMBER) ? "DoubleNumber" :
                (current->details.tuple.types[i] == DATA_TYPE_LETTER) ? "Letter" :
                (current->details.tuple.types[i] == DATA_TYPE_VERACITY) ? "Veracity" : "Unknown";
            
            printf("%s", typeName);
            if (i < current->details.tuple.typeCount - 1) {
                printf(", ");
            }
        }
        printf(")\n");
        
        if (current->details.tuple.values != NULL) {
            for (int i = 0; i < current->details.tuple.size; i++) {
                 if (current->details.tuple.values[i] != NULL) {
                     printf("    -> [%d] = %s\n", i, current->details.tuple.values[i]);
                 } else {
                     printf("    -> [%d] = (empty)\n", i);
                 }
            }
        }
        current = current->next;
    }

    // Print Keywords avec portée
    printf("\n--- KEYWORDS ---\n");
    current = table->keywords;
    if (!current) {
        printf("  (none)\n");
    }
    while (current) {
        printf("  Keyword: %-15s | Scope: %-20s | Value: %s\n",
               current->name,
               current->scope ? current->scope->name : "NULL",
               current->details.keyword.keywordValue ? current->details.keyword.keywordValue : "NULL");
        current = current->next;
    }

    printf("\n==================================================\n\n");
}
