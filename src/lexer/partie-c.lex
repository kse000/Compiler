	%{
#include <stdio.h>
#include <string.h>
#include "prtie-c.h"

#define MAX 100

char token_buffer[100][100]; 
int buf_ptr = 0;

void init_parser(){
    NON_TERMINAL[0] = 'S'; 
    NON_TERMINAL[1] = 'B'; 
    NON_TERMINAL[2] = 'I'; 
    NON_TERMINAL[3] = 'D'; 
    NON_TERMINAL[4] = 'A'; 
    nb_noter = 5;

    TER[0] = 'P';   // Program
    TER[1] = '{';   
    TER[2] = '}';   
    TER[3] = 'E';   // EndProgram
    TER[4] = 'm';   // make
    TER[5] = 'i';   // identifier
    TER[6] = 'y';   // type
    TER[7] = ';';   
    TER[8] = 'p';   // put
    TER[9] = 'v';   // value
    nb_ter = 10;

    strcpy(GRAMMAR[0], "S->P{B}E");
    strcpy(GRAMMAR[1], "B->IB");
    strcpy(GRAMMAR[2], "B->!"); // epsilon
    strcpy(GRAMMAR[3], "I->D");
    strcpy(GRAMMAR[4], "I->A");
    strcpy(GRAMMAR[5], "D->miy;");
    strcpy(GRAMMAR[6], "A->pvi;");
    nb_rule = 7;

    check_ll1();
    printf("\n=== LL(1) PARSING TABLE ===\n");
    int success = create_parsing_table();
    print_parsing_table(success);
}

void map_tokens(char *input, char *output) {
    // Maps token names to single chars
    // P=Program, E=EndProgram, m=make, p=put, y=type, v=val, i=id, {=OB, }=CB, ;=SEMI
    char *token;
    char line[MAX];
    strncpy(line, input, sizeof(line));
    
    output[0] = '\0';
    token = strtok(line, " \n");
    while(token != NULL) {
        if(strcmp(token, "TOKEN_PROG") == 0) strcat(output, "P");
        else if(strcmp(token, "TOKEN_OB") == 0) strcat(output, "{");
        else if(strcmp(token, "TOKEN_CB") == 0) strcat(output, "}");
        else if(strcmp(token, "TOKEN_ENDPROG") == 0) strcat(output, "E");
        else if(strcmp(token, "TOKEN_MAKE") == 0) strcat(output, "m");
        else if(strcmp(token, "TOKEN_ID") == 0) strcat(output, "i");
        else if(strcmp(token, "TOKEN_TYPE") == 0) strcat(output, "y");
        else if(strcmp(token, "TOKEN_SEMI") == 0) strcat(output, ";");
        else if(strcmp(token, "TOKEN_PUT") == 0) strcat(output, "p");
        else if(strcmp(token, "TOKEN_VAL") == 0) strcat(output, "v");
        token = strtok(NULL, " \n");
    }
}

void store_token(const char* t) {
    strcpy(token_buffer[buf_ptr++], t);
}

%}

%option noyywrap

%%

"Program"       { store_token("TOKEN_PROG"); }
"EndProgram"    { store_token("TOKEN_ENDPROG"); }
"make"          { store_token("TOKEN_MAKE"); }
"put"           { store_token("TOKEN_PUT"); }
"Integer"       { store_token("TOKEN_TYPE"); }
"Text"          { store_token("TOKEN_TYPE"); }
"{"             { store_token("TOKEN_OB"); }
"}"             { store_token("TOKEN_CB"); }
";"             { store_token("TOKEN_SEMI"); }
[0-9]+          { store_token("TOKEN_VAL"); }
[a-zA-Z][a-zA-Z0-9]* { store_token("TOKEN_ID"); }

[ \t\n]+        { /* Skip whitespace */ }

.               { printf("Unknown: %s\n", yytext); }

%%

int main() {
    // Process input
    yylex();
    
    // Construct single string from tokens
    char full_input[1000] = "";
    for(int i=0; i<buf_ptr; i++) {
        strcat(full_input, token_buffer[i]);
        strcat(full_input, " ");
    }
    
    char simplified[1000];
    map_tokens(full_input, simplified);
    
    init_parser();
    printf("\nSimplified Input: %s\n", simplified);
    parser_ll1(simplified);
    
    return 0;
}
