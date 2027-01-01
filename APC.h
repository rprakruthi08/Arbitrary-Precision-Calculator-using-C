#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct apc
{
    int data;
    struct apc *prev;
    struct apc *next;
} APC;

/* utility functions */
void free_list(APC *head);
int print_list(APC *head);
int getlen(APC *head);
int insert_last(APC **head, APC **tail, int data);
int insert_first(APC **head, APC **tail, int data);

/* arithmetic operations */
int add(APC **tail1, APC **tail2, APC **headr, APC **tailr);
int sub(APC **tail1, APC **tail2, APC **headr, APC **tailr);
int mul(APC **tail1, APC **tail2, APC **headr, APC **tailr);
int divi(APC **tail1, APC **tail2,
         APC **head1, APC **head2,
         APC **headr, APC **tailr);

/* compare */
int comp(APC **tail1, APC **tail2, int len1, int len2);

#endif