#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

struct Contact
{
    char name[50];
    char phone[20];
    char email[50];
};

struct AddressBook
{
    struct Contact contacts[MAX_CONTACTS];
    int contactCount;
};

/* Validation functions */
int name(char name[]);
int phone(char phone[]);
int email(char email[]);

/* Contact functions */
void addContact(struct AddressBook *Book);
void viewContact(struct AddressBook *Book);
void searchContact(struct AddressBook *Book);
void editContact(struct AddressBook *Book);
void deleteContact(struct AddressBook *Book);
void saveContact(struct AddressBook *Book);
void loadContact(struct AddressBook *Book);
#endif
