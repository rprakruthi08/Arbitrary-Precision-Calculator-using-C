#include "APC.h"

int print_list(APC *headr)
{
    if (headr==NULL)       // if list is empty
    {
        printf("0\n");
        return SUCCESS;
    }

    while (headr)
    {
        printf("%d", headr->data);
        headr = headr->next;
    }
    printf("\n");
    return SUCCESS;
}