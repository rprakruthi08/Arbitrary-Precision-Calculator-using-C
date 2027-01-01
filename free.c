#include "APC.h"

void free_list(APC *head)
{
    APC *temp;          // temporary pointer
    while (head)        // loop until list ends
    {
        temp = head;    // store current node
        head = head->next; // move to next node
        free(temp);     // free current node
    }
}
