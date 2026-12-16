/*
 * File        : multiplication.c
 * Description : Schoolbook multiplication of two big numbers.
 *               Each digit of the second number is multiplied with the whole
 *               first number, shifted by its position (appended zeros),
 *               and the partial products are summed with addition().
 */
#include "apc.h"
#include <stdio.h>

int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR,Dlist **tailR)
{

	Dlist *headR1=NULL,*tailR1=NULL;
	Dlist *headR2=NULL,*tailR2=NULL;

	/* Remember the signs, then work on magnitudes only */
	int sign1=islistNegative(head1);
	int sign2=islistNegative(head2);

	if(sign1)
	{
		flag=-1;
		negative(head1);
	}
	if(sign2)
	{
		flag=-1;
		negative(head2);
	}


	Dlist *temp1=*tail1,*temp2=*tail2;
	int count=0;  /* position of the current digit of the second number */
	while(temp2)
	{
		int carry=0;
		temp1=*tail1;

		/* Multiply the current digit of the second number with every digit of the first */
		while(temp1)
		{
			//multiplication
			if(temp2->prev == NULL || temp1->prev == NULL)
			{
				if(temp2->data<0 && temp1->data<0)
				{
					temp2->data=-temp2->data;
					temp1->data=-temp1->data;
					flag=0;
				}
				else if(temp1->data<0)
				{
					temp1->data=-temp1->data;
					flag=-1;
				}
				else if(temp2->data < 0)
				{
					temp2->data=-temp2->data;
					flag =-1;
				}
			}

			int data=carry+(temp1->data * temp2->data);
			carry=0;
			carry=data/10;

			/* The first partial product goes in R1, later ones in R2 */
			if(temp2->next == NULL)
			{
				insert_at_first(&headR1,&tailR1,data%10);
			}
			else
			{
				insert_at_first(&headR2,&tailR2,data%10);
			}

			temp1=temp1->prev;
		}

		/* Leftover carry becomes the leading digit of the partial product */
		if(carry)
		{
			if(temp2->next == NULL)
				insert_at_first(&headR1, &tailR1, carry);
			else
				insert_at_first(&headR2, &tailR2, carry);
		}
		if(temp2->next != NULL)
		{
			/* Shift the partial product left by appending 'count' zeros */
			for(int i=0;i<count;i++)
				insert_at_last(&headR2,&tailR2,0);

			/* total = R1 + R2 */
			addition(&headR1,&tailR1,&headR2,&tailR2,headR,tailR);
		}
		else
		{
			/* Least significant digit: R1 already holds the first product */
			count++;
			temp2=temp2->prev;
			continue;
		}

		/* Free the old operands and move the sum into R1 for the next round */
		dl_delete_list(&headR1,&tailR1);
		dl_delete_list(&headR2,&tailR2);
		tailR1 = NULL;
		tailR2 = NULL;

		tailR1=(*tailR);
		headR1=(*headR);

		(*headR)=(*tailR)=NULL;
		count++;
		temp2=temp2->prev;
	}

	/* Hand the final total back to the caller */
	*headR=headR1;
	*tailR=tailR1;
	remove_zeros(headR);

	negative(headR);

	/* Different input signs give a negative product */
	if(sign1 != sign2)
	{
		flag=-1;
		negative(headR);
	}

	return 0;
}
