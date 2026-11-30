#include "apc.h"

static void append_quotient_digit(node **head, node **tail,int digit)
{
    if(*head==NULL && digit==0)
    {
        insert_last(head,tail,0);
        return;
    }
    if(*head != NULL || digit != 0)
    {
        insert_last(head,tail,digit);
    }
}

static void subtract_lists(node **headR,node **tailR,node *head2,node *tail2)
{
    node *resultHead=NULL;
    node *resultTail=NULL;
    node *p=*tailR;
    node *q=tail2;
    int borrow=0;
    int diff;

    // Subtract digits from right to left, applying a borrow when required.
    while(p!=NULL)
    {
       diff=p->data - borrow;
       if(q!=NULL)
       {
        diff -= q->data;
        q=q->prev;
       }
       if(diff < 0)
       {
        diff += 10;
        borrow=1;
       }
       else
       {
        borrow=0;
       }
       insert_first(&resultHead,&resultTail,diff);
       p=p->prev;
    }
    remove_pre_zeros(&resultHead);

    // Replace the current remainder with the subtraction result.
    delete_list(headR, tailR);
    *headR=resultHead;
    *tailR=resultTail;

    (void)head2;
}
void division(node *head1, node *head2, node **headR, node **tailR)
{
node *divisorTail=head2;
node *remHead=NULL;
node *remTail=NULL;
node *digitNode;

int quotientDigit;

// Reject division by zero before starting the calculation.
if(head2==NULL || (head2->data==0 && head2->next==NULL))
{
    printf("Error: Division by zero is not allowed.\n ");
    return;
}
// Find the last digit of the divisor list.
while( divisorTail->next!=NULL)
{
    divisorTail=divisorTail->next;
}

while(head1!=NULL)
{
    if(insert_last(&remHead,&remTail,head1->data)==FAILURE)
    {
        printf("Memory allocation failed.\n");
        delete_list(&remHead,&remTail);
        return;
    }
    remove_pre_zeros(&remHead); 
    quotientDigit = 0;

while(compare_list(remHead, head2)!=OPERAND2)
{
    subtract_lists(&remHead, &remTail,head2,divisorTail);
    quotientDigit++;
}
append_quotient_digit(headR,tailR, quotientDigit);
head1=head1->next;
}
remove_pre_zeros(headR);
if(*headR == NULL)
{
    insert_first(headR,tailR,0);
}
// Free all nodes used to store the temporary remainder.
digitNode=remHead;
while(digitNode != NULL)
{
    node *next = digitNode -> next;
    free(digitNode);
    digitNode=next;
}
}