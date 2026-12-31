#include "apc.h"

void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    int borrow = 0;
    while (tail1 != NULL || tail2 != NULL)
    {
        int digit1 = (tail1 != NULL) ? tail1->data : 0;
        int digit2 = (tail2 != NULL) ? tail2->data : 0;

        digit1 -= borrow;

        int diff;
        if (digit1 < digit2)
        {
            digit1 += 10;   // borrow from next higher digit
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        diff = digit1 - digit2;

        insert_first(headR, tailR, diff);

        if (tail1 != NULL)
            tail1 = tail1->prev;
        if (tail2 != NULL)
            tail2 = tail2->prev;
    }

    remove_pre_zeros(headR);
    
    // If the result is empty, it means the result is zero
    if (*headR == NULL)
    {
        insert_first(headR, tailR, 0);
    }
}

