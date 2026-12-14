#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
int arr[100]={0};
int arr_size=0;
int validate_PhoneNumber(AddressBook *addressBook, char temp[]){
        if(strlen(temp)!=10||temp[0]<='5'){
            printf("Invalid phone number. Please enter a valid 10-digit phone number starting with a digit greater than 5.\n");
            return 0;
        }
        for(int i=0;i<10;i++){
            if(!(temp[i]>='0'&&temp[i]<='9')){
                printf("Invalid phone number. Please enter a valid 10-digit phone number.\n");
                return 0;
            }
        }
            for(int i=0;i<addressBook->contactCount;i++){
                if(strcmp(addressBook->contacts[i].phone,temp)==0){
                    return 2;
                }
            }
            return 1;
}

int validate_EmailId(AddressBook *addressBook, char temp[]){
        int ind=-1,count=0;
        for(int i=0;i<strlen(temp);i++){
            if(temp[i]=='@'){
                count++;
                ind=i;
            }
        }
        if(ind<1||count!=1){
            printf("Invalid email address. Please enter a valid email address with a name and one @ symbol in it.\n");
            return 0;
        }else{
            int i=ind+1;
            while(temp[i]!='.'&&i<strlen(temp)){
                i++;
            }
                if(temp[i]=='.'){
                    if((i-ind)<2){
                        printf("Invalid email address. Please enter a valid email address, it must contain atleast one character between @ and .com\n");
                        return 0;
                    }
                    else{
                        if(strstr(&temp[i],".com")==NULL){
                            printf("Invalid email address. Please enter a valid email address with .com in it.\n");
                           return 0;
                        }
                    }
                }
                else{
                        printf("Invalid email address. Please enter a valid email address with .com in it.\n");
                        return 0;
                }
        }
            for(int i=0;i<addressBook->contactCount;i++){
                if(strcmp(addressBook->contacts[i].email,temp)==0){
                    return 2;
                }
            }
            return 1;
}

void listContacts(AddressBook *addressBook) 
{
    printf("%-5s %-10s %-12s %-20s\n","sl.no","Name","Phone","Email");
    for(int i=0;i<addressBook->contactCount;i++){
        printf("%-5d ",i+1);
        printf("%-10s ", addressBook->contacts[i].name);
        printf("%-12s ", addressBook->contacts[i].phone);
        printf("%-20s\n", addressBook->contacts[i].email);
    }
}

void initialize(AddressBook *addressBook) {  
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
 //   saveContactsToFile(addressBook); Save contacts to file
    
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    printf("Enter name: ");
    scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].name);
    int flag=0;
    while(flag!=1){
        char temp[11];
        printf("Enter phone number: ");
        scanf(" %s",temp);
        int res=validate_PhoneNumber(addressBook,temp);
        if(res==2){
            printf("Phone number already exists. Please enter a different phone number.\n");
        }
        else if(res==1){
            strcpy(addressBook->contacts[addressBook->contactCount].phone,temp);
            flag=1;
        }
    }
    flag=0;
    while(flag!=1){
        char temp[50];
        printf("Enter email: ");
        scanf(" %s",temp);
        int res=validate_EmailId(addressBook,temp);
        if(res==2){
            printf("Email address already exists. Please enter a different email address.\n");
        }
        else if(res==1){
            strcpy(addressBook->contacts[addressBook->contactCount].email,temp);
            flag=1;
        }
    }
    (addressBook->contactCount)++;
    
}

void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    int choice;
    char temp[50];
    printf("What do you want to search?\n1. Name\n2. Phone Number\n3. Email ID\n");
    printf("Enter your choice: ");
    scanf("%d",&choice);
    switch(choice){
        case 1:
            printf("Enter name to search: ");
            scanf(" %[^\n]",temp);
            int count=0;
            for(int i=0;i<addressBook->contactCount;i++){
                if((strcmp(temp,addressBook->contacts[i].name)==0)||strstr(addressBook->contacts[i].name,temp)){
                    if(count==0){
                        printf("%-5s %-10s %-12s %-20s\n","sl.no","Name","Phone","Email");
                    }
                    printf("%-5d ",count+1);
                    printf("%-10s ", addressBook->contacts[i].name);
                    printf("%-12s ", addressBook->contacts[i].phone);
                    printf("%-20s\n", addressBook->contacts[i].email);
                    arr[count]=i;
                    count++;
                }
            }
            if(count==0){
                printf("No Matches FOUND!!!");
            }
            arr_size=count;
            break;
        case 2:
            printf("Enter number to search: ");
            scanf(" %s",temp);
            if(validate_PhoneNumber(addressBook,temp)==2){
                printf("%-10s %-12s %-20s\n","Name","Phone","Email");
                for(int i=0;i<addressBook->contactCount;i++){
                    if(strcmp(temp,addressBook->contacts[i].phone)==0){
                        printf("%-10s ", addressBook->contacts[i].name);
                        printf("%-12s ", addressBook->contacts[i].phone);
                        printf("%-20s\n", addressBook->contacts[i].email);
                        arr[0]=i;
                        break;
                    }
                }
                arr_size=1;
            }
            else{
                printf("No matches FOUND!!!");
            }
            break;
        case 3:
            printf("Enter email to search: ");
            scanf(" %s",temp);
            if(validate_EmailId(addressBook,temp)==2){
                printf("%-10s %-12s %-20s\n","Name","Phone","Email");
                for(int i=0;i<addressBook->contactCount;i++){
                    if(strcmp(temp,addressBook->contacts[i].email)==0){
                        printf("%-10s ", addressBook->contacts[i].name);
                        printf("%-12s ", addressBook->contacts[i].phone);
                        printf("%-20s\n", addressBook->contacts[i].email);
                        arr[0]=i;
                        break;
                    }
                }
                arr_size=1;
            }
            else{
                printf("No matches FOUND!!!");
            }
            break;
        default:
            printf("Enter valid choice!....\n");
    }
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
   searchContact(addressBook);
   int choice;
   if(arr_size>1){
    printf("Enter sl.no. you want to delete");
    scanf("%d",&choice);
    if(choice>arr_size){
        printf("Invalid option\n");
    }
    else{
        for(int i=arr[choice];i<(addressBook->contactCount)-1;i++){
            addressBook->contacts[i]=addressBook->contacts[i+1];
        }
        (addressBook->contactCount)--;
    }
   }
}
