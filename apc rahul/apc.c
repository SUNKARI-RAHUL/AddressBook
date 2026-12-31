#include "apc.h"

// Function definitions
/* return 1 if list represents zero (single 0 or empty) */
int is_zero_list(node *head)
{
    if (head == NULL) return 1;
    /* skip leading zeros */
    while (head != NULL && head->data == 0 && head->next != NULL)
        head = head->next;
    return (head->data == 0 && head->next == NULL) ? 1 : 0;
}

/* print list with sign */
void print_with_sign(node *head, int sign)
{
    if (is_zero_list(head))
    {
        /* zero is always unsigned */
        print_list(head);
        return;
    }
    if (sign < 0) putchar('-');
    print_list(head);
}

int cla_validation(int argc, char *argv[])
{
    (void)argc;
    int i=0;
    if(argv[1][0]=='+' || argv[1][0]=='-')
       i++;
    while(argv[1][i] != '\0')
    {
        if(isdigit((unsigned char)argv[1][i]) == 0)
        {
            printf("Number1 should be numeric only\n");
            return FAILURE;
        }

        i++;
    }
    if (i == 0 || (i == 1 && (argv[1][0] == '+' || argv[1][0] == '-')))
    {
        printf("Number1 should contain at least one digit\n");
        return FAILURE;
    }

    i=0;
    if(argv[3][0]=='+' || argv[3][0]=='-')
       i++;
    while(argv[3][i] != '\0')
    {
        if(isdigit((unsigned char)argv[3][i]) == 0)
        {
            printf("Number2 should be numeric only\n");
            return FAILURE;
        }

        i++;
    }
    if (i == 0 || (i == 1 && (argv[3][0] == '+' || argv[3][0] == '-')))
    {
        printf("Number2 should contain at least one digit\n");
        return FAILURE;
    }

    if (argv[2][1] == '\0' &&
        (argv[2][0] == '+' || argv[2][0] == '-' ||
         argv[2][0] == 'x' || argv[2][0] == '/'))
        return SUCCESS;

    else
    {
        printf("Operator should be +, -, x or /\n");
        return FAILURE;
    }
}

void create_list(char *opr, node **head, node **tail)
{
    int i = 0;
    if (opr[0] == '+' || opr[0] == '-')
        i = 1; /* skip sign */
    while (opr[i] != '\0')
    {
        if (isdigit((unsigned char)opr[i]))
            insert_last(head, tail, opr[i] - '0');
        i++;
    }
}


int insert_last(node **head, node **tail, int data)
{
    node *new=(node *)malloc(sizeof(node));
    if(new == NULL)
        return FAILURE;

    new->data=data;
    new->next=NULL;
    if(*head == NULL)
    {
        new->prev=NULL;
        *head=new;
        *tail=new;
    }
    else
    {
        new->prev=*tail;
        (*tail)->next=new;
        *tail=new;
    }
    return SUCCESS;
}

int insert_first(node **head, node **tail, int data)
{
    node *new=(node *)malloc(sizeof(node));
    if(new == NULL)
        return FAILURE;

    new->data=data;
    new->prev=NULL;
    if(*head == NULL)
    {
        new->next=NULL;
        *head=new;
        *tail=new;
    }
    else
    {
        new->next=*head;
        (*head)->prev=new;
        *head=new;
    }
    return SUCCESS;
}

void remove_pre_zeros(node **head)
{
    while (*head != NULL && (*head)->data == 0 && (*head)->next != NULL)
    {
        node *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }
}

int compare_list(node *head1, node *head2)
{
    if(list_len(head1)>list_len(head2))
        return 1;
    else if(list_len(head1)<list_len(head2))
        return -1;

    while (head1 != NULL && head2 != NULL)
    {
        if (head1->data > head2->data)
            return 1;
        else if(head1->data < head2->data)
            return -1;

        head1 = head1->next;
        head2 = head2->next;
    }

    if (head1 == NULL && head2 == NULL)
        return 0;
    else if (head1 != NULL)
        return 1;
    else
        return -1;
}

int list_len(node *head)
{
    int len = 0;
    while (head != NULL)
    {
        len++;
        head = head->next;
    }
    return len;
}

int delete_list(node **head, node **tail)
{
    node *temp;
    while (*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
    *tail = NULL;
    return SUCCESS;
}

void print_list(node *head)
{
    if(head == NULL)
        printf("List is empty\n");
    else
    {
        while(head != NULL)
        {
            printf("%d", head->data);
            head=head->next;
        }
        printf("\n");
    }
}

