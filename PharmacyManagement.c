#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Medicine {
    int medID;
    char name[50];
    char company[50];
    float price;
    int quantity;
};

void addRecord();
void displayRecords();
void insertRecord();
void deleteRecord();
void searchRecord();

int main() {
    int choice;
    while (1) {
        printf("\n========== MEDICINE STORE MANAGEMENT SYSTEM ==========\n");
        printf("1. Add Medicine Records\n");
        printf("2. Display All Records\n");
        printf("3. Insert New Record\n");
        printf("4. Delete a Record\n");
        printf("5. Search a Record\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addRecord(); break;
            case 2: displayRecords(); break;
            case 3: insertRecord(); break;
            case 4: deleteRecord(); break;
            case 5: searchRecord(); break;
            case 6: exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void addRecord() {
    FILE *fp;
    struct Medicine m;
    char ch;
    fp = fopen("medicine.txt", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    do {
        printf("\n Enter Medicine ID: ");
        scanf("%d", &m.medID);
        printf("Enter Medicine Name (no spaces): ");
        scanf("%s", m.name);
        printf("Enter Company Name (no spaces): ");
        scanf("%s", m.company);
        printf("Enter Price: ");
        scanf("%f", &m.price);
        printf("Enter Quantity: ");
        scanf("%d", &m.quantity);
        fprintf(fp, "%d %s %s %.2f %d\n", m.medID, m.name, m.company, m.price, m.quantity);
        printf("Add another record? (y/n): ");
        scanf(" %c", &ch);
    } while (ch == 'y' || ch == 'Y');
    fclose(fp);
    printf("Record(s) added successfully!\n");
}

void displayRecords() {
    FILE *fp;
    struct Medicine m;
    fp = fopen("medicine.txt", "r");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }
    printf("\n%-10s %-20s %-20s %-10s %-10s\n", "MedID", "Name", "Company", "Price", "Quantity");
    printf("---------------------------------------------------------------\n");
    while (fscanf(fp, "%d %s %s %f %d", &m.medID, m.name, m.company, &m.price, &m.quantity) == 5) {
        printf("%-10d %-20s %-20s %-10.2f %-10d\n", m.medID, m.name, m.company, m.price, m.quantity);
    }
    fclose(fp);
}

void insertRecord() {
    addRecord();
}

void deleteRecord() {
    FILE *fp, *temp;
    struct Medicine m;
    int id, found = 0;
    fp = fopen("medicine.txt", "r");
    temp = fopen("temp.txt", "w");
    if (fp == NULL || temp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    printf("Enter Medicine ID to delete: ");
    scanf("%d", &id);
    while (fscanf(fp, "%d %s %s %f %d", &m.medID, m.name, m.company, &m.price, &m.quantity) == 5) {
        if (m.medID != id)
            fprintf(temp, "%d %s %s %.2f %d\n", m.medID, m.name, m.company, m.price, m.quantity);
        else
            found = 1;
    }
    fclose(fp);
    fclose(temp);
    remove("medicine.txt");
    rename("temp.txt", "medicine.txt");
    if (found)
        printf("Record deleted successfully.\n");
    else
        printf("Record not found.\n");
}

void searchRecord() {
    FILE *fp;
    struct Medicine m;
    int id, found = 0;
    fp = fopen("medicine.txt", "r");
    if (fp == NULL) {
        printf("No data found!\n");
        return;
    }
    printf("Enter Medicine ID to search: ");
    scanf("%d", &id);
    while (fscanf(fp, "%d %s %s %f %d", &m.medID, m.name, m.company, &m.price, &m.quantity) == 5) {
        if (m.medID == id) {
            printf("\nRecord Found:\n");
            printf("Medicine ID: %d\n", m.medID);
            printf("Name: %s\n", m.name);
            printf("Company: %s\n", m.company);
            printf("Price: %.2f\n", m.price);
            printf("Quantity: %d\n", m.quantity);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("Record not found!\n");
    fclose(fp);
}
