//sai deva harsha
//25021_459
//10/10/2025
#include <stdio.h>
#include "file.h"
#include <string.h>

void saveContactsToFile(struct AddressBook *addressBook) 
{
	FILE* fp = fopen("contacts.csv", "w");// opening the csv file in write mode ('w' for write)
	if (fp == NULL) 
	{
		printf("Error: Could not open file for writing.\n"); // simple check to see if file opened properly, otherwise it will crash
		return;
	}
	for (int i = 0; i < addressBook->contactCount; i++) // loop through all contacts one by one and save them
	{
		fprintf(fp, "%d,%s,%s,%s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // writing the data into the file, comma separated. a new line for each contact.
	}   
	fclose(fp); // gotta close the file after writing, it's good practice
}
void loadContactsFromFile(struct AddressBook *addressBook)
{
	 FILE* fp = fopen("contacts.csv", "r");// opening the same csv file, but in read mode ('r') this time 

	if (fp == NULL)  // if file doesn't exist, just return. this happens on the first run.
	{       
		return;
	}

	int i = 0;    

	while (fscanf(fp, " %*d,%[^,],%[^,],%[^\n]", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email) == 3) // this will read the file line by line till the end
	{
		i++; // increment counter for next contact
	}
	addressBook->contactCount = i;// update the total contact count in our main struct
	fclose(fp); // and finally, close the file
}