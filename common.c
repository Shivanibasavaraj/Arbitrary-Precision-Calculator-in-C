#include "apc.h"
#include <ctype.h>
#include<stdlib.h>        
#include <stdio.h>

int insert_at_first(Dlist **head, Dlist **tail, data_t data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head != NULL)
        (*head)->prev = new;
    else
        *tail = new;

    *head = new;

    return SUCCESS;
}

int insert_at_last(Dlist **head, Dlist **tail, data_t data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->next = NULL;
    new->prev = *tail;

    if (*tail != NULL)
        (*tail)->next = new;
    else
        *head = new;

    *tail = new;

    return SUCCESS;
}

int validate_operand(char *str)
{
    int i = 0;

    if (str == NULL || str[0] == '\0')
        return FAILURE;

    while (str[i] != '\0')
    {
        if (!isdigit((unsigned char)str[i]))
            return FAILURE;

        i++;
    }

    return SUCCESS;
}

int string_to_list(char *str, Dlist **head, Dlist **tail)
{
    int i = 0;

    while (str[i] != '\0')
    {
        if (insert_at_last(head, tail, str[i] - '0') == FAILURE)
            return FAILURE;

        i++;
    }

    return SUCCESS;
}

void print_list(Dlist *head)
{
    while (head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }
}