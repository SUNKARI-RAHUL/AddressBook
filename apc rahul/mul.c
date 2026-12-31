#include "apc.h"

void multiplication(node *head1, node *tail1, node *head2, node *tail2, node **headR, node **tailR)
{
    int len1 = list_len(head1);
    int len2 = list_len(head2);

    node *longer = (len1 >= len2) ? tail1 : tail2;
    node *shorter = (len1 >= len2) ? tail2 : tail1;

    *headR = NULL;  
    *tailR = NULL;

    int shift = 0;

    // Traverse shorter list from tail (least significant digit)
    while (shorter != NULL)
    {
        int digit = shorter->data;
        node *tempResultHead = NULL;
        node *tempResultTail = NULL;

        node *currentLonger = longer;
        int carry = 0;

        // Multiply longer list by single digit
        while (currentLonger != NULL)
        {
            int product = (currentLonger->data * digit) + carry;
            carry = product / 10;
            insert_first(&tempResultHead, &tempResultTail, product % 10);
            currentLonger = currentLonger->prev;
        }

        if (carry > 0)
            insert_first(&tempResultHead, &tempResultTail, carry);

        // Shift according to position
        for (int i = 0; i < shift; i++)
            insert_last(&tempResultHead, &tempResultTail, 0);

        // Add partial result to final result.
        node *sumHead = NULL, *sumTail = NULL;
        addition(*tailR, tempResultTail, &sumHead, &sumTail);
        delete_list(headR, tailR);
        delete_list(&tempResultHead, &tempResultTail);
        *headR = sumHead;
        *tailR = sumTail;

        shorter = shorter->prev;
        shift++;
    }

    remove_pre_zeros(headR);
}

