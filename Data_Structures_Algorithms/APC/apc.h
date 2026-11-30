#ifndef APC_H
// Prevent this header from being included more than once.
#define APC_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>


#define SUCCESS		1        // Operation completed successfully.
#define FAILURE		0          // Operation failed.

#define SAME		0        // Both operands have equal values.
#define OPERAND1	1        // First operand is larger.
#define OPERAND2	2       // Second operand is larger.
 
// Each node stores one digit and links to the previous and next digits.
typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
}node;

// Arithmetic operation function declarations.
void addition(node *tail1, node *tail2, node **headR, node **tailR);
void subtraction(node *tail1, node *tail2, node **headR, node **tailR);
void multiplication(node *tail1, node *tail2, node **headR, node **tailR);
void division(node *head1, node *head2, node **headR, node **tailR);


// Helper function declarations for input and linked-list handling.
int cla_validation(int argc, char *argv[]);
void create_list(char *opr, node **head, node **tail);

int insert_first(node **head, node **tail, int data);
int insert_last(node **head, node **tail, int data);
int delete_list(node **head, node **tail);
void print_list(node *head);

int compare_list(node *head1, node *head2);
int list_len(node *head);
void remove_pre_zeros(node **head);



#endif
