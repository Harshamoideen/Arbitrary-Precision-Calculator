#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

void listContacts(AddressBook *addressBook) 
{
   Contact temp;
   for(int i=0;i<addressBook->contactCount-1;i++){
    for(int k=0;k<addressBook->contactCount-1-i;k++){
        
    if(strcmp(addressBook->contacts[k].name,addressBook->contacts[k+1].name)>0){
        temp=addressBook->contacts[k];
        addressBook->contacts[k]=addressBook->contacts[k+1];
        addressBook->contacts[k+1]=temp;
    }
    
    }
      }
   
   for(int i=0;i < addressBook->contactCount;i++){
    printf("Name : %s,\t Phone : %s,\t Email : %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
   }
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;   
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);

}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}
//-----------------------create--------------------
int validate_name(char *name)
{
    if(strlen(name)==0)
    return 1;
    for(int i=0;name[i]!=0;i++){
        if(!(name[i]== ' ' || name[i]== '.'  || (name[i]>= 'a' && name[i]<= 'z')  || (name[i]>= 'A' && name[i]<= 'Z')))
            return 1;
    }
    if(name[0]>='a' && name[0]<='z')
       name[0]=name[0]-32;
    if(name[0]==' '|| name[0]=='.')
    return 1;
return 0;
}
int validate_phone(char *phone){
   int l=strlen(phone);
    if(l!=10)
    return 1;

    for(int i=0;phone[i]!=0;i++){
        if(phone[i]<'0' || phone[i]>'9')
        return 1;
        }
    return 0;
}
int validate_mail(char *email){

    int count1=0, count2=0;
   for(int i=0;email[i]!=0;i++){
   if(email[i]=='@'){
   count1++;
   }   
   if( email[i]=='.'){
   count2++;
   }   
   }   
   if(count1!=1 || count2!=1){
   return 1;
   }   
    if(!(email[0]>='a' && email[0]<='z')){
        return 1;
    }   
    char *p=strrchr(email,'.');
    for(int i=1;email[i]!=0;i++){
        if (email[i]>='a' && email[i]<='z' || email[i]>='0' && email[i]<='9' || email[i]=='@'|| email[i]=='.')
            continue;
    
        else
            return 1;
            }   
    char *at=strchr(email,'@');
    if(at==NULL||p==NULL||p<=at+1){
    return 1;
    }   
    if(strcmp(p+1,"com")!=0){
    return 1;
    }   
    return 0;

}
int unique_phn(AddressBook *addressBook,char *phone){
   for(int i=0;i<addressBook->contactCount;i++){
    if(strcmp(phone,addressBook->contacts[i].phone)==0){
     printf("Duplicate Phone number detected!!\n");
     printf("Try another Phone number\n"); 
     return 1;
   }
}
   return 0;
}
int unique_mail(AddressBook *addressBook,char *mail){
   for(int i=0;i<addressBook->contactCount;i++){
    if(strcmp(mail,addressBook->contacts[i].email)==0){
     printf("Duplicate mail id detected!!\n");
     printf("Try another mail ID\n");   
     return 1;
   }
}
   return 0;
}
void createContact(AddressBook *addressBook)
{
    
	/* Define the logic to create a Contacts */
    //name validation
  
    int valid;
    do{
    printf("%s","Enter name :");
    scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].name);
    valid=validate_name(addressBook->contacts[addressBook->contactCount].name);
    if(valid){
        printf("Invalid name!!\n");
    }
    }while(valid);
    //phone validation
    int valid1;
    do{
    printf("Enter phone No. : ");
    scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].phone);
    valid1=validate_phone(addressBook->contacts[addressBook->contactCount].phone);
    if(valid1){
        printf("Invalid phone number!!\n");
    }
    else{
        valid1=unique_phn(addressBook,addressBook->contacts[addressBook->contactCount].phone);
    }
    }while(valid1);

    //valid mail
    int valid2;
    do{
    printf("Enter mail ID : ");
    scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].email);
    valid2=validate_mail(addressBook->contacts[addressBook->contactCount].email);
    if(valid2){
        printf("Invalid mail id!!\n");
    }
    else{
        valid2=unique_mail(addressBook,addressBook->contacts[addressBook->contactCount].email);
    }
    }while(valid2);

addressBook->contactCount++;
}
//-----------search----------------------------
int search_by_name(AddressBook *addressBook){
    int valid;
    char name[200];
    printf("Enter the name : ");
    scanf(" %[^\n]",name);
    int l=strlen(name);
    int count=0;
    valid=validate_name(name);
    if(valid==0){
        for(int i=0;i< addressBook->contactCount;i++){
            if(strncmp(addressBook->contacts[i].name,name,l)==0){
                count++;
            }
        }
        if(count>1){
            printf("Multiple contacts found.\n");
            printf("\n");
            printf("SELECT THE CONTACT\n");
            int j=0;
            for(int i=0;i< addressBook->contactCount;i++){
              if(strncmp(addressBook->contacts[i].name,name,l)==0){
                j++;
                printf("%2d. Name : %-20s\tPhone : %10s\tEmail : %s\n",j,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
              }
            }
            int k=0;
            int s;
            printf("\n");
            printf("Enter your choice: ");
            scanf("%d",&s);
            while(s>j || s<=0){
                printf("select valid choice : ");
                scanf("%d",&s);
            }
            for(int i=0;i< addressBook->contactCount;i++){
               if(strncmp(addressBook->contacts[i].name,name,l)==0){
                k++;
                if(k==s){
                 printf("-------------------------------------------\n");
                 printf("Name  : %s\n",addressBook->contacts[i].name);
                 printf("Phone : %s\n",addressBook->contacts[i].phone);
                 printf("Email : %s\n",addressBook->contacts[i].email);
                 printf("-------------------------------------------\n");
                 return i;
                }
               }
            }

        }
        else{
            for(int i=0;i< addressBook->contactCount;i++){
            if(strncmp(addressBook->contacts[i].name,name,l)==0){
                printf("-------------------------------------------\n");
                 printf("Name  : %s\n",addressBook->contacts[i].name);
                 printf("Phone : %s\n",addressBook->contacts[i].phone);
                 printf("Email : %s\n",addressBook->contacts[i].email);
                 printf("-------------------------------------------\n");
                 return i;

            }
        }
    }
        printf("Contact not found!!\n");
        return -1;
    }
    printf("Invalid Name!!\n");
    return -1;
    }

int search_by_phone(AddressBook *addressBook){
    int valid1;
    char phone[20];
    printf("enter the phone number : ");
    scanf(" %[^\n]", phone);
    valid1=validate_phone(phone);
    if(valid1==0){
        for(int i=0; i < addressBook->contactCount;i++){
         if(strcmp(addressBook->contacts[i].phone, phone)==0){
            printf("-------------------------------------------\n");
            printf("Name : %s\n",addressBook->contacts[i].name);
            printf("Phone : %s\n",addressBook->contacts[i].phone);
            printf("Email : %s\n",addressBook->contacts[i].email);
            printf("-------------------------------------------\n");
            printf("\n");
            return i;
         }
        } 
        printf("Contact not found!!\n");
        return -1;
    }
    printf("Invalid phone number!!\n");
    return -1;
}
    

int search_by_mail(AddressBook *addressBook){
     int valid1;
    char email[50];
    printf("enter the mail ID : ");
    scanf(" %[^\n]", email);
    valid1=validate_mail(email);
    if(valid1==0){
        for(int i=0; i < addressBook->contactCount;i++){
         if(strcmp(addressBook->contacts[i].email, email)==0){
            printf("-------------------------------------------\n");
            printf("Name : %s\n",addressBook->contacts[i].name);
            printf("Phone : %s\n",addressBook->contacts[i].phone);
            printf("Email : %s\n",addressBook->contacts[i].email);
            printf("-------------------------------------------\n");
            return i;
         }
        } 
        printf("Contact not found!!\n");
        return -1;
    }
    printf("Invalid Mail ID!!\n");
    return -1;
    
}

int searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */

    int choice;

    // print promt
    do{
        printf("Search Contact By\n");
        printf("1. Name\n");
        printf("2. Phone number\n");
        printf("3. Mail ID\n");
        printf("4. Return to Main Menu\n");
        printf("Enter your choice : ");
        scanf("%d", &choice);

    switch(choice)
    {
        case 1:
            return search_by_name(addressBook);
        case 2:
            return search_by_phone(addressBook);
        case 3:
            return search_by_mail(addressBook);
        case 4:
            return -1;
        default:
        printf("Enter valid choice\n");
            
    }
}while(choice != 4);
return -1;
}

void editContact(AddressBook *addressBook)
{
    int choose;
    
	/* Define the logic for Editcontact */
    
    int index=searchContact(addressBook);
    if(index== -1)
    return;
    
    do{
    printf("1. Edit name\n");
    printf("2. Edit phone number\n");
    printf("3. Edit mail ID\n");
    printf("4. Return to Main Menu\n");
    printf("Enter your choice : ");
    scanf("%d",&choose);
    switch(choose){
        case 1:
        {
        char name[200];
        int nc;
        do{
        printf("Enter new name : ");
        scanf(" %[^\n]",name);
        nc=validate_name(name);
        }while(nc!=0);
        strcpy(addressBook->contacts[index].name,name);
        break;
        }
        case 2:
        {
        char phone[20];
        int pc;
        do{
        printf("Enter new number : ");
        scanf(" %[^\n]",phone);
        pc=validate_phone(phone);
        if(pc==0){
            pc=unique_phn(addressBook,phone);
        }
        }while(pc);
        strcpy(addressBook->contacts[index].phone,phone);
        printf("New phone No. saved\n");
        break;
        }
        case 3:
        {
        char email[200];
        int mc;
        do{
            printf("Enter new mail id : ");
            scanf(" %[^\n]",email);
            mc=validate_mail(email);
            if(mc==0)
            mc=unique_mail(addressBook,email);
        }while(mc!=0);
        strcpy(addressBook->contacts[index].email,email);
        printf("New mail ID is saved\n");
        break;
        }
        case 4:
        return;
        default:
        printf("Enter valide choice\n");
    }
    }while(choose!=4);
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
   int index;
   index=searchContact(addressBook);
   if(index== -1){
    return;
   }
   int select;
   int flag=0;
   do{
   printf("Are you sure you want to delete this contact?\n");
   printf("1. yes\n");
   printf("2. No\n");
   printf("Enter your choice: \n");
   scanf("%d",&select);
   switch(select){
    case 1:
    printf("Contact deleted\n");
    flag=1;
    break;
    case 2:
    printf("Returning to Main Menu\n");
    return;
    default:
    printf("Enter valid choice\n");
    }
    if(flag)
    break;

   }while(select!=2);

   for(int i=index;i < addressBook->contactCount-1;i++){
     strcpy(addressBook->contacts[i].name,addressBook->contacts[i+1].name);
     strcpy(addressBook->contacts[i].phone,addressBook->contacts[i+1].phone);
     strcpy(addressBook->contacts[i].email,addressBook->contacts[i+1].email);
   }
   addressBook->contactCount--;
}
