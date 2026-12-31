#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"

int name(char name[])
{
int i;
for(i = 0; name[i] != '\0'; i++)
{
if(!((name[i] >= 'A' && name[i] <= 'Z') ||
     (name[i] >= 'a' && name[i] <= 'z') ||
     name[i] == ' '))
{
    return 0;
}
}

return 1;
}


int phone(char phone[])
{
int i;

if(strlen(phone) != 10)
{
return 0;
}

for(i = 0; phone[i] != '\0'; i++)
{
if(phone[i] < '0' || phone[i] > '9')
{
    return 0;
}
}

return 1;
}


int email(char email[])
{
int i;
int at = 0;
int dot = 0;

for(i = 0; email[i] != '\0'; i++)
{
if(email[i] == '@')
    at = 1;

if(email[i] == '.')
    dot = 1;
}

if(at == 1 && dot == 1)
return 1;

return 0;
}


void addContact(struct AddressBook *Book)
{
printf("\n========== ADD CONTACT ==========\n");


    /* NAME */
do
{
printf("Enter name: ");
scanf(" %[^\n]", Book->contacts[Book->contactCount].name);

if(!name(Book->contacts[Book->contactCount].name))
{
    printf("Invalid name! Use only letters and spaces.\n");
}

} while(!name(Book->contacts[Book->contactCount].name));


    /* PHONE */
do
{
printf("Enter phone: ");
scanf("%s", Book->contacts[Book->contactCount].phone);

if(!phone(Book->contacts[Book->contactCount].phone))
{
    printf("Invalid phone! Enter exactly 10 digits.\n");
}

    } while(!phone(Book->contacts[Book->contactCount].phone));


    /* EMAIL */
do
{
printf("Enter email: ");
scanf("%s", Book->contacts[Book->contactCount].email);

if(!email(Book->contacts[Book->contactCount].email))
{
    printf("Invalid email! Enter a valid email.\n");
}

} while(!email(Book->contacts[Book->contactCount].email));


    Book->contactCount++;

    printf("\nContact added successfully!\n");
}

void viewContact(struct AddressBook *Book)
{
int i;

if(Book->contactCount == 0)
{
printf("\nNo contacts found!\n");
return;
}printf("\n======== CONTACT LIST ===========\n");

for(i = 0;i < Book->contactCount; i++)
{
printf("\ncontact %d\n", i + 1);
printf("name	:%s\n", Book->contacts[i].name);
printf("phone	:%s\n", Book->contacts[i].phone);
printf("email	:%s\n", Book->contacts[i].email);
}
}

void searchContact(struct AddressBook *Book)
{
    int choice;
    int i;
    int found = 0;

    char searchName[50];
    char searchPhone[20];
    char searchEmail[50];

    printf("\n========== SEARCH CONTACT ==========\n");
    printf("1. Search by Name\n");
    printf("2. Search by Phone\n");
    printf("3. Search by Email\n");

    printf("Enter choice: ");
    scanf("%d", &choice);


    /* SEARCH BY NAME */

if(choice == 1)
{
printf("Enter name to search: ");
scanf(" %[^\n]", searchName);

for(i = 0; i < Book->contactCount; i++)
{
    if(strstr(Book->contacts[i].name, searchName) != NULL)
{
	printf("\nContact Found!\n");
        printf("--------------------\n");

        printf("Name  : %s\n", Book->contacts[i].name);
        printf("Phone : %s\n", Book->contacts[i].phone);
        printf("Email : %s\n", Book->contacts[i].email);

        found = 1;
}
}
}


    /* SEARCH BY PHONE */

else if(choice == 2)
{
printf("Enter phone to search: ");
scanf("%s", searchPhone);

for(i = 0; i < Book->contactCount; i++)
{
    if(strcmp(Book->contacts[i].phone, searchPhone) == 0)
{
        printf("\nContact Found!\n");
        printf("--------------------\n");

        printf("Name  : %s\n", Book->contacts[i].name);
        printf("Phone : %s\n", Book->contacts[i].phone);
        printf("Email : %s\n", Book->contacts[i].email);

        found = 1;
        break;
}
}
}


    /* SEARCH BY EMAIL */

else if(choice == 3)
{
printf("Enter email to search: ");
scanf("%s", searchEmail);

for(i = 0; i < Book->contactCount; i++)
{
    if(strcmp(Book->contacts[i].email, searchEmail) == 0)
{
        printf("\nContact Found!\n");
        printf("--------------------\n");

        printf("Name  : %s\n", Book->contacts[i].name);
        printf("Phone : %s\n", Book->contacts[i].phone);
        printf("Email : %s\n", Book->contacts[i].email);

        found = 1;
        break;
}
}
}

else
{
printf("Invalid choice!\n");
return;
}


if(found == 0)
{
printf("\nContact not found!\n");
}
}

 	/*EDIT CONTACT*/

void editContact(struct AddressBook *Book)
{
int choice;
int editChoice;
int i;
int found = 0;

char searchValue[50];
char newName[50];
char newPhone[20];
char newEmail[50];

printf("\n1. Name\n");
printf("2. Phone\n");
printf("3. Email\n");

printf("Enter choice: ");
scanf("%d", &choice);

printf("Enter search value: ");
scanf(" %[^\n]", searchValue);

for(i = 0; i < Book->contactCount; i++)
{
if(choice == 1)
{
if(strstr(Book->contacts[i].name, searchValue) != NULL)
{
found = 1;
break;
}
}
else if(choice == 2)
{
if(strcmp(Book->contacts[i].phone, searchValue) == 0)
{
found = 1;
break;
}
}
else if(choice == 3)
{
    if(strcmp(Book->contacts[i].email, searchValue) == 0)
    {
        found = 1;
        break;
    }
}
}

if(found == 0)
{
printf("Contact not found!\n");
return;
}

printf("\n1. Name\n");
printf("2. Phone\n");
printf("3. Email\n");

printf("What do you want to edit: ");
scanf("%d", &editChoice);

if(editChoice == 1)
{
while(1)
{
    printf("Enter new name: ");
    scanf(" %[^\n]", newName);

    if(name(newName))
        break;

    printf("Invalid name!\n");
}

strcpy(Book->contacts[i].name, newName);
}

else if(editChoice == 2)
{
while(1)
{
    printf("Enter new phone: ");
    scanf("%s", newPhone);

    if(phone(newPhone))
        break;

    printf("Invalid phone!\n");
}

strcpy(Book->contacts[i].phone, newPhone);
}

else if(editChoice == 3)
{
while(1)
{
    printf("Enter new email: ");
    scanf("%s", newEmail);

    if(email(newEmail))
        break;

    printf("Invalid email!\n");
}

strcpy(Book->contacts[i].email, newEmail);
}

else
{
printf("Invalid choice!\n");
return;
}

printf("\nContact updated successfully!\n");
}
		/*DELETE CONTACT*/

void deleteContact(struct AddressBook *Book)
{
int choice;
char searchValue[50];
int i, j;
int found = 0;

printf("\n1. Name\n");
printf("2. Phone\n");
printf("3. Email\n");

printf("Enter choice: ");
scanf("%d", &choice);

printf("Enter search value: ");
scanf(" %[^\n]", searchValue);

/* Search contact */

for(i = 0; i < Book->contactCount; i++)
{
if(choice == 1)
{
    if(strstr(Book->contacts[i].name, searchValue) != NULL)
    {
        found = 1;
        break;
    }
}

else if(choice == 2)
{
    if(strcmp(Book->contacts[i].phone, searchValue) == 0)
    {
        found = 1;
        break;
    }
}

else if(choice == 3)
{
    if(strcmp(Book->contacts[i].email, searchValue) == 0)
    {
        found = 1;
        break;
    }
}
}

if(found == 0)
{
printf("\nContact not found!\n");
return;
}

/* Delete contact */

for(j = i; j < Book->contactCount - 1; j++)
{
Book->contacts[j] = Book->contacts[j + 1];
}

Book->contactCount--;

printf("\nContact deleted successfully!\n");
}


		/*save contact*/
void saveContact(struct AddressBook *Book)
{
FILE *fp;
int i;

fp = fopen("contact.txt", "w");

if(fp == NULL)
{
printf("file not opened\n");
return;
}
fprintf(fp, "%d\n", Book->contactCount);

for(i = 0; i < Book->contactCount; i++)
{
fprintf(fp, "%s %s %s\n",Book->contacts[i].name,Book->contacts[i].phone,Book->contacts[i].email);
}
fclose(fp);

printf("contact saved successfully\n");
}
              /*load contact*/

void loadContact(struct AddressBook *Book)
{
FILE *fp;
int i;

fp = fopen("contact.txt", "r");

if(fp == NULL)
{
printf("file not fount\n");
return;
}
i = 0;

while(fscanf(fp, "%s %s %s",Book->contacts[i].name,Book->contacts[i].phone,Book->contacts[i].email) ==3)
{
i++;
}
Book->contactCount = i;

fclose(fp);

printf("contacts loaded successfully\n");
}
