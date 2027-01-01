#include "APC.h"

int getlen(APC *head)
{
    int count = 0;          
    while (head!=NULL)      
    {
        count++;            // increment count
        head = head->next;  // move to next node
    }
    return count;           // return length
}
