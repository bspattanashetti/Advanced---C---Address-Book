#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {

    //open the in write mode contacts.csv
    //write the contactcount \n in the 1st line of the file

    //repeat for contactcount times
    //write the name,phone,email\n

    //close the file.

    FILE* fp=fopen("contact.csv","w");
    fprintf(fp,"%d\n",addressBook->contactCount);
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fp);

    printf("Contacts saved successfully\n");
  
}

void loadContactsFromFile(AddressBook *addressBook) {

    //open the file in a read mode contacts.csv
    //read the contactcount from from the file
    //store into addressBook->contactcount
    //fscanf(fptr,"%d\n",&(addressBook->contactCount));

    //repeat for contactcount times

    //read the name,phone,email from the file
    //store into the buffer

    //close the file

    FILE* fp=fopen("contact.csv","r");
     if(fp == NULL)
    {
        printf("Error opening file\n");
        return;
    }
    fscanf(fp,"%d",&addressBook->contactCount);
    for(int i=0;i<addressBook->contactCount;i++)
    {
        fscanf(fp,"%[^,],%[^,],%[^\n]",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    fclose(fp);

}
