#ifndef GRAMMAR_H
#define GRAMMAR_H
#define MAX_STACK 100

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>


#define MAX 100
#define MAX_LINES 100       
#define MAX_TOKENS_PER_LINE 100 
#define MAX_TER 20
#define MAX_NT 20

int top = 0;
int nb_ter, nb_noter, nb_rule, count; 
char FIRST[MAX][MAX], FOLLOW[MAX][MAX]; 
char TER[MAX], NON_TERMINAL[MAX], GRAMMAR[MAX][MAX], STACK[MAX];
int ll1_table[MAX][MAX];

void check_left_recursion() {
    printf("\nChecking left recursion...\n");

    for (int i = 0; i < nb_rule; i++) {
        char non_terminal = GRAMMAR[i][0];  
        char *production_rhs = GRAMMAR[i] + 3;  

        if (production_rhs[0] == non_terminal) {
            printf("Left recursion detected: %s\n", GRAMMAR[i]);
            return;
        }
    }
    printf(">> No left recursion detected.\n");
}


void removeSpaces(char *str) {
    int i, j = 0;
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ') { 
            str[j++] = str[i];
        }
    }
    str[j] = '\0'; 
}


void parser_ll1(char *STR) {
    if (STR == NULL) {
        printf("Error: Input is NULL.\n");
        return;
    }

    int i = 0, j, pos = -1, pos1 = -1, n, k;
    int foundAction = 0;

    char *input = (char *)malloc(strlen(STR) + 2);
    if (input == NULL) {
        printf("Error: Memory allocation failed.\n");
        return;
    }
    strcpy(input, STR);
    strcat(input, "#");

    STACK[++top] = '#';
    STACK[++top] = GRAMMAR[0][0];

    printf("\nParsing Process\n\n");
    printf("STACK\t\t\tINPUT\t\t\tACTION");
    printf("\n------------------------------------------------------------------------------------\n");

    while (top >= 0 && STACK[top] != '#') {
        for (j = 0; j <= top; j++) {
            printf("%c", STACK[j]);
        }
        printf("\t\t\t");

        for (j = i; input[j] != '\0'; j++) {
            printf("%c", input[j]);
        }

        foundAction = 0; 

        if (input[i] == STACK[top]) {
            printf("\t\t\tMatch: %c", STACK[top]);
            top--;
            i++;
            foundAction = 1;
        } else {
            for (j = 0; j < nb_noter; j++) {
                if (STACK[top] == NON_TERMINAL[j]) {
                    pos = j;
                    break;
                }
            }

            for (j = 0; j < nb_ter; j++) {
                if (input[i] == TER[j]) {
                    pos1 = j;
                    break;
                }
            }

            if (pos == -1 || pos1 == -1) {
                printf("\t\t\tSYNTAX ERROR: Symbol not found\n");
                break;
            }

            n = ll1_table[pos][pos1];
            if (n >= 0) {
                if (GRAMMAR[n][3] == '!') {
                    top--;
                } else {
                    top = top-1;
                    for (k = strlen(GRAMMAR[n]) - 1; k > 2; k--) {
                        if (top + 1 < MAX) {
                            STACK[++top] = GRAMMAR[n][k];
                        } else {
                            printf("\t\t\tERROR: Stack overflow\n");
                            free(input);
                            return;
                        }
                    }
                }
                printf("\t\t\tShift: %s", GRAMMAR[n]);
                foundAction = 1;
            }
        }

        if (!foundAction) {
            printf("\t\t\tSYNTAX ERROR: No action found\n");
            break;
        }
        printf("\n");
    }

    for (j = 0; j <= top; j++) {
        printf("%c", STACK[j]);
    }
    printf("\t\t");

    for (j = i; input[j] != '\0'; j++) {
        printf("%c", input[j]);
    }

    printf("\n");

    if (STACK[top] == '#' && input[i] == '#') {
        printf("\nParsing Successful\n");
    } else {
        printf("\nSyntax Error\n");
    }

    free(input); 
    while (top >= 0) {
        STACK[top--] = '\0';
    }
}

int contains_char(char *arr, char ch) {
    int i;
    for (i = 0; arr[i] != '\0'; i++) {
        if (arr[i] == ch) {
            return 1;  
        }
    }
    return 0;  
}

void print_grammar() {
    printf("Grammar :\n");
    for (int i = 0; i < nb_rule; i++) {
        printf("%s\n",GRAMMAR[i]);
    }
}

void compute_first(char *arr, char ch) {
    int i;
    if (!isupper(ch)) {
        if (!contains_char(arr, ch)) {
            arr[count++] = ch;
            arr[count] = '\0';
        }
    } else {
        for (i = 0; i < nb_rule; i++) {
            if (ch == GRAMMAR[i][0]) {
                if (GRAMMAR[i][3] == '!') {
                    if (!contains_char(arr, GRAMMAR[i][3])) {
                        arr[count++] = GRAMMAR[i][3];
                        arr[count] = '\0';
                    }
                } else {
                    compute_first(arr, GRAMMAR[i][3]);
                }
            }
        }
    }
}

void compute_follow(char arr[], char ch) {
    int i, j, k, l, fl = 1, flag = 1;
    if (ch == GRAMMAR[0][0]) {
        if (!contains_char(arr, '#')) {
            arr[count++] = '#';
            arr[count] = '\0';
        }
    }
    for (i = 0; i < nb_rule; i++) {
        for (j = 3; GRAMMAR[i][j] != '\0' && flag == 1; j++) {
            if (ch == GRAMMAR[i][j]) {
                flag = 0;
                if (GRAMMAR[i][j + 1] != '\0' && isupper(GRAMMAR[i][j + 1])) {
                    for (k = 0; k < nb_noter; k++) {
                        if (NON_TERMINAL[k] == GRAMMAR[i][j + 1]) { // Corrected logic
                            
                        }
                    }
                    // REWRITING LOOP CLEANLY
                    // Actually the logic is complex, let's copy carefully but fixing variable names
                     for (k = 0; k < nb_noter; k++) {
                        if (NON_TERMINAL[k] == GRAMMAR[i][j + 1]) { // Corrected logic
                            for (l = 0; FIRST[k][l] != '\0'; l++) {
                                if (FIRST[k][l] != '\0' && FIRST[k][l] != '!' && !contains_char(arr, FIRST[k][l])) {
                                    arr[count++] = FIRST[k][l];
                                    arr[count] = '\0';
                                }
                                if (FIRST[k][l] == '!') {
                                    fl = 0;
                                }
                            }
                            break;
                        }
                    }
                }
                else if (GRAMMAR[i][j + 1] != '\0' && !isupper(GRAMMAR[i][j + 1])) {
                    if (!contains_char(arr, GRAMMAR[i][j + 1])) {
                         arr[count++] = GRAMMAR[i][j + 1];
                         arr[count] = '\0';
                    }
                }
                if ((GRAMMAR[i][j + 1] == '\0' || fl == 0) && GRAMMAR[i][0] != ch) {
                    fl = 1;
                    compute_follow(arr, GRAMMAR[i][0]);
                }
            }
        }
    }
}


void print_first() {
    int i, j;
    char arr[MAX];
    for (i = 0; i < nb_noter; i++) {
        arr[0] = '\0';
        count = 0; 
        compute_first(arr, NON_TERMINAL[i]);  
        for (j = 0; arr[j] != '\0'; j++) {
            FIRST[i][j] = arr[j]; 
        }
        FIRST[i][j] = '\0'; 
    }
    printf("\n*************** FIRST SETS ***************\n\n");
    for (i = 0; i < nb_noter; i++) {
        printf("FIRST( %c ): { ", NON_TERMINAL[i]);
        for (j = 0; FIRST[i][j + 1] != '\0'; j++) {
            printf(" %c,", FIRST[i][j]);
        }
        printf(" %c }", FIRST[i][j]);
        printf("\n");
    }
}

void print_follow() {
    int i, j;
    char arr[MAX];
    for (i = 0; i < nb_noter; i++) {
        arr[0] = '\0';
        count = 0;  
        compute_follow(arr, NON_TERMINAL[i]);  
        for (j = 0; arr[j] != '\0'; j++) {
            FOLLOW[i][j] = arr[j];  
        }
        FOLLOW[i][j] = '\0'; 
    }
    printf("\n*************** FOLLOW SETS ***************\n\n");
    for (i = 0; i < nb_noter; i++) {
        printf("FOLLOW( %c ): { ", NON_TERMINAL[i]);
        for (j = 0; FOLLOW[i][j + 1] != '\0'; j++) {
            printf(" %c,", FOLLOW[i][j]);
        }
        printf(" %c }", FOLLOW[i][j]);
        printf("\n");
    }
}

void check_factorization() {
    printf("\nChecking factorization...\n");
    for (int i = 0; i < nb_rule; i++) {
        for (int j = i + 1; j < nb_rule; j++) {
            if (GRAMMAR[i][0] == GRAMMAR[j][0] && GRAMMAR[i][3] == GRAMMAR[j][3]) {
                printf("Rules %s and %s need factorization.\n", GRAMMAR[i], GRAMMAR[j]);
            }
        }
    }
}

void check_intersection() {
    printf("\nChecking intersection of FIRST sets... \n");

    for (int i = 0; i < nb_noter; i++) { 
        printf("\nNon-terminal : %c\n", NON_TERMINAL[i]);

        char first_sets[MAX][MAX] = {{'\0'}}; 
        int p_count = 0; 

        for (int j = 0; j < nb_rule; j++) {
            if (GRAMMAR[j][0] == NON_TERMINAL[i]) { 
                char temp_first[MAX] = {'\0'};
                int k = 3; 
                while (GRAMMAR[j][k] != '\0') {
                    if (GRAMMAR[j][k] != '!') {  
                        if (isupper(GRAMMAR[j][k])) {
                            // Find index of NonTerminal
                            int idx = -1;
                            for(int m=0; m<nb_noter; m++) if(NON_TERMINAL[m] == GRAMMAR[j][k]) idx=m;
                            if(idx != -1) strncat(temp_first, FIRST[idx], 1); // Simplification: taking 1 char
                        } else {
                            strncat(temp_first, &GRAMMAR[j][k], 1);
                        }
                        break;  
                    }
                }
                strcpy(first_sets[p_count++], temp_first);
            }
        }

        int conflict = 0;
        for (int p = 0; p < p_count; p++) {
            for (int q = p + 1; q < p_count; q++) {
                for (int k = 0; first_sets[p][k] != '\0'; k++) {
                    if (strchr(first_sets[q], first_sets[p][k]) != NULL) {
                        printf("Conflict detected between productions %c -> %s and %c -> %s\n", 
                               NON_TERMINAL[i], GRAMMAR[q]+3, NON_TERMINAL[i], first_sets[p]);
                        conflict = 1;
                        break;
                    }
                }
                if (conflict) break;
            }
            if (conflict) break;
        }

        if (!conflict) {
            printf(">> No conflict found for %c.\n", NON_TERMINAL[i]);
        }
    }
}

int create_parsing_table() {
    for(int i = 0; i < MAX; i++) {
        for(int j = 0; j < MAX; j++) {
            ll1_table[i][j] = -1;
        }
    }

    for(int i = 0; i < nb_rule; i++) {
        char non_terminal = GRAMMAR[i][0];
        int index_nt = -1;
        
        for(int k = 0; k < nb_noter; k++) {
            if(NON_TERMINAL[k] == non_terminal) {
                index_nt = k;
                break;
            }
        }    
        if(index_nt == -1) continue;
        if(strlen(GRAMMAR[i]) == 4 && GRAMMAR[i][3] == '!') {         
            for(int k = 0; k < strlen(FOLLOW[index_nt]); k++) {
                char next_sym = FOLLOW[index_nt][k];
                for(int l = 0; l < nb_ter; l++) {
                    if(TER[l] == next_sym) {
                        ll1_table[index_nt][l] = i;
                        break;
                    }
                }
            }
            continue;
        }

        char first_symbol = GRAMMAR[i][3];
        
        if(!isupper(first_symbol)) {
            for(int k = 0; k < nb_ter; k++) {
                if(TER[k] == first_symbol) {
                    ll1_table[index_nt][k] = i;
                    break;
                }
            }
        } 
        else {
            int first_nt_index = -1;
            for(int k = 0; k < nb_noter; k++) {
                if(NON_TERMINAL[k] == first_symbol) {
                    first_nt_index = k;
                    break;
                }
            }
            
            for(int k = 0; k < strlen(FIRST[first_nt_index]); k++) {
                char terminal = FIRST[first_nt_index][k];
                for(int l = 0; l < nb_ter; l++) {
                    if(TER[l] == terminal) {
                        ll1_table[index_nt][l] = i;
                        break;
                    }
                }
            }
        }
    }
    return 1;
}

void print_parsing_table(int success) {
    if(!success) {
        printf("\nGrammar is not LL(1)\n");
        return;
    }
    
    printf("\n*************** LL(1) PARSING TABLE ***************\n\n");
    printf("    ");
    for(int i = 0; i < nb_ter; i++) {
        printf("%c  ", TER[i]);
    }
    printf("\n");
    
    for(int i = 0; i < nb_noter; i++) {
        printf("%c   ", NON_TERMINAL[i]);
        for(int j = 0; j < nb_ter; j++) {
            if(ll1_table[i][j] == -1) {
                printf("-  ");
            } else {
                printf("%d  ", ll1_table[i][j]);
            }
        }
        printf("\n");
    }
}

void check_ll1() {
    check_left_recursion();
    check_factorization();
    print_first();  
    print_follow();
    check_intersection();
}

#endif
