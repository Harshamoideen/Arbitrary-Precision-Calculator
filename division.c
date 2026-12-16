/*
 * File        : division.c
 * Description : Integer division using long division with repeated subtraction.
 *               Digits of the dividend are brought down one at a time into a
 *               running remainder; the divisor is subtracted from it as many
 *               times as possible, and that count is the next quotient digit.
 *               Only the quotient is produced (no remainder output).
 */
#include "apc.h"
#include <stdio.h>

int division(Dlist **head1, Dlist **head2, Dlist **tail2, Dlist **headR,Dlist **tailR)
{
	/* Definition goes here */
	remove_zeros(head1);
	remove_zeros(head2);

	/* Divisor of zero is an error */
	if((*head2)->data == 0)
	{
		fprintf(stderr,"DIVISION BY ZERO\n");
		return FAILURE;
	}
	Dlist *head3=NULL,*tail3=NULL;
	Dlist *headRd=NULL,*tailRd=NULL;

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

	int count=0;          /* how many times the divisor fits: one quotient digit */

	/* Divisor bigger than dividend: the quotient is always 0 */
	if(list_swap(head1,head2)==0) 
	{
		insert_at_last(headR,tailR,count);
		return SUCCESS;
	}
	Dlist *temp = *head1;

	while(temp)
	{
		/* Bring down the next digit of the dividend */
		insert_at_last(&head3,&tail3,temp->data);
		remove_zeros(&head3);

		/* Subtract the divisor while it still fits */
		while(list_swap(&head3,head2)==1)
		{
			subtraction(&tail3,tail2,&headRd,&tailRd);
			count++;

			/* Replace the remainder with the subtraction result */
			dl_delete_list(&head3,&tail3);
			Dlist *temp3=headRd;
			while(temp3 != NULL)
			{
				insert_at_last(&head3,&tail3,temp3->data);
				temp3=temp3->next;
			}
			remove_zeros(&head3);
			dl_delete_list(&headRd,&tailRd);

		}

		/* 'count' is the next digit of the quotient */
		insert_at_last(headR,tailR,count);
		remove_zeros(&head3);
		count=0;
		temp=temp->next;
	}
	dl_delete_list(&head3,&tail3);      /* free the leftover remainder */
	remove_zeros(headR);                /* strip leading zeros of the quotient */

	/* Different input signs give a negative quotient */
	if(sign1 != sign2)
	{
		flag=-1;
		negative(headR);
	}
	return SUCCESS;
}
