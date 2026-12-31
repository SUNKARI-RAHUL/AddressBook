#include <stdio.h>
#include "contact.h"

int main()
{
    struct AddressBook Book;
    loadContact(&Book);

    Book.contactCount = 0;

    while(1)
    {
        int choice;

        printf("\n================================\n");
        printf("        ADDRESS BOOK\n");
        printf("================================\n");

        printf("1. Add Contact\n");
        printf("2. View Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Edit Contact\n");
        printf("5. Delete Contact\n");
	printf("6. Save Contact\n");
	printf("7. Load Contact\n"); 
        

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addContact(&Book);
                break;

            case 2:
               //printf("view contact selected\n");
               viewContact(&Book);
                break;

            case 3:
		//printf("search contact selected\n");
                searchContact(&Book);
                break;

            case 4:
		//printf("edit contact selected\n");
                editContact(&Book);
                break;

            case 5:
	//	printf("delete contact selected\n");
                	deleteContact(&Book);
                break;
	    case 6:
		saveContact(&Book);
		break;
	    case 7:
	//	printf("save contact selected\n");
		loadContact(&Book);
		break;



            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }

    return 0;
}

























