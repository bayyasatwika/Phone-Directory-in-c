#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Contact {
    char name[50];
    char phone[15];
    char email[50];
    char address[100];
};

void addContact() {
    FILE *fp = fopen("contacts.dat", "ab");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    struct Contact c;

    printf("Enter Name: ");
    scanf(" %[^\n]", c.name);

    printf("Enter Phone Number: ");
    scanf(" %[^\n]", c.phone);

    printf("Enter Email: ");
    scanf(" %[^\n]", c.email);

    printf("Enter Address: ");
    scanf(" %[^\n]", c.address);

    fwrite(&c, sizeof(c), 1, fp);
    fclose(fp);

    printf("\nContact added successfully!\n");
}

void viewContacts() {
    FILE *fp = fopen("contacts.dat", "rb");
    if (fp == NULL) {
        printf("\nNo contacts found.\n");
        return;
    }

    struct Contact c;
    printf("\n--- Contact List ---\n");

    while (fread(&c, sizeof(c), 1, fp)) {
        printf("Name   : %s\n", c.name);
        printf("Phone  : %s\n", c.phone);
        printf("Email  : %s\n", c.email);
        printf("Address: %s\n", c.address);
        printf("-----------------------\n");
    }

    fclose(fp);
}

void searchContact() {
    FILE *fp = fopen("contacts.dat", "rb");
    if (fp == NULL) {
        printf("\nNo contacts found.\n");
        return;
    }

    char name[50];
    int found = 0;
    struct Contact c;

    printf("Enter name to search: ");
    scanf(" %[^\n]", name);

    while (fread(&c, sizeof(c), 1, fp)) {
        if (strcmp(c.name, name) == 0) {
            printf("\nContact Found!\n");
            printf("Name   : %s\n", c.name);
            printf("Phone  : %s\n", c.phone);
            printf("Email  : %s\n", c.email);
            printf("Address: %s\n", c.address);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nContact with name '%s' not found.\n", name);

    fclose(fp);
}

void deleteContact() {
    FILE *fp = fopen("contacts.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if (fp == NULL || temp == NULL) {
        printf("\nError opening file.\n");
        return;
    }

    char name[50];
    int found = 0;
    struct Contact c;

    printf("Enter name to delete: ");
    scanf(" %[^\n]", name);

    while (fread(&c, sizeof(c), 1, fp)) {
        if (strcmp(c.name, name) != 0) {
            fwrite(&c, sizeof(c), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("contacts.dat");
    rename("temp.dat", "contacts.dat");

    if (found)
        printf("\nContact deleted successfully.\n");
    else
        printf("\nContact with name '%s' not found.\n", name);
}

int main() {
    int choice;

    do {
        printf("\n===== Contact Book Menu =====\n");
        printf("1. Add New Contact\n");
        printf("2. View All Contacts\n");
        printf("3. Search Contact by Name\n");
        printf("4. Delete Contact\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addContact(); break;
            case 2: viewContacts(); break;
            case 3: searchContact(); break;
            case 4: deleteContact(); break;
            case 5:
                printf("\nExiting...\nProject completed successfully.\n");
                break;
            default:
                printf("\nInvalid choice. Try again.\n");
        }

    } while (choice != 5);

    return 0;
}
