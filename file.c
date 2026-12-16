#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
  FILE *fptr=fopen("contacts.csv","w");
  fprintf(fptr,"#%d\n",addressBook->contactCount);
  //fprintf(fptr,"%s, %s, %s, %s\n","Sl.No.","Name","Phone Number","EmailID");
  for(int i=0;i<addressBook->contactCount;i++){
    fprintf(fptr,"%d, %s, %s, %s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
  }
  fclose(fptr);
}

void loadContactsFromFile(AddressBook *addressBook) {
    
}
