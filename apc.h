#ifndef APC_H
#define APC_H


#define SUCCESS 0
#define FAILURE -1

extern int flag ;
typedef struct node
{
	struct node *prev;
	int data;
	struct node *next;
}Dlist;

/* Include the prototypes here */

/*store the operands into the list */

/* Convert argv[1] and argv[3] into two digit lists. Returns FAILURE on bad input. */
int digit_to_list(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,char *argv[]);

/* Append a digit at the end of the list. Returns FAILURE if malloc fails. */
int insert_at_last(Dlist **head, Dlist **tail, int data);

/* Print the list as the result of an operation. */
void print_list(Dlist *head);

/* Compare magnitudes: returns 1 if first >= second, 0 if second is bigger. */
int list_swap(Dlist **head1,Dlist **head2);

/* Remove leading zeros (keeps at least one digit). */
void remove_zeros(Dlist **headR);

/* Insert a digit at the front of the list. Returns FAILURE if malloc fails. */
int insert_at_first(Dlist **head, Dlist **tail, int data);

/* Free every node and reset tail. Returns FAILURE if the list was already empty. */
int dl_delete_list(Dlist **head,Dlist **tail);

/* If flag is set, negate the head digit and clear the flag. */
void negative(Dlist **headR);

/* Returns 1 if the number is negative, 0 otherwise. */
int islistNegative(Dlist **head);

/* ---------------- Arithmetic operations ---------------- */

/*Addition */
int addition(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);

/*subtraction*/
int subtraction(Dlist **tail1,Dlist **tail2,Dlist **headR,Dlist **tailR);

/*Multiplication*/
int multiplication(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);

/*Division */
int division(Dlist **head1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);

#endif
