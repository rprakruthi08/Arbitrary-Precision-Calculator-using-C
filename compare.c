#include "APC.h"

int comp(APC **tail1, APC **tail2, int len1, int len2)
{
    APC *t1 = *tail1;
    APC *t2 = *tail2;

    if (len1 < len2)
        return 1;   // num1 < num2
    if (len1 > len2)
        return -1;  // num1 > num2

    /* Rewind to most-significant digit (head) for equal-length comparison */
    while (t1 && t1->prev)
        t1 = t1->prev;
    while (t2 && t2->prev)
        t2 = t2->prev;

    while (t1 && t2)
    {
        if (t1->data < t2->data)
            return 1;
        if (t1->data > t2->data)
            return -1;

        t1 = t1->next;
        t2 = t2->next;
    }

    return 0;
}