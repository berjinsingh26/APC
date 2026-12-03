
#include "apc.h"

int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR)
{
	int count = 0, multiply = 0, carry = 0, i;			//declare the variables
	Dlist *temp1;
	Dlist *temp2 = *tail2;
	Dlist *tailR = NULL;								//tail of the resultant list
	Dlist *result_head1 = NULL;
	Dlist *result_tail1 = NULL;
	Dlist *result_head2 = NULL;							//declare the temporary lists used for adding the partial products
	Dlist *result_tail2 = NULL;
	Dlist *sum_head;

	while(temp2)										//run loop till reaching NULL
	{
		carry = 0;										//declare carry as 0 every time
		temp1 = *tail1;									//update temp with tail everytime
		while(temp1)									//run loop till end of list
		{
			multiply = carry;							//update multiply with carry every time
			for(i = 0; i < temp2->data; i++)
			{
				multiply = multiply + temp1->data;		//logic to find multiplication
			}
			carry = multiply / 10;						//find carry and update the multiply variable
			multiply = multiply % 10;
			if(count == 0)
			{
				if(insert_at_first(&result_head1,&result_tail1,multiply) != SUCCESS)	//for first time add result in list 1
					goto fail;
			}
			else
			{
				if(insert_at_first(&result_head2,&result_tail2,multiply) != SUCCESS)	//remaining all times update in list 2
					goto fail;
			}
			temp1 = temp1->prev;						//traverse through the list
		}
		if(carry > 0 && count > 0)
		{
			if(insert_at_first(&result_head2,&result_tail2,carry) != SUCCESS)		//if carry is there add carry also
				goto fail;
		}
		if(count == 0)
		{
			if(carry > 0)
			{
				if(insert_at_first(&result_head1,&result_tail1,carry) != SUCCESS)	//add carry
					goto fail;
			}
			if(insert_at_first(&result_head1,&result_tail1,0) != SUCCESS)			//add 0 for next iteration
				goto fail;
		}
		if(count >= 1)
		{
			for(i = 1; i <= count; i++)
			{
				if(insert_data_at_last(&result_head2,&result_tail2,0) != SUCCESS)	//add 0 at last for making place value
					goto fail;
			}
			if(count % 2 == 1)
			{
				//based on count add result in one list
				sum_head = NULL;
				if(addition(&result_head1,&result_tail1,&result_head2,&result_tail2,&sum_head) != SUCCESS)
					goto fail;
				*headR = sum_head;
				tailR = get_tail(sum_head);
				free_all(&result_head2,&result_tail2);	//free lists after adding results
				free_all(&result_head1,&result_tail1);
				if(insert_at_first(headR,&tailR,0) != SUCCESS)
					goto fail;
			}
			else
			{
				//based on count add result in another list
				if(addition(headR,&tailR,&result_head2,&result_tail2,&result_head1) != SUCCESS)
					goto fail;
				result_tail1 = get_tail(result_head1);
				free_all(headR,&tailR);
				free_all(&result_head2,&result_tail2);	//free the lists after adding results
				if(insert_at_first(&result_head1,&result_tail1,0) != SUCCESS)
					goto fail;
			}
		}
		temp2 = temp2->prev;
		count++;
	}
	if(count % 2)
	{
		free_first(&result_head1);						//free the 0 at starting, the result is in list 1
		*headR = result_head1;
		result_head1 = NULL;
		result_tail1 = NULL;
	}
	else
	{
		free_first(headR);								//free the 0 at starting, the result is already in headR
	}
	remove_leading_zeros(headR);						//a zero operand gives 000..0 -> 0
	free_all(&result_head1,&result_tail1);
	free_all(&result_head2,&result_tail2);
	return SUCCESS;

fail:
	free_all(&result_head1,&result_tail1);
	free_all(&result_head2,&result_tail2);
	free_all(headR,&tailR);
	return FAILURE;
}
