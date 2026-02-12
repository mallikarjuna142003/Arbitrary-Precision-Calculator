#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "head.h"

int sign1 = 1;
int sign2 = 1;
int result_sign = 1;


Status check_arguments(int argc, char *argv[])
{
    if (argc != 4)
        return failure;

    if (!argv[1] || !argv[2] || !argv[3])
        return failure;

    if (argv[2][1] != '\0')
        return failure;

    int i = 0;

    sign1 = 1;
    if (argv[1][0] == '-' || argv[1][0] == '+')
    {
        if (argv[1][0] == '-')
            sign1 = -1;
        i = 1;
    }

    for (; argv[1][i]; i++)
        if (!isdigit(argv[1][i]))
            return failure;

    sign2 = 1;
    i = 0;
    if (argv[3][0] == '-' || argv[3][0] == '+')
    {
        if (argv[3][0] == '-')
            sign2 = -1;
        i = 1;
    }

    for (; argv[3][i]; i++)
        if (!isdigit(argv[3][i]))
            return failure;

    return success;
}


Status converting_argument(char *argv[], Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **reshead, Dlist **restail)
{
    if (convert_string_to_int(argv[1], head1, tail1) == failure)
        return failure;

    remove_leading_zeros(head1, tail1);

    if (convert_string_to_int(argv[3], head2, tail2) == failure)
        return failure;

    remove_leading_zeros(head2, tail2);

    *reshead = NULL;
    *restail = NULL;

    return success;
}


Status opetion_based_arthematic(char option, Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **reshead, Dlist **restail)
{
    switch (option)
    {
    case '+':
        return validation_for_addition(head1, tail1, head2, tail2, reshead, restail);

    case '-':
        return validation_for_subtraction(head1, tail1, head2, tail2, reshead, restail);

    case 'x':
    case 'X':
        return validation_for_multiplication(head1, tail1, head2, tail2, reshead, restail);

    case '/':
        return validation_for_division(head1, tail1, head2, tail2, reshead, restail);

    default:
        return failure;
    }
}

Status convert_string_to_int(char *str, Dlist **head, Dlist **tail)
{
    *head = *tail = NULL;
    int i = (str[0] == '+' || str[0] == '-') ? 1 : 0;

    while (str[i])
    {
        Dlist *new = malloc(sizeof(Dlist));
        if (!new)
            return failure;

        new->data = str[i++] - '0';
        new->prev = *tail;
        new->next = NULL;

        if (*tail)
            (*tail)->next = new;
        else
            *head = new;

        *tail = new;
    }
    return success;
}

Status validation_for_addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **reshead, Dlist **restail)
{
    if (sign1 == sign2)
    {
        result_sign = sign1;
        return addition_operation(*head1, *tail1, *head2, *tail2, reshead, restail);
    }

    check_operation(head1, tail1, head2, tail2);
    result_sign = sign1;
    return subtraction_operation(*head1, *tail1, *head2, *tail2, reshead, restail);
}

Status addition_operation(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **reshead, Dlist **restail)
{
    *reshead = *restail = NULL;
    int carry = 0;

    while (tail1 || tail2 || carry)
    {
        int sum = carry;
        if (tail1)
        {
            sum += tail1->data;
            tail1 = tail1->prev;
        }
        if (tail2)
        {
            sum += tail2->data;
            tail2 = tail2->prev;
        }

        carry = sum / 10;
        insert_at_first(sum % 10, reshead, restail);
    }
    return success;
}


Status validation_for_subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **reshead, Dlist **restail)
{
    sign2 = -sign2;
    return validation_for_addition(head1, tail1, head2, tail2, reshead, restail);
}


Status check_operation(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2)
{
    Dlist *t1 = *head1, *t2 = *head2;

    while (t1 && t2)
    {
        if (t1->data > t2->data)
            return success;
        if (t1->data < t2->data)
        {
            Dlist *th = *head1; *head1 = *head2; *head2 = th;
            Dlist *tt = *tail1; *tail1 = *tail2; *tail2 = tt;
            sign1 = -sign1;
            return success;
        }
        t1 = t1->next;
        t2 = t2->next;
    }
    return success;
}

Status subtraction_operation(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **reshead, Dlist **restail)
{
    *reshead = *restail = NULL;
    int borrow = 0;

    while (tail1)
    {
        int d1 = tail1->data - borrow;
        int d2 = tail2 ? tail2->data : 0;

        if (d1 < d2)
        {
            d1 += 10;
            borrow = 1;
        }
        else
            borrow = 0;

        insert_at_first(d1 - d2, reshead, restail);

        tail1 = tail1->prev;
        if (tail2)
            tail2 = tail2->prev;
    }

    remove_leading_zeros(reshead, restail);
    return success;
}

Status validation_for_multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **reshead, Dlist **restail)
{
    result_sign = sign1 * sign2;
    return multiplication_operation(*head1, *tail1, *head2, *tail2, reshead, restail);
}

Status multiplication_operation(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **reshead, Dlist **restail)
{
    *reshead = *restail = NULL;
    insert_at_first(0, reshead, restail);

    int shift = 0;
    while (tail1)
    {
        Dlist *t2 = tail2;
        Dlist *th = NULL, *tt = NULL;
        int carry = 0;

        for (int i = 0; i < shift; i++)
            insert_at_first(0, &th, &tt);

        while (t2)
        {
            int prod = tail1->data * t2->data + carry;
            carry = prod / 10;
            insert_at_first(prod % 10, &th, &tt);
            t2 = t2->prev;
        }

        if (carry)
            insert_at_first(carry, &th, &tt);

        addition_operation(*reshead, *restail, th, tt, reshead, restail);

        tail1 = tail1->prev;
        shift++;
    }
    remove_leading_zeros(reshead, restail);
    return success;
}

Status validation_for_division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **reshead, Dlist **restail)
{
    if (!*head2 || ((*head2)->data == 0 && (*head2)->next == NULL))
        return failure;

    result_sign = sign1 * sign2;
    return division_operation(*head1, *tail1, *head2, *tail2, reshead, restail);
}

Status check_operation_division(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2)
{
    int count1 = 0, count2 = 0;
    Dlist *t1 = tail1, *t2 = tail2;

    while (t1)
    {
        count1++;
        t1 = t1->prev;
    }

    while (t2)
    {
        count2++;
        t2 = t2->prev;
    }

    if (count1 > count2)
        return success;
    if (count1 < count2)
        return failure;
    t1 = head1;
    t2 = head2;

    while (t1 && t2)
    {
        if (t1->data > t2->data)
            return success;
        if (t1->data < t2->data)
            return failure;

        t1 = t1->next;
        t2 = t2->next;
    }
    return success;
}


Status division_operation(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **reshead, Dlist **restail)
{
    *reshead = *restail = NULL;
    int count = 0;

    while (check_operation_division(head1, tail1, head2, tail2) == success)
    {
        Dlist *dh = NULL, *dt = NULL;
        subtraction_operation(head1, tail1, head2, tail2, &dh, &dt);
        head1 = dh;
        tail1 = dt;
        count++;
    }
    if (count == 0)
        insert_at_first(0, reshead, restail);
    else
        while (count)
        {
            insert_at_first(count % 10, reshead, restail);
            count /= 10;
        }

    return success;
}

Status insert_at_first(int data, Dlist **head, Dlist **tail)
{
    Dlist *new = malloc(sizeof(Dlist));
    if (!new)
        return failure;

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head)
        (*head)->prev = new;
    else
        *tail = new;

    *head = new;
    return success;
}

Status remove_leading_zeros(Dlist **head, Dlist **tail)
{
    while (*head && (*head)->data == 0 && (*head)->next)
    {
        Dlist *tmp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(tmp);
    }

    *tail = *head;
    while (*tail && (*tail)->next)
        *tail = (*tail)->next;

    return success;
}

Status print_list(Dlist *head)
{
    if (result_sign == -1 && head && head->data != 0)
        printf("-");

    while (head)
    {
        printf("%d", head->data);
        head = head->next;
    }
    printf("\n");
    return success;
}