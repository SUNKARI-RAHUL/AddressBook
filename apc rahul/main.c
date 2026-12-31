/*
Name: Tharun kumar A

Date: 18/06/2026

Project Name: Arbitrary Precision Calculator in C

Description:

This project is a command-line Arbitrary Precision Calculator developed in
the C programming language. It performs arithmetic on integers of any size
by storing each decimal digit in a doubly linked list.

The calculator supports the following functionalities:
Addition of positive and negative integers
Subtraction of positive and negative integers
Multiplication using the 'x' operator
Integer division using the '/' operator
Validation of operands and operators
Handling of leading zeros and signed values
Division-by-zero detection

Usage:
./apc <number1> <operator> <number2>
*/

#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL, *headRem = NULL, *tailRem = NULL;
    int sign1 = 1, sign2 = 1, signR = 1;

    if (argc != 4)
    {
        printf("Invalid number of arguments\n");
        printf("Usage: ./a.out <operand1> <operator> <operand2>\n");
        return FAILURE;
    }

    if (cla_validation(argc, argv) != SUCCESS)
        return FAILURE;

    /* detect signs */
    if (argv[1][0] == '-') sign1 = -1;
    if (argv[3][0] == '-') sign2 = -1;

    /* create magnitude lists (create_list skips leading sign) */
    create_list(argv[1], &head1, &tail1);
    create_list(argv[3], &head2, &tail2);

    /* remove leading zeros from magnitudes */
    remove_pre_zeros(&head1);
    remove_pre_zeros(&head2);

    char oper = argv[2][0];

    /* handle operations with sign rules */
    if (oper == '+')
    {
        if (sign1 == sign2)
        {
            /* same sign: magnitude add, keep sign */
            addition(tail1, tail2, &headR, &tailR);
            signR = sign1;
        }
        else
        {
            /* opposite signs: subtract smaller magnitude from larger */
            int cmp = compare_list(head1, head2);
            if (cmp == 0)
            {
                insert_first(&headR, &tailR, 0);
                signR = 1;
            }
            else if (cmp > 0)
            {
                /* |A| > |B| => result sign = sign1 */
                subtraction(tail1, tail2, &headR, &tailR);
                signR = sign1;
            }
            else
            {
                subtraction(tail2, tail1, &headR, &tailR);
                signR = sign2;
            }
        }
    }
    else if (oper == '-')
    {
        /* A - B  == A + (-B) */
        if (sign1 != sign2)
        {
            /* signs differ: magnitude add, sign = sign1 */
            addition(tail1, tail2, &headR, &tailR);
            signR = sign1;
        }
        else
        {
            /* same sign: subtract magnitudes */
            int cmp = compare_list(head1, head2);
            if (cmp == 0)
            {
                insert_first(&headR, &tailR, 0);
                signR = 1;
            }
            else if (cmp > 0)
            {
                subtraction(tail1, tail2, &headR, &tailR);
                signR = sign1;
            }
            else
            {
                subtraction(tail2, tail1, &headR, &tailR);
                signR = -sign1; /* result sign flips */
            }
        }
    }
    else if (oper == 'x')
    {
        multiplication(head1, tail1, head2, tail2, &headR, &tailR);
        signR = (sign1 * sign2);
    }
    else if (oper == '/')
    {
        if (is_zero_list(head2))
        {
            printf("Error: Division by zero\n");
            delete_list(&head1, &tail1);
            delete_list(&head2, &tail2);
            return FAILURE;
        }

        /* Division uses magnitudes; the quotient sign is the product of signs. */
        division(head1, head2, &headR, &tailR, &headRem, &tailRem);
        signR = (sign1 * sign2);
    }
    else
    {
        printf("Invalid operator\n");
        return FAILURE;
    }

    /* print result with sign handling */
    printf("Result: ");
    print_with_sign(headR, signR);

    /* free memory */
    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&headR, &tailR);
    delete_list(&headRem, &tailRem);

    return SUCCESS;
}
