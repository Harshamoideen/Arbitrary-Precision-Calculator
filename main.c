/*
 *           ----- HARSHA -- 26015_168 -- 26015A ------
 * 
 * Description : Arbitrary Precision Calculator (APC).
 *               Usage : ./APC.out <operand1> <operator> <operand2>
 *               Operators : +  -  x  /
 *               Example   : ./APC.out 123456789123456789 x 987654321
 *               Operands may be negative and may be larger than any built-in
 *               integer type because they are stored digit by digit.
 */

#include <stdio.h> 
#include <string.h>
#include "apc.h"

int main(int argc, char *argv[])
{

	/* Lists for operand 1, operand 2 and the result */
	Dlist *head1=NULL, *tail1=NULL;
	Dlist *head2=NULL, *tail2=NULL; 
	Dlist *headR=NULL,*tailR=NULL;

	int ret=0;
	/* Validate the number of arguments */
	if(argc != 4)
	{
		fprintf(stderr, "Usage: %s <operand1> <operator> <operand2>\n",argv[0]);
		fprintf(stderr,"Operators: + - x /\n");
		return FAILURE;
	}
	/* The operator must be exactly one known character */
	if((strlen(argv[2]) !=1 )|| (strchr("+-x/",argv[2][0])==NULL))
	{
		fprintf(stderr,"Invalid operator '%s' \n",argv[2]);
		return FAILURE;
	}

	char operator=argv[2][0];
	/* Convert both operands to digit lists, rejecting bad input */
	if(digit_to_list(&head1,&tail1,&head2,&tail2,argv)==FAILURE)
	{
		fprintf(stderr,"Invalid inputs\n");
		ret=1;
		goto cleanup;
	}
	switch (operator)
	{
		case '+':
			/* call the function to perform the addition operation */
			addition(&head1,&tail1,&head2,&tail2,&headR,&tailR);
			print_list(headR);
			break;
		case '-':	
			{
				/* call the function to perform the subtraction operation */
				int sign1=islistNegative(&head1);
				int sign2=islistNegative(&head2);
				if(sign1 != sign2)
				{
					flag=-1;
					if(sign1)
						negative(&head1);
					else
						negative(&head2);

					addition(&head1,&tail1,&head2,&tail2,&headR,&tailR);
					flag = sign1 ? -1:0;
					negative(&headR);
				}
				else
				{
					if(sign1 && sign2)
					{
						flag=-1;
						negative(&head1);
						flag=-1;
						negative(&head2);
					}
					if(list_swap(&head1,&head2) == 0)  //list2 is big
					{
						flag=-1;
						subtraction(&tail2,&tail1,&headR,&tailR);
					}
					else
					{
						subtraction(&tail1,&tail2,&headR,&tailR);
					}

				}
				if(sign1 && sign2)
				{
					flag=-1;
					negative(&headR);
				}
				print_list(headR);
				break;
			}
		case 'x':	
			/* call the function to perform the multiplication operation */
			multiplication(&head1,&tail1,&head2,&tail2,&headR,&tailR);
			print_list(headR);
			break;
		case '/':	
			/* call the function to perform the division operation */
			if(division(&head1,&head2,&tail2,&headR,&tailR)==SUCCESS)
				print_list(headR);
			else
				ret=1;  // division by zero 
			break;
		default:
			printf("Invalid Input:-( Try again...\n");
			ret=1;
	}

cleanup:
	/* Free all three lists before exiting */
	dl_delete_list(&head1,&tail1);
	dl_delete_list(&head2,&tail2);
	dl_delete_list(&headR,&tailR);

	return ret;
}
