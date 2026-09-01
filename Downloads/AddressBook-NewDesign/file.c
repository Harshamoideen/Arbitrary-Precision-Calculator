#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
  FILE *fp=fopen("contacts.csv","w");
  if(fp==NULL){
    printf("File opening failed");
    return;
  }
  printf("saving %d contacts..",addressBook->contactCount);
  for(int i=0;i<addressBook->contactCount;i++){
  fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
  }
fclose(fp);
}

void loadContactsFromFile(AddressBook *addressBook) {
  int ch;
  FILE *fp=fopen("contacts.csv","r");
  if(fp==NULL){
    printf("File opening failed");
    return;
  }
  fscanf(fp, "%*[^\n]\n");
  addressBook->contactCount++;
  while((ch=fgetc(fp))!= EOF){
  if(ch=='\n')
  addressBook->contactCount++;
  }
  printf("%d contacts",addressBook->contactCount);
  rewind(fp);
  for(int i=0;i<addressBook->contactCount;i++){
    fscanf(fp," %[^,]%*c%[^,]%*c%s",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
  }
fclose(fp);
}
