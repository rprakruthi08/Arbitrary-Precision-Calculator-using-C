#include "APC.h"
int insert_first(APC **headr, APC **tailr, int data)
{
    APC *new=malloc(sizeof(APC));   // create new node
    if(new==NULL)
    {
        return FAILURE;             
    }

    new->data=data;     
    new->next=NULL;     // set next as NULL
    new->prev=NULL;     // set prev as NULL

    if(*headr==NULL)
    {
        *headr=new;     // update head
        *tailr=new;     // update tail
        return SUCCESS;
    }
    else
    {
        (*headr)->prev=new;  
        new->next=(*headr); 
        *headr=new;          
        return SUCCESS;
    }
}
