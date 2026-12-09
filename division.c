/*******************************************************************************************************************************************************************
*Title			: Division
*Description		: This function performs division of two given large numbers and store the result in the resultant list.
*Prototype		: int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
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
#include "apc.h"

/* Find the last node */
Dlist *get_tail(Dlist *head)
{
    if (head == NULL)
        return NULL;

    while (head->next != NULL)
    {
        head = head->next;
    }

    return head;
}

/* Compare two positive number lists */
int compare_lists(Dlist *head1, Dlist *head2)
{
    int len1 = 0, len2 = 0;
    Dlist *temp;

    for (temp = head1; temp != NULL; temp = temp->next)
        len1++;

    for (temp = head2; temp != NULL; temp = temp->next)
        len2++;

    if (len1 > len2)
        return 1;

    if (len1 < len2)
        return -1;

    while (head1 != NULL && head2 != NULL)
    {
        if (head1->data > head2->data)
            return 1;

        if (head1->data < head2->data)
            return -1;

        head1 = head1->next;
        head2 = head2->next;
    }

    return 0;
}

/* Free all nodes */
void free_list(Dlist **head)
{
    Dlist *temp;

    while (*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}
int division(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR)
{
    Dlist *temp = *head1;
    Dlist *remHead = NULL, *remTail = NULL;
    Dlist *subHead = NULL, *subTail = NULL;
    Dlist *qTail = NULL, *node;

    int count;

    *headR = NULL;

    /* Check division by zero */
    node = *head2;

    while (node != NULL && node->data == 0)
        node = node->next;

    if (node == NULL)
    {
        printf("Error: Division by zero\n");
        return FAILURE;
    }

    /* Process dividend from left to right */
    while (temp != NULL)
    {
        if (insert_at_last(&remHead, &remTail,
                           temp->data) == FAILURE)
            goto failure;

        /* Remove leading zeros in remainder */
        while (remHead != NULL && remHead->data == 0 &&
               remHead->next != NULL)
        {
            node = remHead;
            remHead = remHead->next;
            remHead->prev = NULL;
            free(node);
        }

        remTail = get_tail(remHead);
        count = 0;

        /* Repeated subtraction */
        while (compare_lists(remHead, *head2) >= 0)
        {
            subHead = NULL;
            subTail = NULL;

            if (subtraction(&remHead, &remTail,
                            head2, tail2,
                            &subHead) == FAILURE)
            {
                free_list(&subHead);
                goto failure;
            }

            free_list(&remHead);

            remHead = subHead;
            remTail = get_tail(remHead);
            count++;
        }

        /* Store quotient digit using its own tail */
        if (insert_at_last(headR, &qTail,
                           count) == FAILURE)
            goto failure;

        temp = temp->next;
    }

    /* Remove leading zeros in quotient */
    while (*headR != NULL && (*headR)->data == 0 &&
           (*headR)->next != NULL)
    {
        node = *headR;
        *headR = (*headR)->next;
        (*headR)->prev = NULL;
        free(node);
    }

    free_list(&remHead);
    return SUCCESS;

failure:
    free_list(&remHead);
    free_list(headR);
    return FAILURE;
}