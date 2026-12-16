/*
 * File        : subtraction.c
 * Description : Computes |first| - |second| digit by digit with borrow.
 *               The caller must make sure |first| >= |second| (see list_swap).
 *               The sign of the result is applied by the caller.
 */
#include <stdio.h>
#include <string.h>
#include "apc.h"

int subtraction(Dlist **tail1, Dlist **tail2, Dlist **headR,Dlist **tailR)
{

	Dlist *temp1=*tail1;
	Dlist *temp2=*tail2;
	int borrow=0;

	while(temp1)
	{

		if(temp1 && temp2)
		{
			/* Borrow from the next digit when the top digit is smaller */
			if(temp1->data < temp2->data)
				borrow=1;
			if(borrow && temp1->prev != NULL)
				temp1->prev->data--;      /* the borrowed 1 comes off the next digit */

			int ndata=(borrow * 10 + temp1->data) - temp2->data;
			borrow=0;
			insert_at_first(headR,tailR,ndata);

			temp1=temp1->prev;
			temp2=temp2->prev;
		}
		else if(temp1 && temp2==NULL)
		{
			int ndata=temp1->data - borrow;
			if(ndata < 0)               /* a borrow made this digit negative */
			{
				ndata+=10;
				if(temp1->prev != NULL)
					temp1->prev->data--;
			}
			borrow=0;
			insert_at_first(headR,tailR,ndata);
			temp1=temp1->prev;
		}

	}
	remove_zeros(headR);
	negative(headR);

	return SUCCESS;
}
