#ifndef APC_H
#define APC_H
#define SUCCESS 0
#define FAILURE -1

typedef int data_t;
typedef struct node
{
	struct node *prev;
	data_t data;
	struct node *next;
} Dlist;
int validate_operand(char *str);

int string_to_list(char *str,
                   Dlist **head,
                   Dlist **tail);

int compare_lists(Dlist *head1, Dlist *head2);

int addition(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR);

int subtraction(Dlist **head1, Dlist **tail1,
                Dlist **head2, Dlist **tail2,
                Dlist **headR);

int multiplication(Dlist **head1, Dlist **tail1,
                   Dlist **head2, Dlist **tail2,
                   Dlist **headR);
int insert_at_first(Dlist **head, Dlist **tail, data_t data);
int insert_at_last(Dlist **head, Dlist **tail, data_t data);

int validate_operand(char *str);

int string_to_list(char *str,
                   Dlist **head,
                   Dlist **tail);

void print_list(Dlist *head);
int division(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR);

void print_list(Dlist *head);
#endif
