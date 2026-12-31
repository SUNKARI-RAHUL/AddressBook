#include "apc.h"

// Division: returns quotient in headR/tailR, remainder in headRem/tailRem
void division(node *head1, node *head2, node **headR, node **tailR,node **headRem, node **tailRem)
{
    // Handle divisor = 0
    if (head2 == NULL || (list_len(head2) == 1 && head2->data == 0)) {
        printf("Error: Division by zero\n");
        insert_first(headR, tailR, 0);
        insert_first(headRem, tailRem, 0);
        return;
    }

    node *currentDividend = NULL, *currentDividendTail = NULL;
    node *divisorTail = head2;
    while (divisorTail->next != NULL)
        divisorTail = divisorTail->next;
    node *temp = head1;

    while (temp != NULL) {
        // Bring down next digit
        insert_last(&currentDividend, &currentDividendTail, temp->data);
        remove_pre_zeros(&currentDividend);

        int count = 0;
        while (compare_list(currentDividend, head2) >= 0) {
            // subtract divisor from currentDividend
            node *subHead = NULL, *subTail = NULL;
            subtraction(currentDividendTail, divisorTail, &subHead, &subTail);

            delete_list(&currentDividend, &currentDividendTail);
            currentDividend = subHead;
            currentDividendTail = subTail;

            count++;
        }

        // Append quotient digit
        insert_last(headR, tailR, count);

        temp = temp->next;
    }

    remove_pre_zeros(headR);

    if (*headR == NULL) {
        insert_first(headR, tailR, 0);
    }

    // Remainder is whatever is left in currentDividend
    if (currentDividend != NULL) {
        *headRem = currentDividend;
        *tailRem = currentDividendTail;
    } else {
        insert_first(headRem, tailRem, 0);
    }
}
