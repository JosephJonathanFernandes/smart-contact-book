#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME 50
#define MAX_PHONE 15
#define MAX_EMAIL 50
#define MAX_GROUP 20
#define MAX_DOB 11

typedef struct {
    char name[MAX_NAME];
    char phone[MAX_PHONE];
    char email[MAX_EMAIL];
    char group[MAX_GROUP];
    char dob[MAX_DOB];
    int favorite;
} Contact;

void addContact();
void displayContacts();
void searchContact();
void deleteContact();
void undoDelete();
void updateContact();
void exportToCSV();
void viewByGroup();
void viewFavorites();
void birthdayReminders();
void menu();

int main() {
    menu();
    return 0;
}

void addContact() {
    FILE *file = fopen("contacts.dat", "ab");
    if (!file) return;

    Contact c;
    printf("Enter Name: "); fgets(c.name, MAX_NAME, stdin); c.name[strcspn(c.name, "\n")] = 0;
    printf("Enter Phone: "); fgets(c.phone, MAX_PHONE, stdin); c.phone[strcspn(c.phone, "\n")] = 0;
    printf("Enter Email: "); fgets(c.email, MAX_EMAIL, stdin); c.email[strcspn(c.email, "\n")] = 0;
    printf("Enter Group: "); fgets(c.group, MAX_GROUP, stdin); c.group[strcspn(c.group, "\n")] = 0;
    printf("Enter DOB (DD/MM/YYYY): "); fgets(c.dob, MAX_DOB, stdin); c.dob[strcspn(c.dob, "\n")] = 0;
    printf("Mark as Favorite (1-Yes, 0-No): "); scanf("%d", &c.favorite); getchar();

    fwrite(&c, sizeof(Contact), 1, file);
    fclose(file);
    printf("Contact added!\n");
}

int compare(const void *a, const void *b) {
    return strcmp(((Contact*)a)->name, ((Contact*)b)->name);
}

void displayContacts() {
    FILE *file = fopen("contacts.dat", "rb");
    if (!file) return;
    Contact contacts[100];
    int count = 0;

    while (fread(&contacts[count], sizeof(Contact), 1, file)) count++;
    fclose(file);

    qsort(contacts, count, sizeof(Contact), compare);

    printf("\n--- All Contacts ---\n");
    for (int i = 0; i < count; i++) {
        printf("%s %s\nPhone: %s\nEmail: %s\nGroup: %s\nDOB: %s\n\n",
            contacts[i].favorite ? "⭐" : "  ", contacts[i].name,
            contacts[i].phone, contacts[i].email,
            contacts[i].group, contacts[i].dob);
    }
}

void searchContact() {
    FILE *file = fopen("contacts.dat", "rb");
    if (!file) return;

    int option;
    char query[50];
    Contact c;
    int found = 0;

    printf("Search by: 1.Name 2.Phone 3.Email: ");
    scanf("%d", &option); getchar();

    printf("Enter search text: ");
    fgets(query, 50, stdin); query[strcspn(query, "\n")] = 0;

    while (fread(&c, sizeof(Contact), 1, file)) {
        if ((option == 1 && strcmp(c.name, query) == 0) ||
            (option == 2 && strcmp(c.phone, query) == 0) ||
            (option == 3 && strcmp(c.email, query) == 0)) {
            printf("\nContact Found:\nName: %s\nPhone: %s\nEmail: %s\nGroup: %s\nDOB: %s\n",
                   c.name, c.phone, c.email, c.group, c.dob);
            found = 1; break;
        }
    }

    if (!found) printf("Not found.\n");
    fclose(file);
}

void deleteContact() {
    FILE *file = fopen("contacts.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");
    FILE *undo = fopen("undo.dat", "wb");
    if (!file || !temp || !undo) return;

    char name[MAX_NAME];
    printf("Enter Name to Delete: ");
    fgets(name, MAX_NAME, stdin); name[strcspn(name, "\n")] = 0;

    Contact c;
    int found = 0;
    while (fread(&c, sizeof(Contact), 1, file)) {
        if (strcmp(c.name, name) != 0)
            fwrite(&c, sizeof(Contact), 1, temp);
        else {
            fwrite(&c, sizeof(Contact), 1, undo);
            found = 1;
        }
    }

    fclose(file); fclose(temp); fclose(undo);
    remove("contacts.dat"); rename("temp.dat", "contacts.dat");
    printf(found ? "Deleted.\n" : "Not found.\n");
}

void undoDelete() {
    FILE *undo = fopen("undo.dat", "rb");
    FILE *file = fopen("contacts.dat", "ab");
    if (!undo || !file) return;

    Contact c;
    if (fread(&c, sizeof(Contact), 1, undo)) {
        fwrite(&c, sizeof(Contact), 1, file);
        printf("Undo successful.\n");
    } else printf("Nothing to undo.\n");
    fclose(undo); fclose(file);
}

void updateContact() {
    FILE *file = fopen("contacts.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");
    if (!file || !temp) return;

    char name[MAX_NAME];
    printf("Enter Name to Update: ");
    fgets(name, MAX_NAME, stdin); name[strcspn(name, "\n")] = 0;

    Contact c;
    int found = 0;
    while (fread(&c, sizeof(Contact), 1, file)) {
        if (strcmp(c.name, name) == 0) {
            printf("Enter New Phone: "); fgets(c.phone, MAX_PHONE, stdin); c.phone[strcspn(c.phone, "\n")] = 0;
            printf("Enter New Email: "); fgets(c.email, MAX_EMAIL, stdin); c.email[strcspn(c.email, "\n")] = 0;
            printf("Update Favorite (1-Yes, 0-No): "); scanf("%d", &c.favorite); getchar();
            found = 1;
        }
        fwrite(&c, sizeof(Contact), 1, temp);
    }
    fclose(file); fclose(temp);
    remove("contacts.dat"); rename("temp.dat", "contacts.dat");
    printf(found ? "Updated.\n" : "Not found.\n");
}

void exportToCSV() {
    FILE *file = fopen("contacts.dat", "rb");
    FILE *csv = fopen("contacts.csv", "w");
    if (!file || !csv) return;

    fprintf(csv, "Name,Phone,Email,Group,DOB,Favorite\n");
    Contact c;
    while (fread(&c, sizeof(Contact), 1, file)) {
        fprintf(csv, "%s,%s,%s,%s,%s,%d\n", c.name, c.phone, c.email, c.group, c.dob, c.favorite);
    }
    fclose(file); fclose(csv);
    printf("Exported to contacts.csv\n");
}

void viewByGroup() {
    FILE *file = fopen("contacts.dat", "rb");
    if (!file) return;

    char grp[MAX_GROUP];
    printf("Enter Group: ");
    fgets(grp, MAX_GROUP, stdin); grp[strcspn(grp, "\n")] = 0;

    Contact c;
    while (fread(&c, sizeof(Contact), 1, file)) {
        if (strcmp(c.group, grp) == 0) {
            printf("Name: %s\nPhone: %s\nEmail: %s\nDOB: %s\n\n",
                   c.name, c.phone, c.email, c.dob);
        }
    }
    fclose(file);
}

void viewFavorites() {
    FILE *file = fopen("contacts.dat", "rb");
    if (!file) return;
    Contact c;
    while (fread(&c, sizeof(Contact), 1, file)) {
        if (c.favorite)
            printf("⭐ %s - %s\n", c.name, c.phone);
    }
    fclose(file);
}

void birthdayReminders() {
    FILE *file = fopen("contacts.dat", "rb");
    if (!file) return;

    time_t t = time(NULL);
    struct tm *now = localtime(&t);
    char today[6]; // DD/MM
    sprintf(today, "%02d/%02d", now->tm_mday, now->tm_mon + 1);

    Contact c;
    int found = 0;
    while (fread(&c, sizeof(Contact), 1, file)) {
        if (strncmp(c.dob, today, 5) == 0) {
            printf("🎂 %s - Birthday Today!\n", c.name);
            found = 1;
        }
    }
    if (!found) printf("No birthdays today.\n");
    fclose(file);
}

void menu() {
    int choice;
    char password[20];
    printf("Enter Password (default: admin123): ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0;
    if (strcmp(password, "admin123") != 0) {
        printf("Access Denied.\n");
        return;
    }

    do {
        printf("\n--- Smart Contact Book ---\n");
        printf("1. Add Contact\n2. Display All Contacts\n3. Search Contact\n4. Delete Contact\n5. Update Contact\n6. Export to CSV\n7. Undo Delete\n8. View by Group\n9. View Favorites\n10. Birthday Reminders\n11. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice); getchar();

        switch (choice) {
            case 1: addContact(); break;
            case 2: displayContacts(); break;
            case 3: searchContact(); break;
            case 4: deleteContact(); break;
            case 5: updateContact(); break;
            case 6: exportToCSV(); break;
            case 7: undoDelete(); break;
            case 8: viewByGroup(); break;
            case 9: viewFavorites(); break;
            case 10: birthdayReminders(); break;
            case 11: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 11);
}
