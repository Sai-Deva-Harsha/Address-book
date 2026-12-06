//sai deva harsha
//25021_459
//11/08/2025
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

// function to show all contacts
void listContacts(struct AddressBook *book)
{
    int totalContacts = book->contactCount;
    if(totalContacts == 0)
    {
        printf("List is empty\n");
        return;
    }

    printf("\t\t:::CONTACTS DETAILS:::\n");
    for(int i = 0; i < totalContacts; i++)
    {
        printf("================================================\n");
        printf("Contact %d\n", i + 1);
        printf("------------------------------------\n");
        printf("Name: %s\n", book->contacts[i].name);
        printf("Phone: %s\n", book->contacts[i].phone);
        printf("Mail ID: %s\n", book->contacts[i].email);
        printf("------------------------------------\n\n");
    }
}

// loads contacts from file, if file is empty then adds some default contacts.
void initialize(struct AddressBook *book) {
    book->contactCount = 0;
    loadContactsFromFile(book);
    if (book->contactCount == 0) {
        populateAddressBook(book);
    }
}

// saves everything to file and closes the program.
void saveAndExit(struct AddressBook *book) {
    saveContactsToFile(book);
    printf("Saving and Exiting...\n");
    exit(EXIT_SUCCESS);
}

void createContact(struct AddressBook *book)
{
    int currentTotal = (book->contactCount);
    printf("::ENTER THE CONTACT DETAILS BELOW::\n");
    printf("Enter name: ");
    char inputName[50];
    scanf(" %[^\n]", inputName);
    strcpy(book->contacts[currentTotal].name, inputName);

    printf("Enter the number: ");
    char phoneNum[20];
    int validationChecks = 1;
    int isInvalid = 0;
    // this loop will run until a valid phone number is given
    while(validationChecks)
    {
        validationChecks = 4; 
        scanf(" %[^\n]", phoneNum);
        if(strlen(phoneNum) != 10)
        {
            printf("The number must consist 10 digits, please re-enter:");
            continue;
        }
        else
            validationChecks--;
        if(phoneNum[0] != '9' && phoneNum[0] != '8' && phoneNum[0] != '7' && phoneNum[0] != '6')
        {
            printf("Invalid number entered\nNumber should start from '9','8','7'or'6'\nEnter new Number : ");
            continue;
        }
        else
            validationChecks--;

        char* ptr = phoneNum;
        while(*ptr)
        {
            if(!(*ptr >= '0' && *ptr <= '9'))
            {
                isInvalid = 1;
                break;
            }
            ptr = ptr + 1;
        }

        if(isInvalid)
        {
            printf("Alphabets not allowed in phone number\nEnter valid number : ");
            isInvalid = 0;
            continue;
        }
        else
            validationChecks--;

        isInvalid = 0;
        for(int i = 0; i < currentTotal; i++)
        {
            if(!(strcmp(book->contacts[i].phone, phoneNum)))
            {
                printf("Number is already present\nEnter a unique number: ");
                isInvalid = 1;
                break;
            }
        }
        if(isInvalid) {
            isInvalid = 0;
            continue;
        } else {
            validationChecks--;
        }
        if (validationChecks == 0) break;
    }
    strcpy(book->contacts[currentTotal].phone, phoneNum);
    validationChecks = 1;

    char domain1[5]=".com";
    char domain2[5]=".edu";
    char domain3[5]=".in";
    char domain4[5]=".org";
    char domain5[5]=".ac";

    printf("Enter email: ");
    char emailId[50];
    isInvalid = 0;
    // this loop will run until a valid email is given
    while(validationChecks)
    {
        scanf(" %[^\n]", emailId);
        if(strchr(emailId, '@'))
        {
            if(!(strstr(emailId, domain1) || strstr(emailId, domain2) || strstr(emailId, domain3) || strstr(emailId, domain4) || strstr(emailId, domain5)))
            {
                printf("Invalid mail extension\nEnter mail ID with proper extension: ");
                continue;
            }
        }
        else
        {
            printf("Invalid mail :: Missing @ \nEnter Mail ID : ");
            continue;
        }
        for(int i = 0; i < currentTotal; i++)
        {
            if(!(strcmp(book->contacts[i].email, emailId)))
            {
                printf("Mail ID already present\nEnter a Unique Mail ID : ");
                isInvalid = 1;
                break;
            }
        }
        if(isInvalid)
        {
            isInvalid = 0;
            continue;
        }
        validationChecks = 0;
    }
    strcpy(book->contacts[currentTotal].email, emailId);
    book->contactCount = book->contactCount + 1;
}

// for searching contacts using name, phone or email.
void searchContact(struct AddressBook *book)
{
    int totalContacts = book->contactCount;
    int searchOption;
    int foundIndex = 0;
    int searchActive = 1;
    printf("\t\t:::SEARCH CONTACT DETAILS:::\n");
    while(searchActive)
    {
        int notFound = 0;
        printf("1.Name\n2.Number\n3.Email\n");
        printf("Enter your choice: ");
        scanf("%d", &searchOption);
        switch(searchOption)
        {
            case 1: {
                char searchTerm[50];
                printf("Enter the Name you wanna search: ");
                scanf(" %[^\n]", searchTerm);
                int matchCounter = 0;
                for(int i = 0; i < totalContacts; i++)
                {
                    if(!(strcmp(book->contacts[i].name, searchTerm)))
                    {
                        matchCounter++;
                        printf("================================================\n");
                        printf("Contact %d\n", i + 1);
                        printf("------------------------------------\n");
                        printf("Name: %s\n", book->contacts[i].name);
                        printf("Phone: %s\n", book->contacts[i].phone);
                        printf("Mail ID: %s\n", book->contacts[i].email);
                        printf("------------------------------------\n\n");
                    }
                }
                if(matchCounter == 0)
                {
                    printf("Entered name doesn't exist\n");
                    notFound = 1;
                }
                break;
            }
            case 2: {
                char searchTerm[50];
                printf("Enter the Number you wanna search: ");
                scanf(" %[^\n]", searchTerm);
                int matchCounter = 0;
                for(int i = 0; i < totalContacts; i++)
                {
                    if(!(strcmp(book->contacts[i].phone, searchTerm)))
                    {
                        matchCounter++;
                        foundIndex = i;
                        break;
                    }
                }
                if(matchCounter == 0)
                {
                    printf("Entered number doesn't exist\n");
                    notFound = 1;
                    break;
                }
                else
                {
                    printf("Details found\n");
                    printf("------------------------------------\n");
                    printf("Name: %s\n", book->contacts[foundIndex].name);
                    printf("Phone: %s\n", book->contacts[foundIndex].phone);
                    printf("Mail ID: %s\n", book->contacts[foundIndex].email);
                    printf("------------------------------------\n\n");
                }
                break;
            }
            case 3: {
                char searchTerm[50];
                printf("Enter the Email you wanna search: ");
                scanf(" %[^\n]", searchTerm);
                int matchCounter = 0;
                for(int i = 0; i < totalContacts; i++)
                {
                    if(!(strcmp(book->contacts[i].email, searchTerm)))
                    {
                        matchCounter++;
                        foundIndex = i;
                        break;
                    }
                }
                if(matchCounter == 0)
                {
                    printf("Entered Mail doesn't exist\n");
                    notFound = 1;
                    break;
                }
                else
                {
                    printf("Details found\n");
                    printf("------------------------------------\n");
                    printf("Name: %s\n", book->contacts[foundIndex].name);
                    printf("Phone: %s\n", book->contacts[foundIndex].phone);
                    printf("Mail ID: %s\n", book->contacts[foundIndex].email);
                    printf("------------------------------------\n\n");
                }
                break;
            }
            default: {
                printf("Invalid entry\n");
                break;
            }
        }

        if(notFound)
        {
            int tryAgain;
            printf("Press 1 to search again, 0 to exit: ");
            scanf("%d", &tryAgain);
            if (tryAgain == 0) searchActive = 0;
        }
        else
        {
            searchActive = 0;
        }
    }
}

void editContact(struct AddressBook *book)
{
    int totalContacts = book->contactCount;
    printf("\n\t\t:::EDIT CONTACT WINDOW\n\n");
    int editOption = 0;
    int editActive = 1;
    while(editActive)
    {
        printf("1.Name\n2.Phone\n3.Email\n4.Index\nEnter your choice to edit: ");
        scanf("%d", &editOption);
        switch(editOption)
        {
            case 1 : {
                printf("\nEnter the name you wanna change: ");
                char targetName[50];
                scanf(" %[^\n]", targetName);
                int nameMatches = 0;
                for(int i = 0; i < totalContacts; i++)
                {
                    if(!strcmp(book->contacts[i].name, targetName))
                    {
                        nameMatches++;
                    }
                }
                // if many contacts have same name, ask user to use index.
                if(nameMatches > 1)
                {
                    printf("Multiple Contacts found with the same name\n");
                    for(int i = 0; i < totalContacts; i++)
                    {
                        if(!strcmp(book->contacts[i].name, targetName))
                        {
                            printf("------------------------------------\n");
                            printf("Name: %s\n", book->contacts[i].name);
                            printf("Phone: %s\n", book->contacts[i].phone);
                            printf("Mail ID: %s\n", book->contacts[i].email);
                            printf("------------------------------------\n\n");
                        }
                    }
                    printf("Please choose to edit by Index for specific contact.\n");
                    editActive = 0;
                }
                else if(nameMatches == 1)
                {
                    for(int i = 0; i < totalContacts; i++)
                    {
                        if(!strcmp(book->contacts[i].name, targetName))
                        {
                            char newName[50];
                            printf("\nEnter new name: ");
                            scanf(" %[^\n]", newName);

                            strcpy(book->contacts[i].name, newName);
                            printf("\n::Name Updated Successfully::\n");
                            editActive = 0;
                            break;
                        }
                    }
                }
                else
                {
                    printf("Name doesn't exist\n");
                }
                break;
            }
            case 2: {
                printf("\nEnter the phone you wanna change: ");
                char targetPhone[20];
                scanf(" %[^\n]", targetPhone);
                int isFound = 0;

                for (int i = 0; i < totalContacts; i++)
                {
                    if (!strcmp(book->contacts[i].phone, targetPhone))
                    {
                        char newPhone[20];
                        printf("\nEnter new phone: ");
                        scanf(" %[^\n]", newPhone);

                        strcpy(book->contacts[i].phone, newPhone);
                        printf("\n::Phone Updated Successfully::\n");
                        isFound = 1;
                        break;
                    }
                }

                if (!isFound)
                {
                    printf("Phone number doesn't exist\n\nPress 1 to check again 0 to exit: ");
                    scanf("%d", &editActive);
                }
                break;
            }
            case 3: {
                printf("\nEnter the email you wanna change: ");
                char targetEmail[50];
                scanf(" %[^\n]", targetEmail);
                int isFound = 0;

                for (int i = 0; i < totalContacts; i++)
                {
                    if (!strcmp(book->contacts[i].email, targetEmail))
                    {
                        char newEmail[50];
                        printf("\nEnter new email: ");
                        scanf(" %[^\n]", newEmail);

                        strcpy(book->contacts[i].email, newEmail);
                        printf("\n::Email Updated Successfully::\n");
                        isFound = 1;
                        break;
                    }
                }

                if (!isFound)
                {
                    printf("Email doesn't exist\n\nPress 1 to check again 0 to exit: ");
                    scanf("%d", &editActive);
                }
                break;
            }
            case 4: {
                printf("\nEnter the index of contact you want to edit (1 to %d): ", totalContacts);
                int contactIndex;
                scanf("%d", &contactIndex);
                contactIndex--; // converting to 0-based index for array

                if (contactIndex >= 0 && contactIndex < totalContacts)
                {
                    printf("\nContact chosen: %s\n", book->contacts[contactIndex].name);
                    int fieldChoice;
                    printf("\nWhat do you want to edit?\n1.Name\n2.Phone\n3.Email\nChoice: ");
                    scanf("%d", &fieldChoice);

                    if (fieldChoice == 1) {
                        printf("\nEnter new name: ");
                        scanf(" %[^\n]", book->contacts[contactIndex].name);
                        printf("\n::Name Updated Successfully::\n");
                    } else if (fieldChoice == 2) {
                        printf("\nEnter new phone: ");
                        scanf(" %[^\n]", book->contacts[contactIndex].phone);
                        printf("\n::Phone Updated Successfully::\n");
                    } else if (fieldChoice == 3) {
                        printf("\nEnter new email: ");
                        scanf(" %[^\n]", book->contacts[contactIndex].email);
                        printf("\n::Email Updated Successfully::\n");
                    } else {
                        printf("Invalid choice.\n");
                    }
                }
                else
                {
                    printf("Invalid index\n");
                }
                editActive = 0;
                break;
            }
            default:{
                printf("Invalid choice\n");
                editActive = 0;
                break;
            }
        }
    }
}


void deleteContact(struct AddressBook *book)
{
    int currentCount = book->contactCount;
    printf("\n\t\t:::DELETE CONTACT WINDOW:::\n\n");
    int deleteOption, deleteActive = 1;

    while (deleteActive)
    {
        printf("\nDelete by:\n");
        printf("1. Name\n2. Phone\n3. Email\n4. Index\n0. Exit\nEnter your choice: ");
        scanf("%d", &deleteOption);

        switch (deleteOption)
        {
            case 1: {
                char targetName[50];
                printf("\nEnter the name of the contact to delete: ");
                scanf(" %[^\n]", targetName);

                int foundIndices[100];
                int numMatches = 0;

                // find all contacts with the given name
                for (int i = 0; i < currentCount; i++)
                {
                    if (!strcmp(book->contacts[i].name, targetName))
                    {
                        foundIndices[numMatches++] = i;
                        printf("------------------------------------\n");
                        printf("Option: %d\n", numMatches);
                        printf("Name: %s\n", book->contacts[i].name);
                        printf("Phone: %s\n", book->contacts[i].phone);
                        printf("Mail ID: %s\n", book->contacts[i].email);
                        printf("------------------------------------\n\n");
                    }
                }

                if (numMatches == 0)
                {
                    printf("No contact found with name '%s'.\n", targetName);
                }
                else if (numMatches == 1)
                {
                    int idxToDelete = foundIndices[0];
                    // to delete, we just shift all elements up by one position.
                    for (int j = idxToDelete; j < currentCount - 1; j++)
                        book->contacts[j] = book->contacts[j + 1];

                    book->contactCount--;
                    printf("\n::Contact Deleted Successfully::\n");
                }
                else
                {
                    int userSelection;
                    printf("\nMultiple contacts found with the same name.\n");
                    printf("Enter your option (1 to %d): ", numMatches);
                    scanf("%d", &userSelection);

                    if (userSelection >= 1 && userSelection <= numMatches)
                    {
                        int idxToDelete = foundIndices[userSelection - 1];
                        for (int j = idxToDelete; j < currentCount - 1; j++)
                            book->contacts[j] = book->contacts[j + 1];

                        book->contactCount--;
                        printf("\n::Contact Deleted Successfully::\n");
                    }
                    else
                    {
                        printf("Invalid option chosen.\n");
                    }
                }

                break;
            }

            case 2: {
                char targetPhone[20];
                printf("\nEnter the phone number of the contact to delete: ");
                scanf(" %[^\n]", targetPhone);

                int wasFound = 0;
                for (int i = 0; i < currentCount; i++)
                {
                    if (!strcmp(book->contacts[i].phone, targetPhone))
                    {
                        for (int j = i; j < currentCount - 1; j++)
                            book->contacts[j] = book->contacts[j + 1];

                        book->contactCount--;
                        printf("\n::Contact Deleted Successfully::\n");
                        wasFound = 1;
                        break;
                    }
                }

                if (!wasFound)
                    printf("Contact with phone '%s' not found.\n", targetPhone);

                break;
            }

            case 3: {
                char targetEmail[50];
                printf("\nEnter the email of the contact to delete: ");
                scanf(" %[^\n]", targetEmail);

                int wasFound = 0;
                for (int i = 0; i < currentCount; i++)
                {
                    if (!strcmp(book->contacts[i].email, targetEmail))
                    {
                        for (int j = i; j < currentCount - 1; j++)
                            book->contacts[j] = book->contacts[j + 1];

                        book->contactCount--;
                        printf("\n::Contact Deleted Successfully::\n");
                        wasFound = 1;
                        break;
                    }
                }

                if (!wasFound)
                    printf("Contact with email '%s' not found.\n", targetEmail);

                break;
            }
            case 4: {
                int indexToDelete;
                printf("\nEnter the index of the contact to delete (1 to %d): ", currentCount);
                scanf("%d", &indexToDelete);
                indexToDelete--; // Convert to 0-based
                if (indexToDelete >= 0 && indexToDelete < currentCount)
                {
                    for (int j = indexToDelete; j < currentCount - 1; j++)
                        book->contacts[j] = book->contacts[j + 1];

                    book->contactCount--;
                    printf("\n::Contact Deleted Successfully::\n");
                }
                else
                {
                    printf("Invalid index\n");
                }
                deleteActive = 0;
                break;
            }
            case 0:
                deleteActive = 0;
                break;
            default:{
                printf("Invalid choice\n");
                deleteActive = 0;
                break;
            }
        }
    }
}