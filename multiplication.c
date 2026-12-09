#include "apc.h"
#include<stdlib.h>        
#include <stdio.h>

int multiplication(Dlist **head1, Dlist **tail1,
                   Dlist **head2, Dlist **tail2,
                   Dlist **headR)
{
    Dlist *temp1, *temp2;
    Dlist *res1 = NULL, *tail1R = NULL;
    Dlist *res2 = NULL, *tail2R = NULL;
    Dlist *res3 = NULL, *tail3R = NULL;
    Dlist *temp;

    int product, carry, count = 0, i;

    *headR = NULL;

    /* Process multiplier from right to left */
    temp2 = *tail2;

    while (temp2 != NULL)
    {
        temp1 = *tail1;
        carry = 0;
        res1 = NULL;
        tail1R = NULL;

        /* Multiply by the current digit */
        while (temp1 != NULL)
        {
            product = temp1->data * temp2->data + carry;

            carry = product / 10;
            product = product % 10;

            if (insert_at_first(&res1, &tail1R,
                                product) == FAILURE)
                goto failure;

            temp1 = temp1->prev;
        }

        if (carry != 0)
        {
            if (insert_at_first(&res1, &tail1R,
                                carry) == FAILURE)
                goto failure;
        }

        /* Shift partial product by appending zeros */
        for (i = 0; i < count; i++)
        {
            if (insert_at_last(&res1, &tail1R,
                               0) == FAILURE)
                goto failure;
        }

        if (res2 == NULL)
        {
            res2 = res1;
            tail2R = tail1R;
            res1 = NULL;
            tail1R = NULL;
        }
        else
        {
            res3 = NULL;

            if (addition(&res1, &tail1R,
                         &res2, &tail2R,
                         &res3) == FAILURE)
                goto failure;

            /* Free old partial-product lists */
            while (res1 != NULL)
            {
                temp = res1;
                res1 = res1->next;
                free(temp);
            }

            while (res2 != NULL)
            {
                temp = res2;
                res2 = res2->next;
                free(temp);
            }

            res2 = res3;
            tail2R = res2;

            while (tail2R != NULL && tail2R->next != NULL)
                tail2R = tail2R->next;

            res1 = NULL;
            tail1R = NULL;
            res3 = NULL;
        }

        count++;
        temp2 = temp2->prev;
    }

    /* Remove leading zeros */
    while (res2 != NULL && res2->data == 0 &&
           res2->next != NULL)
    {
        temp = res2;
        res2 = res2->next;
        res2->prev = NULL;
        free(temp);
    }

    *headR = res2;
    return SUCCESS;

failure:
    while (res1 != NULL)
    {
        temp = res1;
        res1 = res1->next;
        free(temp);
    }

    while (res2 != NULL)
    {
        temp = res2;
        res2 = res2->next;
        free(temp);
    }

    while (res3 != NULL)
    {
        temp = res3;
        res3 = res3->next;
        free(temp);
    }

    return FAILURE;
}