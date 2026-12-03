
#include "apc.h"

int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR)
{
	int stop_flag, count, result;						//declare the variables
	Dlist *digit = *head1;								//traverses the dividend
	Dlist *temp;
	Dlist *a_head = NULL, *a_tail = NULL;				//remainder list
	Dlist *b_head = NULL, *b_tail = NULL;				//second list used for swapping
	Dlist *tailR = NULL;								//tail of the quotient list

	if(is_zero(*head2))									//denominator is zero
	{
		fprintf(stderr,"Error: Division by zero.\n");
		return FAILURE;
	}

	while(digit)										//run loop till the last digit of dividend
	{
		if(insert_data_at_last(&a_head,&a_tail,digit->data) != SUCCESS)		//bring the next digit down
			goto fail;
		remove_leading_zeros(&a_head);
		count = 0;
		result = 0;
		stop_flag = 0;
		if(check_node(&a_head,head2))					//remainder already smaller than denominator
			stop_flag = 1;
		while(stop_flag != 1)
		{
			count++;
			if(result % 2 == 0)							//if result value is even
			{
				if(subtraction(&a_head,&a_tail,head2,tail2,&b_head) != SUCCESS)	//perform subtraction operation
					goto fail;
				b_tail = get_tail(b_head);
				temp = b_head;
			}
			else
			{
				if(subtraction(&b_head,&b_tail,head2,tail2,&a_head) != SUCCESS)	//perform subtraction and swap the lists
					goto fail;
				a_tail = get_tail(a_head);
				temp = a_head;
			}
			stop_flag = check_node(&temp,head2);		//if remainder is smaller than denominator
			if(stop_flag == 1)
			{
				break;									//stop process
			}
			else
			{
				if(result % 2 == 0)
					free_all(&a_head,&a_tail);			//based on result value free the old list
				else
					free_all(&b_head,&b_tail);
				result++;
			}
		}
		if(count > 0)									//keep the latest remainder in list a
		{
			if(result % 2 == 0)
			{
				free_all(&a_head,&a_tail);
				a_head = b_head;
				a_tail = b_tail;
				b_head = NULL;
				b_tail = NULL;
			}
			else
			{
				free_all(&b_head,&b_tail);
			}
		}
		if(insert_data_at_last(headR,&tailR,count) != SUCCESS)	//count is the quotient digit
			goto fail;
		digit = digit->next;
	}
	free_all(&a_head,&a_tail);
	remove_leading_zeros(headR);
	return SUCCESS;

fail:
	free_all(&a_head,&a_tail);
	free_all(&b_head,&b_tail);
	free_all(headR,&tailR);
	return FAILURE;
}

/*Function to check the smaller node: returns 1 if first list is smaller than second list, otherwise 0*/
int check_node(Dlist **head1, Dlist **head2)
{
	if(compare_lists(*head1,*head2) < 0)
		return 1;
	return 0;
}
