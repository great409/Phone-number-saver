#include <stdio.h>
#include <string.h>

void saveContact() {
    char phone[50], number[20];
    FILE *file = fopen("phonebook.txt", "a");
    
    if (file == NULL) {
        printf("Error!\n");
        return;
    }
    
    printf("Enter phone name: ");
    scanf(" %[^\n]", phone);
    printf("Enter number: ");
    scanf("%s", number);
    
    fprintf(file, "%s - %s\n", phone, number);
    fclose(file);
    printf("Saved as: %s - %s\n", phone, number);
}

void searchContact() {
    char phone[50], line[100];
    char file_phone[50], file_number[20];
    int found = 0;
    
    FILE *file = fopen("phonebook.txt", "r");
    if (file == NULL) {
        printf("No contacts\n");
        return;
    }
    
    printf("Search phone name: ");
    scanf(" %[^\n]", phone);
    
    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%[^ -] - %s", file_phone, file_number);
        if (strcmp(file_phone, phone) == 0) {
            printf("Found: %s\n", line);
            found = 1;
            break;
        }
    }
    
    if (!found) printf("Not found\n");
    fclose(file);
}

void listAll() {
    char line[100];
    FILE *file = fopen("phonebook.txt", "r");
    
    if (file == NULL) {
        printf("No contacts\n");
        return;
    }
    
    printf("\n--- Phone Numbers ---\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}

int main() {
    int choice;
    
    do {
        printf("\n1. Save Phone - Number\n2. Search\n3. List All\n4. Exit\nChoice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: saveContact(); break;
            case 2: searchContact(); break;
            case 3: listAll(); break;
        }
    } while(choice != 4);
    
    return 0;
}
