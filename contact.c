#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    // Sort contacts based on the chosen criteria
    //Bubble sort
    int i,j;
    for(i=0;i<addressBook->contactCount-1;i++)
    {
        for(j=i+1;j<addressBook->contactCount;j++)
        {
            if(strcmp(addressBook->contacts[i].name,addressBook->contacts[j].name)>0)
            {
                Contact temp=addressBook->contacts[i];
                addressBook->contacts[i]=addressBook->contacts[j];
                addressBook->contacts[j]=temp;       
            }
        }
    }

    //Display sortest contacts
    printf("\n\t\t\t:::: Sortlist Contact List ::::\n");
    printf("\n");
    for(int i=0;i<addressBook->contactCount;i++){
        printf("%d\t%s\t\t%s\t\t%s\n",i,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }  
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    int i = addressBook->contactCount;

    printf("\n::: Add the contact Details :::");

    getchar();

    // Name
    printf("\nEnter the name: ");
    scanf("%[^\n]", addressBook->contacts[i].name);
    getchar(); 

    // Mobile Number Validation (loop until correct)
    while(1)
    {
        printf("Enter mobile number: ");
        scanf("%[^\n]", addressBook->contacts[i].phone);
        getchar();

        char *phone = addressBook->contacts[i].phone;
        int valid = 1;

        if(strlen(phone) != 10)
        {
            printf("Invalid! Must be exactly 10 digits.\n");
            valid = 0;
        }

        for(int j = 0; phone[j] != '\0'; j++)
        {
            if(phone[j] < '0' || phone[j] > '9')
            {
                printf("\nInvalid! Only numbers allowed.");
                valid = 0;
                break;
            }
        }

        if(valid == 1)
            break;
        else
            printf("Re-enter mobile number...\n");
    }

    // Email Validation (loop until correct)
    while(1)
    {
        printf("Enter the email: ");
        scanf("%[^\n]", addressBook->contacts[i].email);
        getchar();

        char *email = addressBook->contacts[i].email;
        int j = 0, valid = 1;

        // Check basic conditions
        if(strchr(email, '@') == NULL || strstr(email, ".com") == NULL || email[0] == '@')
        {
            valid = 0;
        }

        // Check each character
        while(email[j] != '\0')
        {
            if(!((email[j] >= 'a' && email[j] <= 'z') || 
                (email[j] >= '0' && email[j] <= '9') || 
                email[j] == '@' || email[j] == '.'))
            {
                valid = 0;
                break;
            }
            j++;
        }

        if(valid)
        {
            break;
        }
        else
        {
            printf("\nInvalid email! Only small letters, numbers, '@' and '.com' allowed\n");
            printf("Re-enter email...\n");
        }
    }

    // Update count
    addressBook->contactCount++;

    printf("\nContact Added Successfully.\n");
}

int searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    int choice;
    int i, found = 0;
    char search[50];

    printf("1. Search by Name\n");
    printf("2. Search by Phone\n");
    printf("3. Search by Email\n");
    printf("Choose option: ");
    scanf("%d", &choice);

    printf("Enter Name/phone/Email: ");
    scanf(" %s", search);

    for(i = 0; i < addressBook->contactCount; i++)
    {
        if(choice == 1)
        {
            // Partial match using strstr
            if(strstr(addressBook->contacts[i].name, search) != NULL)
            {
                found = 1;

                printf("\n::: Contact Found :::\n");
                printf("%d. Name  : %s\t", i, addressBook->contacts[i].name);
                printf("Phone : %s\t", addressBook->contacts[i].phone);
                printf("Email : %s\n", addressBook->contacts[i].email);
            }
        }
        else if(choice == 2)
        {
            // Partial match for phone
            if(strstr(addressBook->contacts[i].phone, search) != NULL)
            {
                found = 1;

                printf("\n::: Contact Found :::\n");
                printf("%d. Name  : %s\t", i, addressBook->contacts[i].name);
                printf("Phone : %s\t", addressBook->contacts[i].phone);
                printf("Email : %s\n", addressBook->contacts[i].email);
            }
        }
        else if(choice == 3)
        {
            // Partial match for email
            if(strstr(addressBook->contacts[i].email, search) != NULL)
            {
                found = 1;

                printf("\n::: Contact Found :::\n");
                printf("%d. Name  : %s\t", i, addressBook->contacts[i].name);
                printf("Phone : %s\t", addressBook->contacts[i].phone);
                printf("Email : %s\n", addressBook->contacts[i].email);
            }
        }
        else
        {
            printf("\nInvalid choice!\n");
            return 0;
        }
    }

    if(!found)
    {
        printf("\nContact not found\n");
        return 0;
    }

    return 1;
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    int ret=searchContact(addressBook);
    {
        if(ret==0)
        {
            printf("Edit contact failure!!");
            return;
        }
    }
    int opt;
    int i=i-1;
    printf("Enter the Index value to edit: ");
    scanf("%d",&i);
    printf("1.Name\n2.Phone\n3.Email\n");
    printf("What you want to Edit: ");
    scanf("%d",&opt);

    switch(opt)
    {
        case 1:
        printf("Enter New Name: ");
        scanf("%s",addressBook->contacts[i].name);
        break;

        case 2:
        printf("Enter New Phone: \n");
        scanf("%s",addressBook->contacts[i].phone);
        break;

        case 3:
        printf("Enter New Email: \n");
        scanf("%s",addressBook->contacts[i].email);
        break;
    }
    printf("Edit contact successefull");
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    int index;
    int ret=searchContact(addressBook);
    if(ret==0)
    {
        printf("Delete contact failed!!\n");
        return;
    }

    printf("Enter index to delete: ");
    scanf("%d",&index);

    if(index<0 || index>=addressBook->contactCount)
    {
        printf("Invalid index!\n");
        return;
    }
    //shift contacts
    for(int i=index;i<addressBook->contactCount-1;i++)
    {
        addressBook->contacts[i]=addressBook->contacts[i+1];
    }

    //Delect contacts
    addressBook->contactCount--;

    printf("Delete contact successfully.\n");
   
}
