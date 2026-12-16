
/*
 * File        : addition.c
 * Description : Adds two big numbers stored as digit lists.
 *               Handles every sign combination:
 *                 - different signs : subtract the smaller magnitude from the
 *                                     bigger one, result takes the bigger one's sign
 *                 - same signs      : add the magnitudes, keep the common sign
 */
#include "apc.h"
#include <stdio.h>

int addition(Dlist **head1,Dlist **tail1,Dlist **head2, Dlist **tail2, Dlist **headR,Dlist **tailR)
{
	remove_zeros(head1);
	remove_zeros(head2);

	int sign1 = islistNegative(head1);
	int sign2 = islistNegative(head2);

	/* ---- Case 1: signs differ, so this is really a subtraction ---- */
	if(sign1 != sign2)
	{
		if(islistNegative(head1))
		{
			flag=-1;
			negative(head1);
		}

		if(islistNegative(head2))
		{
			flag=-1;
			negative(head2);
		}

		if(list_swap(head1,head2) == 0)     //second number is bigger
		{
			subtraction(tail2,tail1,headR,tailR);
			if(sign2)  //result takes sign of bigger
				flag=-1;
			else
				flag=0;
		}
		else                                //first number is bigger
		{
			subtraction(tail1,tail2,headR,tailR);
			if(sign1)
				flag=-1;
			else
				flag=0;
		}
		negative(headR);
		return SUCCESS;
	}

	/* ---- Case 2: same signs, add the magnitudes ---- */
	Dlist *temp1=*tail1;
	Dlist *temp2=*tail2;
	int carry=0;

	/* Both negative: strip signs now, restore the sign on the result (flag = 1) */
	if(islistNegative(head1) && islistNegative(head2))
	{
		flag=-1;
		negative(head1);
		flag=-1;
		negative(head2);
		flag=1;
	}

	/* Add digit by digit from the least significant end */
	while(temp1 || temp2)
	{
		if(temp1 && temp2)     /* both lists still have digits */
		{
			int ndata=temp1->data + temp2->data+carry;
			carry=0;
			carry=ndata/10;
			insert_at_first(headR,tailR,ndata%10);
			temp1=temp1->prev;
			temp2=temp2->prev;
		}
		else if(temp1 && temp2==NULL)         /* only the first list has digits */
		{
			int ndata=temp1->data + carry;
			carry=0;
			carry=ndata/10;
			insert_at_first(headR,tailR,ndata%10);
			temp1=temp1->prev;
		}
		else                               /* only the second list has digits */
		{
			int ndata=temp2->data+carry;
			carry=0;
			carry=ndata/10;
			insert_at_first(headR,tailR,ndata%10);
			temp2=temp2->prev;
		}
	}

	/* Leftover carry becomes the new leading digit */
	if(carry)
		insert_at_first(headR,tailR,carry);

	/* Both inputs were negative: make the result negative */
	if(flag==1)
	{
		flag=-1;
		negative(headR);
	}

	return SUCCESS;
}
