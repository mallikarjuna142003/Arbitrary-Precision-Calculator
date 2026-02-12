#ifndef HEAD_H
#define HEAD_H

typedef struct node
{
    int data;
    struct node *prev;
    struct node *next;
}Dlist;

typedef enum
{
    success,
    failure
}Status;

Status check_arguments(int argc, char *argv[]);
Status converting_argument(char *argv[], Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **reshead, Dlist **restail);
Status convert_string_to_int(char *argv, Dlist **head, Dlist **tail);
Status remove_leading_zeros(Dlist **head, Dlist **tail);
Status opetion_based_arthematic(char option, Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **reshead, Dlist **restail);
Status addition_operation(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **reshead, Dlist **restail);
Status check_operation(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2);
Status subtraction_operation(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **reshead, Dlist **restail);
Status multiplication_operation(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **reshead, Dlist **restail);
Status check_operation_division(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2);
Status division_operation(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **reshead, Dlist **restail);
Status insert_at_first(int data, Dlist **reshead, Dlist **restail);
Status print_list(Dlist *head);
Status validation_for_addition(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **reshead, Dlist **restail);
Status validation_for_subtraction(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **reshead, Dlist **restail);
Status validation_for_multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2,Dlist **reshead, Dlist **restail);
Status validation_for_division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2,Dlist **reshead, Dlist **restail);
Status check_operation_division(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2);

#endif