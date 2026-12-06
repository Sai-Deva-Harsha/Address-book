//sai deva harsha
//25021_459
//10/10/2025
/*This project is an address book application that runs on the command line, operating similarly to the contacts application on a mobile phone. It is designed for saving and managing the contact numbers and email IDs of people.

The application provides the facility to search, edit, and delete contact details as desired. It also implements certain validation conditions that must be met before saving a phone number or email, which helps to prevent incorrect or spam entries.

Key C programming concepts used:

->Loops (for, while)

->Conditional Statements (if-else)

->Switch Cases

->Strings

->Arrays

->Structures

->Functions

->File Handling

->Pointers */ 
#include "contact.h"

int main() 
{
    int choice;

    struct AddressBook addressBook;
 initialize(&addressBook); // Initialize the address book

    do 
    {
	printf("\nAddress Book Menu:\n");
	printf("1. Create contact\n");
	printf("2. Search contact\n");
	printf("3. Edit contact\n");
	printf("4. Delete contact\n");
	printf("5. List all contacts\n");
	printf("6. Exit\n");
	printf("Enter your choice: ");
	scanf("%d", &choice);

	switch (choice) 
	{
	    case 1:
		createContact(&addressBook);
		break;
	    case 2:
		searchContact(&addressBook);
		break;
	    case 3:
		editContact(&addressBook);
		break;
	    case 4:
		deleteContact(&addressBook);
		break;
	    case 5:
		listContacts(&addressBook);
		break;
	    case 6:
		printf("Saving and Exiting...\n");
		saveContactsToFile(&addressBook);
		break;
	    default:
		printf("Invalid choice. Please try again.\n");
	}
    } while (choice != 6);

    return 0;
}
