
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

struct books{
    char title[50];
    char author[50];
    char genere[50];
    int id,quantity;
}b;

void propercase(char *str) {
    if (str == NULL || str[0] == '\0') return;
    
    str[0] = toupper(str[0]);  
    
    for (int i = 1; str[i] != '\0'; i++) {
        if (str[i-1] == ' ') {  
            str[i] = toupper(str[i]);
        }
    }
}

int bookexists(int id){
    FILE *fp;
    fp = fopen("BookInfo.txt", "rb");
    if(fp == NULL) return 0;
    struct books temp;
    while(fread(&temp, sizeof(temp), 1, fp) == 1){
        if(temp.id == id){
            fclose(fp);
            return 1;
        }
     }
    fclose(fp);
    return 0;
}

void addbook(){
    
    char ch,temp;

    FILE *fp;
    fp = fopen("BookInfo.txt","ab");

    if(fp == NULL){
        printf("Error file can not be opened!");
        return;
    }
do{
        printf("Library Management System\n\n");
        printf("Enter Details...\n");
        printf("Book ID: ");
        scanf("%d",&b.id); 

        if(bookexists(b.id)){
            printf("Book with ID %d already exists! Please try again.\n", b.id);
            continue; 
        }
        
        printf("Title: ");
        getchar(); 
        fgets(b.title,sizeof(b.title),stdin);
        b.title[strcspn(b.title, "\n")] = '\0';
        propercase(b.title);  

        printf("Author: ");
        fgets(b.author,sizeof(b.author),stdin);
        b.author[strcspn(b.author, "\n")] = '\0';
        propercase(b.author);

        printf("Genere: ");
        fgets(b.genere,sizeof(b.genere),stdin);
        b.genere[strcspn(b.genere, "\n")] = '\0';
        propercase(b.genere);

        printf("Quantity: ");
        scanf("%d",&b.quantity);
        printf("Book has been added!!\n");
        fwrite(&b, sizeof(b), 1, fp);

        printf("Do you want to add another book? (y/n): ");
        scanf(" %c",&ch);

        if(ch == 'y' || ch == 'Y'){
            printf("proceeding to main menu...\n");
        }
    }while(ch != 'n' && ch != 'N');
    fclose(fp);
}

void displaybook() {
    FILE *fp;
    fp = fopen("BookInfo.txt", "rb");
    system("clear");

    if (fp == NULL) {
        printf("Error: File cannot be opened!\n");
        return;
    }

    int sn = 1;


    printf("-------------------------------------------------------------------------------------------------------------------------------------\n");
    printf("-----------------------------------------------------------Book List-----------------------------------------------------------------\n");
    printf("-------------------------------------------------------------------------------------------------------------------------------------\n");
    printf("%-5s %-12s %-40s %-35s %-30s %-5s\n", "No.", "ID", "Title", "Author", "Genere", "Quantity");
    printf("-------------------------------------------------------------------------------------------------------------------------------------\n");

    while (fread(&b, sizeof(b), 1, fp) == 1) {
        printf("%-5d %-12d %-40s %-35s %-30s %-5d\n", sn++, b.id, b.title, b.author, b.genere, b.quantity);
        
    }

    fclose(fp);
}

void deletebook() {
    FILE *fp, *temp;
    int sn = 1, current = 0, found = 0;

    fp = fopen("BookInfo.txt", "rb");
    temp = fopen("temp.txt", "wb");

    if (fp == NULL || temp == NULL) {
        printf("Error: File cannot be opened!\n");
        if (fp != NULL) fclose(fp);
        if (temp != NULL) fclose(temp);
        return;
    }

    printf("Enter the data you want to delete: ");
    scanf("%d", &sn);

    while (fread(&b, sizeof(b), 1, fp) == 1) {
        current++;
        if (current == sn) {
            found = 1;
            continue; 
        }
        fwrite(&b, sizeof(b), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        remove("BookInfo.txt");
        rename("temp.txt", "BookInfo.txt");
        printf("Book has been deleted!!\n");
    } else {
        remove("temp.txt");
        printf("Book not found!!\n");
    }
}

void updatebook() {
    FILE *fp;
    int c;
    char ch;

    fp = fopen("BookInfo.txt", "rb+");
    if (fp == NULL) {
        printf("Error: File cannot be opened!\n");
        return;
    }
    lable:

    printf("Library Management System\n");
    printf("Enter the data you want to update: ");
    scanf("%d", &c);
    fseek(fp,(c-1)*sizeof(b), SEEK_SET);
    printf("Updated details...\n");

        printf("Library Management System\n\n");
        printf("Enter Details...\n");
        printf("Book ID: ");
        scanf("%d",&b.id);

        printf("Title: ");
        getchar(); 
        fgets(b.title,sizeof(b.title),stdin);
        b.title[strcspn(b.title, "\n")] = '\0';
        propercase(b.title);

        printf("Author: ");
        fgets(b.author,sizeof(b.author),stdin);
        b.author[strcspn(b.author, "\n")] = '\0';
        propercase(b.author);

        printf("Genere: ");
        fgets(b.genere,sizeof(b.genere),stdin);
        b.genere[strcspn(b.genere, "\n")] = '\0';
        propercase(b.genere);

        printf("Quantity: ");
        scanf("%d",&b.quantity);
        printf("Book has been updated!!\n");
        fwrite(&b, sizeof(b), 1, fp);

        printf("Do you want to add another book? (y/n): ");
        scanf(" %c",&ch);

        if(ch == 'y' || ch == 'Y'){
            goto lable;
        }
        else{
            printf("proceeding to main menu...\n");
        }
    fclose(fp);
}

void choice(){
    int c;
    printf("--------------------------------------------------------------------------------------\n");
    printf("-----------------------------Library Management System--------------------------------\n");
    printf("--------------------------------------------------------------------------------------\n");
    
    do{
         printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Delete Book\n");
        printf("4. Update Book\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&c);

        switch(c){
            case 1:
                addbook();
                break;
            case 2:
                displaybook();
                break;
            case 3:
                deletebook();
                break;
            case 4:
                updatebook();
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }while(c != 5);
}

int main(){
    int c;
    choice();
    return 0;
}