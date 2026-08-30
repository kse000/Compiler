#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "quadruplets.h"

static void copy_field(char dest[20], const char *src) {
    if (!src) {
        dest[0] = '\0';
        return;
    }
    strncpy(dest, src, 19);
    dest[19] = '\0';
}

quadruplet * createQuadruplet(char op[20], char op1[20], char op2[20], char r[20], int pos) {
    quadruplet *quad = (quadruplet *)malloc(sizeof(quadruplet));
    if (!quad) {
        fprintf(stderr, "FATAL: Memory allocation failed for Quadruplet\n");
        exit(1);
    }
    copy_field(quad->operation, op);
    copy_field(quad->operand_1, op1);
    copy_field(quad->operand_2, op2);
    copy_field(quad->result, r);
    quad->qc = pos;
    quad->next = NULL;
    return quad;
}

void insertQuadruplet(quadruplet **head, char op[], char op1[], char op2[], char r[], int pos) {
    quadruplet *newQuad = (quadruplet *)malloc(sizeof(quadruplet));
    if (!newQuad) {
        fprintf(stderr, "FATAL: Memory allocation failed for Quadruplet\n");
        exit(1);
    }

    // SECURITY: bounded copies for fixed-size fields.
    copy_field(newQuad->operation, op);
    copy_field(newQuad->operand_1, op1);
    copy_field(newQuad->operand_2, op2);
    copy_field(newQuad->result, r);
    
    newQuad->qc = pos;
    newQuad->next = NULL;

    if (*head == NULL) {
        *head = newQuad;
    } else {
        // Traverse to the end (Fixing the REVERSE order bug)
        quadruplet *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newQuad;
    }
}

void updateQuadruplet(quadruplet * quad, char br[20], int pos) {
    quadruplet *q = quad;
    if (q == NULL)
    {
        return;
    }
    while (q != NULL)
    {
        if (q->qc == pos)
        {
            copy_field(q->result, br);
            return;
        }
        q = q->next;
    }
    
    
}

void addQuadruplet(quadruplet ** head, quadruplet * quad, int pos) {
    if (quad == NULL)
    {
        return;
    }
    if (head != NULL)
    {
        quad->qc = pos;
        quad->next = *head;
    }
    *head = quad;
}

void printAllQuadruplets(quadruplet * head) {
    quadruplet * quad;
    quad = head;
    printf("\n ------------------------ AFFICHAGE QUADRUPLETS --------------------------\n");
    printf("-------------------------------------------------- \n \n");
    if (quad == NULL) {
        printf("\t \t LISTE DE QUADRUPLETS VIDE. \n \n");
    }
    while (quad != NULL)
    {
        printf("\t %d - ( %s , %s , %s , %s ) \n",quad->qc,quad->operation,quad->operand_1,quad->operand_2,quad->result);
        quad = quad->next;
    }
    printf("-------------------------------------------------- \n \n");
}
