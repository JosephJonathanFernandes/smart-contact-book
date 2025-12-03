#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME 50
#define MAX_PHONE 15
#define MAX_EMAIL 50
#define MAX_GROUP 20
#define MAX_DOB 11
#define PASSWORD_ENV_VAR "SMART_CONTACT_BOOK_PASSWORD"
#define CONTACTS_FILE "contacts.dat"
#define UNDO_FILE "undo.dat"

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
static void promptLine(const char *label, char *buffer, size_t size);
static Contact *loadContacts(size_t *count);
static int persistContacts(const Contact *contacts, size_t count, const char *path, int overwrite);
static void sortContacts(Contact *contacts, size_t count);
static int readFavoriteFlag();
static void printContact(const Contact *c);
static void printError(const char *context);

int main() {
    menu();
    return 0;
}

void addContact() {
    Contact c = {0};
    promptLine("Enter Name", c.name, sizeof(c.name));
    promptLine("Enter Phone", c.phone, sizeof(c.phone));
    promptLine("Enter Email", c.email, sizeof(c.email));
    promptLine("Enter Group", c.group, sizeof(c.group));
    promptLine("Enter DOB (DD/MM/YYYY)", c.dob, sizeof(c.dob));
    c.favorite = readFavoriteFlag();

    if (!persistContacts(&c, 1, CONTACTS_FILE, 0))
        printError("saving contact");
    else
        printf("Contact added!\n");
}

int compare(const void *a, const void *b) {
    return strcmp(((Contact*)a)->name, ((Contact*)b)->name);
}

void displayContacts() {
    size_t count = 0;
    Contact *contacts = (Contact*)loadContacts(&count);
    if (!contacts) {
        printf("No contacts to display.\n");
        return;
    }

    sortContacts(contacts, count);
    printf("\n--- All Contacts ---\n");
    for (size_t i = 0; i < count; i++) printContact(&contacts[i]);
    free(contacts);
}

void searchContact() {
    size_t count = 0;
    Contact *contacts = (Contact*)loadContacts(&count);
    if (!contacts) {
        printf("No contacts to search.\n");
        return;
    }

    int option;
    printf("Search by: 1.Name 2.Phone 3.Email: ");
    if (scanf("%d", &option) != 1) {
        printf("Invalid choice.\n");
        while (getchar() != '\n');
        free(contacts);
        return;
    }
    getchar();

    char query[MAX_NAME];
    promptLine("Enter search text", query, sizeof(query));

    int found = 0;
    for (size_t i = 0; i < count; i++) {
        int match = 0;
        if (option == 1) match = strcmp(contacts[i].name, query) == 0;
        if (option == 2) match = strcmp(contacts[i].phone, query) == 0;
        if (option == 3) match = strcmp(contacts[i].email, query) == 0;
        if (match) {
            printf("\nContact Found:\n");
            printContact(&contacts[i]);
            found = 1;
            break;
        }
    }

    if (!found) printf("Not found.\n");
    free(contacts);
}

void deleteContact() {
    size_t count = 0;
    Contact *contacts = (Contact*)loadContacts(&count);
    if (!contacts) {
        printf("No contacts to delete.\n");
        return;
    }

    char target[MAX_NAME];
    promptLine("Enter Name to Delete", target, sizeof(target));

    size_t newCount = 0;
    Contact removed = {0};
    int found = 0;
    for (size_t i = 0; i < count; i++) {
        if (!found && strcmp(contacts[i].name, target) == 0) {
            removed = contacts[i];
            found = 1;
            continue;
        }
        contacts[newCount++] = contacts[i];
    }

    if (!found) {
        printf("Not found.\n");
        free(contacts);
        return;
    }

    if (!persistContacts(&removed, 1, UNDO_FILE, 1))
        printError("saving undo record");
    if (!persistContacts(contacts, newCount, CONTACTS_FILE, 1))
        printError("updating contacts file");
    else
        printf("Deleted.\n");

    free(contacts);
}

void undoDelete() {
    size_t count = 0;
    Contact *contacts = (Contact*)loadContacts(&count);
    FILE *undo = fopen(UNDO_FILE, "rb");
    if (!undo) {
        printf("No undo snapshot available.\n");
        free(contacts);
        return;
    }

    Contact restored = {0};
    int hasUndo = fread(&restored, sizeof(Contact), 1, undo) == 1;
    fclose(undo);

    if (!hasUndo) {
        printf("Nothing to undo.\n");
        free(contacts);
        return;
    }

    Contact *merged = realloc(contacts, (count + 1) * sizeof(Contact));
    if (!merged) {
        printError("expanding contact list");
        free(contacts);
        return;
    }

    merged[count++] = restored;
    if (!persistContacts(merged, count, CONTACTS_FILE, 1))
        printError("restoring contact");
    else
        printf("Undo successful.\n");

    free(merged);
}

void updateContact() {
    size_t count = 0;
    Contact *contacts = (Contact*)loadContacts(&count);
    if (!contacts) {
        printf("No contacts to update.\n");
        return;
    }

    char target[MAX_NAME];
    promptLine("Enter Name to Update", target, sizeof(target));

    int found = 0;
    for (size_t i = 0; i < count; i++) {
        if (strcmp(contacts[i].name, target) == 0) {
            promptLine("Enter New Phone", contacts[i].phone, sizeof(contacts[i].phone));
            promptLine("Enter New Email", contacts[i].email, sizeof(contacts[i].email));
            contacts[i].favorite = readFavoriteFlag();
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Not found.\n");
        free(contacts);
        return;
    }

    if (!persistContacts(contacts, count, CONTACTS_FILE, 1))
        printError("writing updated file");
    else
        printf("Updated.\n");

    free(contacts);
}

void exportToCSV() {
    size_t count = 0;
    Contact *contacts = (Contact*)loadContacts(&count);
    if (!contacts) {
        printf("No contacts to export.\n");
        return;
    }

    FILE *csv = fopen("contacts.csv", "w");
    if (!csv) {
        printError("opening CSV");
        free(contacts);
        return;
    }

    fprintf(csv, "Name,Phone,Email,Group,DOB,Favorite\n");
    for (size_t i = 0; i < count; i++) {
        fprintf(csv, "%s,%s,%s,%s,%s,%d\n", contacts[i].name, contacts[i].phone,
                                           contacts[i].email, contacts[i].group,
                                           contacts[i].dob, contacts[i].favorite);
    }
    fclose(csv);
    free(contacts);
    printf("Exported to contacts.csv\n");
}

void viewByGroup() {
    size_t count = 0;
    Contact *contacts = (Contact*)loadContacts(&count);
    if (!contacts) {
        printf("No contacts to view.\n");
        return;
    }

    char target[MAX_GROUP];
    promptLine("Enter Group", target, sizeof(target));

    for (size_t i = 0; i < count; i++) {
        if (strcmp(contacts[i].group, target) == 0)
            printContact(&contacts[i]);
    }
    free(contacts);
}

void viewFavorites() {
    size_t count = 0;
    Contact *contacts = (Contact*)loadContacts(&count);
    if (!contacts) {
        printf("No contacts to show.\n");
        return;
    }

    for (size_t i = 0; i < count; i++) {
        if (contacts[i].favorite)
            printf("⭐ %s - %s\n", contacts[i].name, contacts[i].phone);
    }
    free(contacts);
}

void birthdayReminders() {
    size_t count = 0;
    Contact *contacts = (Contact*)loadContacts(&count);
    if (!contacts) {
        printf("No contacts to inspect.\n");
        return;
    }

    time_t t = time(NULL);
    struct tm *now = localtime(&t);
    char today[6]; // DD/MM
    sprintf(today, "%02d/%02d", now->tm_mday, now->tm_mon + 1);

    int found = 0;
    for (size_t i = 0; i < count; i++) {
        if (strncmp(contacts[i].dob, today, 5) == 0) {
            printf("🎂 %s - Birthday Today!\n", contacts[i].name);
            found = 1;
        }
    }
    if (!found) printf("No birthdays today.\n");
    free(contacts);
}

void menu() {
    int choice;
    char password[20];
    printf("Enter Password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0;
    const char *expected = getenv(PASSWORD_ENV_VAR);
    if (!expected || strlen(expected) == 0) {
        fprintf(stderr, "Environment variable %s is not set.\n", PASSWORD_ENV_VAR);
        fprintf(stderr, "Set the variable before running the application.\n");
        return;
    }

    if (strcmp(password, expected) != 0) {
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

static void promptLine(const char *label, char *buffer, size_t size) {
    if (size == 0 || !label) return;
    printf("%s: ", label);
    if (fgets(buffer, size, stdin))
        buffer[strcspn(buffer, "\n")] = '\0';
    else if (size > 0)
        buffer[0] = '\0';
}

static Contact *loadContacts(size_t *count) {
    if (!count) return NULL;
    *count = 0;
    FILE *file = fopen(CONTACTS_FILE, "rb");
    if (!file) return NULL;

    size_t capacity = 8;
    Contact *contacts = malloc(capacity * sizeof(Contact));
    if (!contacts) {
        printError("allocating contacts");
        fclose(file);
        return NULL;
    }

    Contact temp;
    while (fread(&temp, sizeof(Contact), 1, file) == 1) {
        if (*count == capacity) {
            capacity *= 2;
            Contact *next = realloc(contacts, capacity * sizeof(Contact));
            if (!next) {
                printError("resizing contacts");
                free(contacts);
                fclose(file);
                return NULL;
            }
            contacts = next;
        }
        contacts[(*count)++] = temp;
    }
    fclose(file);

    if (*count == 0) {
        free(contacts);
        contacts = NULL;
    }
    return contacts;
}

static int persistContacts(const Contact *contacts, size_t count, const char *path, int overwrite) {
    const char *mode = overwrite ? "wb" : "ab";
    FILE *file = fopen(path, mode);
    if (!file) return 0;

    if (count > 0 && fwrite(contacts, sizeof(Contact), count, file) != count) {
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}

static void sortContacts(Contact *contacts, size_t count) {
    if (!contacts || count < 2) return;
    qsort(contacts, count, sizeof(Contact), compare);
}

static int readFavoriteFlag() {
    char buffer[4];
    int flag = -1;
    do {
        promptLine("Mark as Favorite (1=Yes, 0=No)", buffer, sizeof(buffer));
        if (sscanf(buffer, "%d", &flag) == 1 && (flag == 0 || flag == 1))
            return flag;
        printf("Please enter 0 or 1.\n");
    } while (1);
}

static void printContact(const Contact *c) {
    if (!c) return;
    printf("%s %s\nPhone: %s\nEmail: %s\nGroup: %s\nDOB: %s\n\n",
           c->favorite ? "⭐" : "  ", c->name,
           c->phone, c->email,
           c->group, c->dob);
}

static void printError(const char *context) {
    if (!context) return;
    int err = errno;
    fprintf(stderr, "Error %s: %s\n", context, strerror(err));
}
