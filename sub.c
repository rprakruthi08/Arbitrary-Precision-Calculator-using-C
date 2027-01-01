#include "APC.h"

int sub(APC **tail1, APC **tail2, APC **headr, APC **tailr)
{
    APC *temp1 = *tail1;
    APC *temp2 = *tail2;
    int res, borrow = 0;

    while (temp1)
    {
        int d1 = temp1->data - borrow;       // digit from first list
        int d2 = temp2 ? temp2->data : 0;    // digit from second list

        borrow = 0;                         // reset borrow
        if (d1 < d2)
        {
            d1 += 10;                      // take borrow
            borrow = 1;
        }

        res = d1 - d2;                      // subtract digits
        insert_first(headr, tailr, res);    // insert result digit

        temp1 = temp1->prev;
        if (temp2)
            temp2 = temp2->prev;
    }

    /* remove leading zeros */
    while (*headr && (*headr)->data == 0 && (*headr)->next)
    {
        APC *tmp = *headr;
        *headr = (*headr)->next;
        (*headr)->prev = NULL;
        free(tmp);
    }

    return SUCCESS;
}