#include "apc.h"

/* Accepts an optional single leading '+' or '-' followed by one or more decimal digits */
int validate_input(char *argv)
{
	int i = 0;
	if(argv[i] == '+' || argv[i] == '-')
		i++;							//skip the sign
	if(argv[i] == '\0')					//only a sign (or empty string) is invalid
		return FAILURE;
	while(argv[i])
	{
		if(isdigit((unsigned char)argv[i]) == 0)
			return FAILURE;
		i++;
	}
	return SUCCESS;
}

/* Returns 1 if the argument starts with '-', otherwise 0 */
int get_sign(char *argv)
{
	return (argv[0] == '-');
}

int insert_args(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,char *argv1,char *argv2)
{
	if(insert_at_last(head1,tail1,argv1) != SUCCESS)	//Function calls to insert the arguments
		return FAILURE;
	if(insert_at_last(head2,tail2,argv2) != SUCCESS)
		return FAILURE;
	remove_leading_zeros(head1);						//compare_lists depends on node count, so strip zeros
	remove_leading_zeros(head2);
	return SUCCESS;
}

/* Converts a numeric string into a list, ignoring the sign character */
int insert_at_last(Dlist **head,Dlist **tail,char *argv)
{
	for(int i = 0; argv[i]; i++)
	{
		if(argv[i] == '-' || argv[i] == '+')			//signs are handled through neg_flag
			continue;
		if(insert_data_at_last(head,tail,argv[i] - '0') != SUCCESS)
			return FAILURE;
	}
	return SUCCESS;
}

/* Insert a digit at the beginning of the list */
int insert_at_first(Dlist **head,Dlist **tail,int data)
{
	Dlist *new = malloc(sizeof(Dlist));
	if(new == NULL)
	{
		printf("Memory allocation failed\n");
		return FAILURE;
	}
	new->data = data;
	new->prev = NULL;
	new->next = *head;
	if(*head == NULL)
		*tail = new;						//first node is also the tail
	else
		(*head)->prev = new;
	*head = new;
	return SUCCESS;
}

/* Insert a digit at the end of the list (used to append 0s / bring down digits) */
int insert_data_at_last(Dlist **head,Dlist **tail,int data)
{
	Dlist *new = malloc(sizeof(Dlist));
	if(new == NULL)
	{
		printf("Memory allocation failed\n");
		return FAILURE;
	}
	new->data = data;
	new->next = NULL;
	new->prev = *tail;
	if(*tail == NULL)
		*head = new;						//list was empty
	else
		(*tail)->next = new;
	*tail = new;
	return SUCCESS;
}

/* Free every node of a list and reset head and tail */
void free_all(Dlist **head,Dlist **tail)
{
	Dlist *temp;
	while(*head)
	{
		temp = *head;
		*head = (*head)->next;
		free(temp);
	}
	*tail = NULL;
}

/* Free only the first node of the list */
void free_first(Dlist **head)
{
	Dlist *temp = *head;
	if(temp == NULL)
		return;
	*head = temp->next;
	if(*head)
		(*head)->prev = NULL;
	free(temp);
}

/* Remove leading zeros but always keep at least one node ("000" -> "0") */
void remove_leading_zeros(Dlist **head)
{
	Dlist *temp;
	while(*head && (*head)->data == 0 && (*head)->next != NULL)
	{
		temp = *head;
		*head = (*head)->next;
		(*head)->prev = NULL;
		free(temp);
	}
}

Dlist *get_tail(Dlist *head)
{
	while(head && head->next)
		head = head->next;
	return head;
}

/* Returns 1 if the number is zero */
int is_zero(Dlist *head)
{
	while(head)
	{
		if(head->data != 0)
			return 0;
		head = head->next;
	}
	return 1;
}

void print_list(Dlist *headr)
{
	if (headr == NULL)
	{
		printf("List is empty\n");
		return;
	}
	while (headr != NULL)
	{
		printf("%d", headr->data);
		headr = headr->next;
	}
	printf("\n");
}

int compare_lists(Dlist *head1, Dlist *head2)
{
	int count1 = 0, count2 = 0;
	Dlist *temp1 = head1;
	Dlist *temp2 = head2;

	/* Count digits in first number */
	while (temp1 != NULL)
	{
		count1++;
		temp1 = temp1->next;
	}
	/* Count digits in second number */
	while (temp2 != NULL)
	{
		count2++;
		temp2 = temp2->next;
	}
	if (count1 > count2)
		return 1;   // First number is larger
	if (count1 < count2)
		return -1;  // Second number is larger

	/* Same number of digits: compare digit by digit */
	temp1 = head1;
	temp2 = head2;
	while (temp1 != NULL && temp2 != NULL)
	{
		if (temp1->data > temp2->data)
			return 1;
		if (temp1->data < temp2->data)
			return -1;
		temp1 = temp1->next;
		temp2 = temp2->next;
	}
	return 0;  // Both numbers are equal
}
