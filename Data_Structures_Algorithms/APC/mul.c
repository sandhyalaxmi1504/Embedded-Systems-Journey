#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{

node *headTemp=NULL;
node *tailTemp=NULL;
node *temp1;
node *temp2;
node *p;
node *q;
node *headSum=NULL;
node *tailSum=NULL;

int carry , mul, shift=0;
// Multiply by each digit of the second operand, from right to left.
while(tail2!=NULL)
{
    temp1=tail1;
    temp2=tail2;
    carry=0;

    // Clear the temporary list before building the next partial product.
    delete_list(&headTemp, &tailTemp);
 
      // Multiply the current digit by every digit of the first operand.
    while(temp1!=NULL)
    {
          // Multiply digits and add the carry from the previous step.
        mul=temp1->data * temp2->data + carry;
        insert_first(&headTemp,&tailTemp,mul%10);
        carry=mul/10;

        temp1=temp1->prev;
    }
    if(carry>0)
    {
        insert_first(&headTemp,&tailTemp,carry);
    }
     // Append zeros to shift the partial product to its place value.
    for (int i = 0; i < shift; i++) 
    { 
        insert_last(&headTemp, &tailTemp, 0);
     }
    delete_list(&headSum, &tailSum);

         p = *tailR;
         q = tailTemp;
          carry=0;

        while(p!=NULL || q!=NULL || carry!=0)
        {
            int sum=carry;
            if(p!=NULL)
            {
                sum+=p->data;
                p=p->prev;
            }
            if(q!=NULL)
            {
                sum+=q->data;
                q=q->prev;
            }
            insert_first(&headSum, &tailSum,sum%10);
            carry=sum/10;
        }
        delete_list(headR, tailR);
        p=headSum;
        while(p!=NULL)
        {
            insert_last(headR, tailR, p->data);
            p=p->next;
        }
            
        
    
    tail2=tail2->prev;
    shift++;
}
delete_list(&headTemp,&tailTemp);
delete_list(&headSum, &tailSum);
// Remove leading zeros from the final product.
remove_pre_zeros(headR);
}
