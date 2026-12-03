
#include "apc.h"

int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR)
{
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;
    int carry = 0, sum;

    while (temp1 != NULL || temp2 != NULL || carry)
    {
        sum = carry;

        if (temp1 != NULL)
        {
            sum += temp1->data;
            temp1 = temp1->prev;
        }

        if (temp2 != NULL)
        {
            sum += temp2->data;
            temp2 = temp2->prev;
        }

        carry = sum / 10;
        sum = sum % 10;

        /* Insert the digit at the beginning of the result list */
        Dlist *new = malloc(sizeof(Dlist));

        if (new == NULL)
            return FAILURE;

        new->data = sum;
        new->prev = NULL;
        new->next = *headR;

        if (*headR != NULL)
            (*headR)->prev = new;

        *headR = new;
    }

    return SUCCESS;
}
