#include "APC.h"
int add(APC **tail1,APC **tail2,APC **headr,APC **tailr)
{
    int res=0;               // stores sum
    int carry=0;            // stores carry
    APC *temp1=*tail1;      // pointer to first list tail
    APC *temp2=*tail2;      // pointer to second list tail

    // Loop until both lists are completely traversed
    while(temp1!=NULL || temp2!=NULL)
    {
        if(temp1!=NULL && temp2!=NULL)
        {
            res=temp1->data + temp2->data + carry;
            temp1 = temp1->prev;    // move backward
            temp2 = temp2->prev; 

        }
        else if(temp1!=NULL && temp2==NULL)
        { 
            res=temp1->data + carry;
            temp1=temp1->prev;
        }
        else if(temp1==NULL && temp2!=NULL)
        {
            res=temp2->data + carry;
            temp2=temp2->prev;
        }
        if(res>9)
        {
            res=res%10;
            carry=1;
        }
        else
        {
            carry=0;
        }
        insert_first(headr,tailr,res);   
    }
    if(carry==1)
    {
        insert_first(headr,tailr,carry);   
    }
    return SUCCESS;
}