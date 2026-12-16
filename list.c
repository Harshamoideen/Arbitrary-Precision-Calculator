/*
 * File        : list.c
 * Description : Doubly linked list helpers used by every operation:
 *               insertion, deletion, magnitude comparison, sign handling 
 *               and printing.
 */
#include <stdio.h> 
#include <stdlib.h>
#include <ctype.h>
#include "apc.h"
int flag;

/* Append a digit at the tail of the list. */
int insert_at_last(Dlist **head, Dlist **tail, int data)
{
	Dlist *new=malloc(sizeof(Dlist));
	if(!new)
		return FAILURE;

	new->data=data;
	new->prev=NULL;
	new->next=NULL;

	/* Empty list: the new node is both head and tail */
	if(*head==NULL)
	{
		*tail=new;
		*head=new;
		return SUCCESS;
	}

	/* Otherwise link it after the current tail */
	(*tail)->next=new;
	new->prev=*tail;
	*tail=new;
	return SUCCESS;

}

/* Insert a digit at the head of the list. */
int insert_at_first(Dlist **head, Dlist **tail, int data)
{
	Dlist *new=malloc(sizeof(Dlist));
	if(!new)
		return FAILURE;
	new->data=data;
	new->prev=NULL;

	Dlist *temp=*head;

	/* Empty list: the new node is both head and tail */
	if(*head==NULL)
	{
		*head=new;
		*tail=new;
		new->next=NULL;
		return SUCCESS;
	}

	/* Otherwise link it before the current head */
	temp->prev=new;
	new->next=temp;
	*head=new;
	return SUCCESS;
}

/* Free every node of the list and reset head and tail. */
int dl_delete_list(Dlist **head,Dlist **tail)
{
	Dlist *temp;
	if(*head==NULL)
		return FAILURE;

	while(*head != NULL)
	{
		temp=*head;
		*head=(*head)->next;
		free(temp);
	}
	*tail=NULL;
	return SUCCESS;
}

/*
 * Remove leading zeros from the list.
 * At least one digit is always kept, so zero is stored as a single 0.
 */
void remove_zeros(Dlist **headR)
{
	Dlist *temp=*headR;
	if(*headR==NULL)
		return;

	while(temp->next != NULL && temp->data == 0)
	{
		Dlist *del = temp;
		temp=temp->next;
		free(del);
	}
	*headR=temp;
	temp->prev=NULL;
}


/* If flag is set, negate the head digit (this marks the number negative). */
void negative(Dlist **headR)
{
	if(*headR != NULL && flag){
		(*headR)->data *= -1;
		flag=0;
	}  
}

/*
 * Convert the two operands (argv[1] and argv[3]) into digit lists.
 * Accepts an optional leading '+' or '-', skips leading zeros and
 * stores the sign in the head digit.
 * Returns FAILURE if an operand is empty or contains a non-digit.
 */
int digit_to_list(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,char *argv[])
{
	char *str1=argv[1];
	char *str2=argv[3];

	int i=0;

	/* ---- First operand ---- */
	if(str1[0]=='-' || str1[0]=='+')
	{
		if(str1[0]=='-')  //flag remember the sign
			flag=-1;
		else
			flag=0;
		i++;
	}

	if(str1[i]=='\0') //if only sign is there
		return FAILURE;

	while(str1[i]=='0' && str1[i+1]!='\0') i++;  //skip leading zeros

	while(str1[i]!='\0')
	{
		if(!isdigit(str1[i])) 
			return FAILURE;

		if(insert_at_last(head1,tail1,str1[i]-'0')== FAILURE)
			return FAILURE;

		i++;
	}
	negative(head1);   //apply the sign


	i=0;
	/* ---- Second operand ---- */
	if(str2[0]=='-' ||  str2[0]=='+') //sign is checked
	{
		if(str2[0]=='-')
			flag=-1;
		else
			flag=0;
		i++;
	}
	while(str2[i]=='0' && str2[i+1]!='\0') i++;
	while(str2[i]!='\0')
	{
		if(!isdigit(str2[i]))
			return FAILURE;
		insert_at_last(head2,tail2,str2[i]-'0');
		i++;
	}
	negative(head2);

	flag=0;
	return SUCCESS;
}

/*
 * Compare the magnitudes of two non-negative lists.
 * Returns 1 if the first is bigger or equal, 0 if the second is bigger.
 * A list with more digits is bigger; equal lengths are compared digit by digit.
 */
int list_swap(Dlist **head1,Dlist **head2)
{

	Dlist *temp1=*head1;
	Dlist *temp2=*head2;
	int countl1=0,countl2=0;

	/* Count the digits of both numbers */
	while(temp1)
	{
		countl1++;
		temp1=temp1->next;
	}
	while(temp2)
	{
		countl2++;
		temp2 = temp2->next;
	}

	if(countl1 > countl2)          //first number is bigger
		return 1;
	else if(countl1 < countl2)     //second number is bigger
		return 0;


	/* Same length: compare from the most significant digit */ 
	temp1=*head1;
	temp2=*head2;
	while(temp1 && temp2)
	{
		if(temp1->data > temp2->data)            //first number is bigger
			return 1;
		else if (temp1->data < temp2->data)      //second number is bigger
			return 0;

		temp1=temp1->next;
		temp2=temp2->next;
	}

	return 1;      //numbers are equal;
}

/* Print the result list, or an info message if it is empty. */
void print_list(Dlist *head)
{
	/* Cheking the list is empty or not */
	if (head == NULL)
	{
		printf("INFO : List is empty\n");
	}
	else
	{
		printf("\n\t\tResult: ");
		while (head)		
		{
			/* Printing the list */
			printf("%d", head -> data);

			/* Traversing in forward direction */
			head = head -> next;
		}
		printf("\n");
	}
	printf("\n");
}

/* Returns 1 if the number is negative (head digit < 0), otherwise 0. */
int islistNegative(Dlist **head)
{
	int n=(*head)->data;
	if(n<0)
		return 1;   //success it is negative
	else 
		return 0; 

}
