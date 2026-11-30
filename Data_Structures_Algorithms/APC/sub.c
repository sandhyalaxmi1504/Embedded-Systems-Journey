#include "apc.h"

void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
int diff;
int borrow=0;
// Process digits from right to left until the first operand is finished.
while(tail1!=NULL)
{
    diff=tail1->data-borrow;
     // Subtract the matching digit when the second operand has one.
    if(tail2!=NULL)
    {
       diff=diff-tail2->data;
        tail2=tail2->prev;
    }
      // Borrow from the next digit if the difference is negative.
    if(diff<0)
    {
        diff=diff+10;
        borrow=1;
    }
    else
    {
        borrow=0;
    }
    insert_first(headR,tailR,diff);
    tail1=tail1->prev;

}
// Remove extra zeros at the beginning of the result.
remove_pre_zeros(headR);
}
