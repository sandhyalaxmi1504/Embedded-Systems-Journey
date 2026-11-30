#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL;

     // Check the number of arguments, operator, and operand digits.
     if(cla_validation(argc,argv)==FAILURE)
	 {
		return FAILURE;
	 }
    // Create 2 lists of operands
    create_list(argv[1],&head1,&tail1);
	create_list(argv[3],&head2,&tail2);
    // Remove pre zeros
     remove_pre_zeros(&head1);
	 remove_pre_zeros(&head2);

	 printf("First operand: ");
	 print_list(head1);

	 printf("Second operand: ");
	 print_list(head2);

	 // Save the operator and track whether subtraction produces a negative result.
    char oper = argv[2][0];
	int negative=0;

	// Call the function that matches the requested arithmetic operation.
    switch(oper)
    {
	case '+':
	    addition(tail1, tail2, &headR, &tailR);
	    break;

	case '-':
	// Compare operands so subtraction starts with the larger number.
	        int result=compare_list(head1, head2);
			if(result==SAME)
			{
				insert_first(&headR,&tailR,0);
			}
			else if(result==OPERAND1)
			{
				subtraction(tail1,tail2,&headR,&tailR);
			}
			else
			{
				negative=1;
	            subtraction(tail2,tail1,&headR,&tailR);
			}
	    break;

	case 'x':
	case 'X':
	case '*':
	      multiplication(tail1,tail2,&headR,&tailR);
	    break;

	case '/':     // Division returns the integer quotient.
	     division(head1,head2,&headR,&tailR);
	    break;

	default:
	    printf("Invalid operator\n");
		break;
    }
	if(headR!=NULL)
	{
		printf("Result: ");
		if(negative)
		{
			printf("-");
		}
		print_list(headR);
	}
	delete_list(&head1,&tail1);
	delete_list(&head2,&tail2);
	delete_list(&headR,&tailR);

	return SUCCESS;
}

