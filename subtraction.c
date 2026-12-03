
#include "apc.h"

int subtraction(Dlist **head1, Dlist **tail1,
                Dlist **head2, Dlist **tail2,
                Dlist **headR)
{
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;
    Dlist *new;
    int digit1, digit2, diff, borrow = 0;

    while (temp1 != NULL)
    {
        digit1 = temp1->data - borrow;
        digit2 = 0;

        if (temp2 != NULL)
        {
            digit2 = temp2->data;
            temp2 = temp2->prev;
        }

        borrow = 0;

        if (digit1 < digit2)
        {
            digit1 += 10;
            borrow = 1;
        }

        diff = digit1 - digit2;

        new = malloc(sizeof(Dlist));
        if (new == NULL)
            return FAILURE;

        new->data = diff;
        new->prev = NULL;
        new->next = *headR;

        if (*headR != NULL)
            (*headR)->prev = new;

        *headR = new;

        temp1 = temp1->prev;
    }

    /* Remove leading zeros */
    while (*headR != NULL && (*headR)->data == 0 &&
           (*headR)->next != NULL)
    {
        temp1 = *headR;
        *headR = (*headR)->next;
        (*headR)->prev = NULL;
        free(temp1);
    }

    return SUCCESS;
}
