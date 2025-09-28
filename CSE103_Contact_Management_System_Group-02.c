#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to hold contact information
struct Contact {
    char name[50];
    char phoneNumber[15];
    char email[50];
    char address[100];
};

// Function to add a contact
void addContact(struct Contact contacts[], int *numContacts) {
    struct Contact newContact;

    printf("\n********************************************\n");
    printf("              Add Contact\n");
    printf("********************************************\n");

    printf("Enter name: ");
    scanf(" %[^\n]", newContact.name); // Read full name with spaces
    printf("Enter phone number: ");
    scanf("%s", newContact.phoneNumber);
    printf("Enter email: ");
    scanf("%s", newContact.email);
    printf("Enter address: ");
    scanf(" %[^\n]", newContact.address); // Read full address with spaces

    contacts[*numContacts] = newContact;
    (*numContacts)++;
    printf("\nContact added successfully.\n");
}


// Function to update a contact
void updateContact(struct Contact contacts[], int numContacts, char updateName[]) {
     printf("\n********************************************\n");
    printf("           Update Contact\n");
    printf("********************************************\n");

    for (int i = 0; i < numContacts; i++) {
        if (strcmp(contacts[i].name, updateName) == 0) {
            printf("Enter new phone number: ");
            scanf("%s", contacts[i].phoneNumber);
            printf("Enter new email: ");
            scanf("%s", contacts[i].email);
            printf("Enter new address: ");
            scanf("%s", contacts[i].address);
            printf("Contact updated successfully.\n");
            return;
        }
    }
    printf("Contact not found.\n");
}

// Function to search for a contact by name, phone number, email, or address (case-insensitive)
void searchContact(struct Contact contacts[], int numContacts, char searchParam[]) {
    printf("\n********************************************\n");
    printf("           Search Contact\n");
    printf("********************************************\n");

    int found = 0; // Flag to check if any contacts were found

    // Convert the search parameter to lowercase
    char searchParamLower[50];
    for (int i = 0; searchParam[i]; i++) {
        searchParamLower[i] = tolower(searchParam[i]);
    }
    searchParamLower[strlen(searchParam)] = '\0';

    for (int i = 0; i < numContacts; i++) {
        // Convert stored contact information to lowercase for comparison
        char storedNameLower[50];
        char storedPhoneNumberLower[15];
        char storedEmailLower[50];
        char storedAddressLower[100];

        for (int j = 0; contacts[i].name[j]; j++) {
            storedNameLower[j] = tolower(contacts[i].name[j]);
        }
        storedNameLower[strlen(contacts[i].name)] = '\0';

        for (int j = 0; contacts[i].phoneNumber[j]; j++) {
            storedPhoneNumberLower[j] = tolower(contacts[i].phoneNumber[j]);
        }
        storedPhoneNumberLower[strlen(contacts[i].phoneNumber)] = '\0';

        for (int j = 0; contacts[i].email[j]; j++) {
            storedEmailLower[j] = tolower(contacts[i].email[j]);
        }
        storedEmailLower[strlen(contacts[i].email)] = '\0';

        for (int j = 0; contacts[i].address[j]; j++) {
            storedAddressLower[j] = tolower(contacts[i].address[j]);
        }
        storedAddressLower[strlen(contacts[i].address)] = '\0';

        // Compare lowercase stored information with lowercase search parameter
        if (strstr(storedNameLower, searchParamLower) != NULL ||
            strstr(storedPhoneNumberLower, searchParamLower) != NULL ||
            strstr(storedEmailLower, searchParamLower) != NULL ||
            strstr(storedAddressLower, searchParamLower) != NULL) {
            if (!found) {
                printf("Contacts found:\n");
                found = 1;
            }
            printf("Name: %s\nPhone: %s\nEmail: %s\nAddress: %s\n",
                   contacts[i].name, contacts[i].phoneNumber,
                   contacts[i].email, contacts[i].address);
            printf("--------------------------------------------\n");
        }
    }

    if (!found) {
        printf("No contacts found for the given search parameter.\n");
    }
}


// Function to delete a contact
void deleteContact(struct Contact contacts[], int *numContacts, char deleteName[]) {
    printf("\n********************************************\n");
    printf("           Delete Contact\n");
    printf("********************************************\n");

    for (int i = 0; i < *numContacts; i++) {
        if (strcmp(contacts[i].name, deleteName) == 0) {
            // Shift all contacts after the deleted one to fill the gap
            for (int j = i; j < *numContacts - 1; j++) {
                contacts[j] = contacts[j + 1];
            }
            (*numContacts)--;
            printf("Contact deleted successfully.\n");
            return;
        }
    }
    printf("Contact not found.\n");
}

// Function to list all contacts
void listContacts(struct Contact contacts[], int numContacts) {
    printf("\n********************************************\n");
    printf("           List Contacts\n");
    printf("********************************************\n");

    for (int i = 0; i < numContacts; i++) {
        printf("Contact %d:\n", i + 1);
        printf("Name: %s\nPhone: %s\nEmail: %s\nAddress: %s\n",
               contacts[i].name, contacts[i].phoneNumber,
               contacts[i].email, contacts[i].address);
        printf("--------------------------------------------\n");
    }
}

int main() {
    struct Contact contacts[100]; // Array to hold contacts
    int numContacts = 0; // Number of contacts in the array

    int choice;
    char searchName[50];
    char updateName[50];
    char deleteName[50]; // Added for delete option

    while (1) {
        printf("\n********************************************\n");
        printf("    Contact Management System\n");
        printf("********************************************\n");
        printf("1. Add Contact\n");
        printf("2. Search Contact\n");
        printf("3. Update Contact\n");
        printf("4. Delete Contact\n");
        printf("5. List Contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addContact(contacts, &numContacts);
                break;
            case 2:
                printf("Enter name or number or email to search: ");
                scanf("%s", searchName);
                searchContact(contacts, numContacts, searchName);
                break;
            case 3:
                printf("Enter name to update: ");
                scanf("%s", updateName);
                updateContact(contacts, numContacts, updateName);
                break;
            case 4:
                printf("Enter name to delete: ");
                scanf("%s", deleteName);
                deleteContact(contacts, &numContacts, deleteName); // Call delete function
                break;
            case 5:
                listContacts(contacts, numContacts);
                break;
            case 6:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    }

    return 0;
}










