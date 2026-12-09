#include "apc.h"
#include <stdio.h>
#include <stdlib.h>

int is_zero(Dlist *head)
{
    while (head != NULL)
    {
        if (head->data != 0)
            return 0;

        head = head->next;
    }

    return 1;
}

int main(int argc, char *argv[])
{
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL;

    char *num1, *num2;
    char operator;

    int sign1 = 1, sign2 = 1;
    int result_sign = 1;
    int effective_sign2;
    int cmp, status;

    if (argc != 4)
    {
        printf("Usage: ./a.out number1 operator number2\n");
        return FAILURE;
    }

    num1 = argv[1];
    num2 = argv[3];
    operator = argv[2][0];

    /* Extract sign of first operand */
    if (*num1 == '-')
    {
        sign1 = -1;
        num1++;
    }
    else if (*num1 == '+')
    {
        num1++;
    }

    /* Extract sign of second operand */
    if (*num2 == '-')
    {
        sign2 = -1;
        num2++;
    }
    else if (*num2 == '+')
    {
        num2++;
    }

    /* Validate operands */
    if (*num1 == '\0' || *num2 == '\0' ||
        validate_operand(num1) != SUCCESS ||
        validate_operand(num2) != SUCCESS)
    {
        printf("Error: Invalid operand\n");
        return FAILURE;
    }

    /* Validate operator */
    if (operator != '+' && operator != '-' &&
        operator != 'X' && operator != '/')
    {
        printf("Error: Invalid operator\n");
        return FAILURE;
    }

    /* Convert operands into linked lists */
    if (string_to_list(num1, &head1, &tail1) != SUCCESS ||
        string_to_list(num2, &head2, &tail2) != SUCCESS)
    {
        printf("Error: Memory allocation failed\n");
        return FAILURE;
    }

    /*
     * Addition and subtraction:
     * Convert both operations into signed addition.
     */
    if (operator == '+' || operator == '-')
    {
        effective_sign2 = sign2;

        if (operator == '-')
            effective_sign2 = -sign2;

        if (sign1 == effective_sign2)
        {
            /* Same signs: add magnitudes */
            status = addition(&head1, &tail1,
                              &head2, &tail2, &headR);

            result_sign = sign1;
        }
        else
        {
            /* Different signs: subtract smaller magnitude */
            cmp = compare_lists(head1, head2);

            if (cmp == 0)
            {
                /* Equal magnitudes produce zero */
                printf("Result: 0\n");
                return SUCCESS;
            }
            else if (cmp > 0)
            {
                status = subtraction(&head1, &tail1,
                                     &head2, &tail2, &headR);

                result_sign = sign1;
            }
            else
            {
                status = subtraction(&head2, &tail2,
                                     &head1, &tail1, &headR);

                result_sign = effective_sign2;
            }
        }
    }
    else if (operator == 'X')
    {
        /* Multiplication: signs equal -> positive */
        status = multiplication(&head1, &tail1,
                               &head2, &tail2, &headR);

        result_sign = sign1 * sign2;
    }
    else
    {
        /* Division */
        if (is_zero(head2))
        {
            printf("Error: Division by zero\n");
            return FAILURE;
        }

        status = division(&head1, &tail1,
                          &head2, &tail2, &headR);

        result_sign = sign1 * sign2;
    }

    if (status != SUCCESS)
    {
        printf("Error: Operation failed\n");
        return FAILURE;
    }

    /* Print the sign only for a nonzero result */
    if (headR != NULL && !is_zero(headR))
    {
        if (result_sign == -1)
            printf("Result: -");
        else
            printf("Result: ");

        print_list(headR);
        printf("\n");
    }
    else
    {
        printf("Result: 0\n");
    }

    return SUCCESS;
}