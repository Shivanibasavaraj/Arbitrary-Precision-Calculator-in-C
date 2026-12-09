/*******************************************************************************************************************************************************************
*Title			: Subtraction
*Description		: This function performs subtraction of two given large numbers and store the result in the resultant list.
*Prototype		: int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
			: tail1: Pointer to the last node of the first double linked list.
			: head2: Pointer to the first node of the second double linked list.
			: tail2: Pointer to the last node of the second double linked list.
			: headR: Pointer to the first node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include<stdlib.h>    
#include "apc.h"    
#include <stdio.h>
int subtraction(Dlist **head1, Dlist **tail1,
                Dlist **head2, Dlist **tail2,
                Dlist **headR)
{
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;
    Dlist *new;

    int diff;
    int borrow = 0;

    while (temp1 != NULL || temp2 != NULL)
    {
        int digit1 = 0;
        int digit2 = 0;

        if (temp1 != NULL)
        {
            digit1 = temp1->data;
            temp1 = temp1->prev;
        }

        if (temp2 != NULL)
        {
            digit2 = temp2->data;
            temp2 = temp2->prev;
        }

        digit1 = digit1 - borrow;
        borrow = 0;

        if (digit1 < digit2)
        {
            digit1 = digit1 + 10;
            borrow = 1;
        }

        diff = digit1 - digit2;

        new = malloc(sizeof(Dlist));

        if (new == NULL)
        {
            return FAILURE;
        }

        new->data = diff;
        new->prev = NULL;
        new->next = *headR;

        if (*headR != NULL)
        {
            (*headR)->prev = new;
        }

        *headR = new;
    }

    /* Remove leading zeros */
    while (*headR != NULL &&
           (*headR)->data == 0 &&
           (*headR)->next != NULL)
    {
        Dlist *temp = *headR;
        *headR = (*headR)->next;
        (*headR)->prev = NULL;
        free(temp);
    }

    return SUCCESS;
}

