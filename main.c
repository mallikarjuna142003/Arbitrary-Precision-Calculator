#include <stdio.h>
#include "head.h"

int main(int argc, char *argv[])
{
    Dlist *head1 = NULL;
    Dlist *tail1 = NULL;
    Dlist *head2 = NULL;
    Dlist *tail2 = NULL;
    Dlist *reshead = NULL;
    Dlist *restail = NULL;

    if(check_arguments(argc, argv) == success)
    {
        printf("Argument checking process successfull\n");
    }
    else
    {
        printf("Argument checking process Un-successfull\n");
        printf("Argument input format : ./a.out digit1 sign digit2\n");
        return failure;
    }
    if(converting_argument(argv, &head1, &tail1, &head2, &tail2, &reshead, &restail) == success)
    {
        printf("String to integer convertion successfull\n");
    }
    else
    {
        printf("String to integer convertion successfull\n");
        return failure;
    }
    if(opetion_based_arthematic(argv[2][0], &head1, &tail1, &head2, &tail2, &reshead, &restail) == success)
    {
        print_list(reshead);
        printf("Operation successfull\n");
    }
    else
    {
        printf("Operation Un-successfull\n");
        return failure;
    }
    return success;
}