#include "apc.h"


// Helper function definitions for the APC project.
// Insert one digit at the beginning of a doubly linked list.
int insert_first(node **head, node **tail, int data)
{
     // Allocate memory for the new digit node.
    node *new=malloc(sizeof(node));
    if(new==NULL)
    {
        return FAILURE;
    }
    new->data=data;
    new->prev=NULL;
    new->next=*head;
    // If the list is empty, the new node is both head and tail.
    if(*head==NULL)
    {
        *head=new;
        *tail=new;
    }
    else
    {
        (*head)->prev=new;
        *head=new;
    }
    return SUCCESS;
}
// Insert one digit at the end of a doubly linked list.
int insert_last(node **head,node **tail, int data)
{
    node *new=malloc(sizeof(node));
    if(new==NULL)
    {
        return FAILURE;
    }
    new->data=data;
    new->next=NULL;
    new->prev=*tail;
    if(*tail==NULL)
    {
        *head=new;
        *tail=new;
    }
    else
    {
        (*tail)->next=new;
        *tail=new;
    }
    return SUCCESS;
}
// Print the digits from the head to the tail.
void print_list(node *head)
{
    if(head==NULL)
    {
        printf("List is empty\n");
        return;
    }
    while(head!=NULL)
    {
        printf("%d",head->data);
        head=head->next;
    }
    printf("\n");
}
// Count the number of digit nodes in a list.
int list_len(node *head)
{
    int count=0;
    while(head!=NULL)
    {
        count++;
        head=head->next;
    }
    return count;
}
// Free every node in a list and reset its head and tail pointers.
int delete_list(node **head, node **tail)
{
    node *temp;
    while(*head!=NULL)
    {
        temp=*head;
        *head=(*head)->next;
        free(temp);
    }
    *tail=NULL;
    return SUCCESS;
}
// Remove leading zeros while keeping at least one digit in the list.
void remove_pre_zeros(node **head)
{
    if(*head==NULL)
    {
        return;
    }
    while((*head)->data==0 && (*head)->next!=NULL)
    {
        node *temp=*head;
        *head=(*head)->next;
        (*head)->prev=NULL;
        free(temp);
    }
}
// Convert a validated numeric string into a linked list of digits.
void create_list(char *opr, node **head, node **tail)
{
    int i;
    for(i=0;opr[i]!='\0';i++)
    {
        if(insert_last(head, tail,opr[i]-'0')==FAILURE)
        {
            printf("Memory allocation failed\n");
            delete_list(head,tail);
            return;
        }
    }
}
// Validate argument count, operator, and digits in both operands.
int cla_validation(int argc, char *argv[])
{
    int i;
    if(argc!=4)
    {
        printf("Usage: ./apc operand1 operator operand2\n");
        return FAILURE;
    }
    // Accept only the supported single-character arithmetic operators.
    if(strlen(argv[2])!=1 ||
        (argv[2][0]!='+' && 
         argv[2][0]!='-' &&
         argv[2][0]!='x' &&
         argv[2][0]!='X' && 
         argv[2][0] != '*' &&
         argv[2][0]!='/'))
    {
        printf("Invalid operator\n");
        return FAILURE;
    }
    if(argv[1][0]=='\0' || argv[3][0]=='\0')
    {
        printf("Operands cannot be empty\n");
        return FAILURE;
    }
    // Check that every character in the first operand is a digit.
    for(i=0;argv[1][i]!='\0';i++)
    {
        if(argv[1][i] <'0' || argv[1][i]>'9')
        {
            printf("Invalid first operand\n");
            return FAILURE;
        }
    }
// Check that every character in the second operand is a digit.
    for(i=0;argv[3][i]!='\0';i++)
    {
        if(argv[3][i] <'0' || argv[3][i]>'9')
        {
            printf("Invalid second operand\n");
            return FAILURE;
        }
    }
    
    return SUCCESS;
}
int compare_list(node *head1, node *head2)
{
    int len1=list_len(head1);
    int len2=list_len(head2);
    if(len1>len2)
    {
        return OPERAND1;
    }
    else if(len2>len1)
    {
        return OPERAND2;
    }
      // If lengths match, compare corresponding digits from left to right.
    while(head1!=NULL && head2!=NULL)
    {
        if(head1->data > head2->data)
        {
            return OPERAND1;
        }
        if(head2->data > head1->data)
        {
            return OPERAND2;
        }
        head1=head1->next;
        head2=head2->next;
    }
    return SAME;
}