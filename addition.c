/*******************************************************************************************************************************************************************
*Title			: Addition
*Description		: This function performs addition of two given large numbers and store the result in the resultant list.
*Prototype		: int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
			: tail1: Pointer to the last node of the first double linked list.
			: head2: Pointer to the first node of the second double linked list.
			: tail2: Pointer to the last node of the second double linked list.
			: headR: Pointer to the first node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "apc.h"
#include<stdlib.h>        
#include <stdio.h>

int addition(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR)
{
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;
    Dlist *new;

    int sum;
    int carry = 0;

    while (temp1 != NULL || temp2 != NULL)
    {
        sum = carry;

        if (temp1 != NULL)
        {
            sum = sum + temp1->data;
            temp1 = temp1->prev;
        }

        if (temp2 != NULL)
        {
            sum = sum + temp2->data;
            temp2 = temp2->prev;
        }

        carry = sum / 10;
        sum = sum % 10;

        new = malloc(sizeof(Dlist));

        if (new == NULL)
        {
            return FAILURE;
        }

        new->data = sum;
        new->prev = NULL;
        new->next = *headR;

        if (*headR != NULL)
        {
            (*headR)->prev = new;
        }

        *headR = new;
    }

    /* Store remaining carry */
    if (carry != 0)
    {
        new = malloc(sizeof(Dlist));

        if (new == NULL)
        {
            return FAILURE;
        }

        new->data = carry;
        new->prev = NULL;
        new->next = *headR;

        if (*headR != NULL)
        {
            (*headR)->prev = new;
        }

        *headR = new;
    }

    return SUCCESS;
}
