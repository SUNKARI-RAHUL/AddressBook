#include "apc.h"

void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    int sum  = 0, carry = 0;
    while(tail1 != NULL && tail2 != NULL)
    {
        sum = tail1->data + tail2->data + carry;
        if(sum > 9)
        {
            carry = 1;
        }
        else
        {
            carry = 0;

        }
}
