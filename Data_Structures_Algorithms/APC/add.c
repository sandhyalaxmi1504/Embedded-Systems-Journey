#include "apc.h"


// Add two numbers by processing digits from right to left.
void addition(node *tail1, node *tail2,
              node **headR, node **tailR)
{
    int sum, carry = 0;

    // Add digits while both operands still have digits.
    while (tail1 != NULL && tail2 != NULL)
    {
        sum = tail1->data + tail2->data + carry;

        // Keep the ones digit and carry the tens digit.
        if (sum > 9)
        {
            carry = 1;
            sum = sum % 10;
        }
        else
        {
            carry = 0;
        }

        insert_first(headR, tailR, sum);

        tail1 = tail1->prev;
        tail2 = tail2->prev;
    }
 // Process any remaining digits in the first operand.
    while (tail1 != NULL)
    {
        sum = tail1->data + carry;

        if (sum > 9)
        {
            carry = 1;
            sum = sum % 10;
        }
        else
        {
            carry = 0;
        }

        insert_first(headR, tailR, sum);

        tail1 = tail1->prev;
    }
// Process any remaining digits in the second operand.
    while (tail2 != NULL)
    {
        sum = tail2->data + carry;

        if (sum > 9)
        {
            carry = 1;
            sum = sum % 10;
        }
        else
        {
            carry = 0;
        }

        insert_first(headR, tailR, sum);

        tail2 = tail2->prev;
    }
// Add the final carry if one remains.
    if (carry)
    {
        insert_first(headR, tailR, carry);
    }
}
