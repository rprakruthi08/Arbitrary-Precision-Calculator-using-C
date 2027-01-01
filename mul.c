#include "APC.h"

int mul(APC **tail1, APC **tail2, APC **headr, APC **tailr)
{
    APC *t2 = *tail2;                 // pointer for second number
    APC *res_head = NULL, *res_tail = NULL; 
    int shift = 0;                    

    while (t2)
    {
        APC *t1 = *tail1;             // pointer for first number
        APC *temp_head = NULL, *temp_tail = NULL; 
        int carry = 0;                // carry for multiplication

        while (t1)
        {
            int mul = t1->data * t2->data + carry;
            carry = mul / 10;         // calculate carry
            insert_first(&temp_head, &temp_tail, mul % 10); // insert digit
            t1 = t1->prev;            // move backward
        }

        // insert remaining carry
        if (carry)
            insert_first(&temp_head, &temp_tail, carry);

        // add zeros for shifting
        for (int i = 0; i < shift; i++)
            insert_last(&temp_head, &temp_tail, 0);

        // first partial result
        if (res_head == NULL)
        {
            res_head = temp_head;
            res_tail = temp_tail;
        }
        else
        {
            APC *sum_head = NULL, *sum_tail = NULL;
            add(&res_tail, &temp_tail, &sum_head, &sum_tail); // add partial result
            free_list(res_head);      // free old result
            free_list(temp_head);     // free temp list
            res_head = sum_head;
            res_tail = sum_tail;
        }

        shift++;                      // increase shift
        t2 = t2->prev;                // move to next digit
    }

    *headr = res_head;                
    *tailr = res_tail;                
    return SUCCESS;                   
}
