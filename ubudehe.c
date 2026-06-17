#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "UBUDEHE.txt"
#define TEMP_FILE "UBUDEHE_temp.txt"
#define LINE_SIZE 256

typedef struct {
    char nationalID[20];
    char names[50];
    char gender[10];
    char phone[20];
    char cell[30];
    char village[30];
    char startDate[20];
} Person;

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void readLine(const char *prompt, char *buffer, int size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n')
            buffer[len - 1] = '\0';
    }
}

void printRecord(const Person *p) {
    printf("------------------------------------\n");
    printf("NationalID : %s\n", p->nationalID);
    printf("Names      : %s\n", p->names);
    printf("Gender     : %s\n", p->gender);
    printf("Phone      : %s\n", p->phone);
    printf("Cell       : %s\n", p->cell);
    printf("Village    : %s\n", p->village);
    printf("StartDate  : %s\n", p->startDate);
}

int parseLine(char *line, Person *p) {
    char *token;
    char *fields[7];
    int i = 0;

    size_t len = strlen(line);
    if (len > 0 && line[len - 1] == '\n') line[len - 1] = '\0';

    token = strtok(line, "|");
    while (token != NULL && i < 7) {
        fields[i++] = token;
        token = strtok(NULL, "|");
    }
    if (i < 7) return 0;

    strncpy(p->nationalID, fields[0], sizeof(p->nationalID) - 1);
    strncpy(p->names,      fields[1], sizeof(p->names) - 1);
    strncpy(p->gender,     fields[2], sizeof(p->gender) - 1);
    strncpy(p->phone,      fields[3], sizeof(p->phone) - 1);
    strncpy(p->cell,       fields[4], sizeof(p->cell) - 1);
    strncpy(p->village,    fields[5], sizeof(p->village) - 1);
    strncpy(p->startDate,  fields[6], sizeof(p->startDate) - 1);
    return 1;
}

void writeRecord(FILE *fp, const Person *p) {
    fprintf(fp, "%s|%s|%s|%s|%s|%s|%s\n",
            p->nationalID, p->names, p->gender,
            p->phone, p->cell, p->village, p->startDate);
}

int recordExists(const char *id) {
    FILE *fp = fopen(FILENAME, "r");
    char line[LINE_SIZE];
    Person p;
    if (!fp) return 0;
    while (fgets(line, sizeof(line), fp)) {
        if (parseLine(line, &p) && strcmp(p.nationalID, id) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void addRecord(void) {
    Person p;
    FILE *fp;
    char id[20];

    printf("\n--- Add New Record ---\n");
    readLine("Enter National ID : ", id, sizeof(id));

    if (recordExists(id)) {
        printf(">> A record with this National ID already exists.\n");
        return;
    }
    strcpy(p.nationalID, id);

    readLine("Enter Names       : ", p.names,     sizeof(p.names));
    readLine("Enter Gender (M/F): ", p.gender,    sizeof(p.gender));
    readLine("Enter Phone       : ", p.phone,     sizeof(p.phone));
    readLine("Enter Cell        : ", p.cell,      sizeof(p.cell));
    readLine("Enter Village     : ", p.village,   sizeof(p.village));
    readLine("Enter Start Date (YYYY-MM-DD): ", p.startDate, sizeof(p.startDate));

    fp = fopen(FILENAME, "a");
    if (!fp) {
        printf(">> Error: cannot open %s for writing.\n", FILENAME);
        return;
    }
    writeRecord(fp, &p);
    fclose(fp);
    printf(">> Record added successfully.\n");
}

void viewRecords(void) {
    FILE *fp = fopen(FILENAME, "r");
    char line[LINE_SIZE];
    Person p;
    int count = 0;

    if (!fp) {
        printf("\n>> No records found (file does not exist yet).\n");
        return;
    }

    printf("\n========== ALL UBUDEHE RECORDS ==========\n");
    while (fgets(line, sizeof(line), fp)) {
        if (parseLine(line, &p)) {
            printRecord(&p);
            count++;
        }
    }
    fclose(fp);

    if (count == 0)
        printf(">> The file is empty.\n");
    else
        printf("------------------------------------\nTotal records: %d\n", count);
}

void editRecord(void) {
    FILE *fp, *temp;
    char line[LINE_SIZE];
    char id[20];
    Person p;
    int found = 0;

    printf("\n--- Edit Record ---\n");
    readLine("Enter National ID to edit: ", id, sizeof(id));

    fp = fopen(FILENAME, "r");
    if (!fp) {
        printf(">> No records found.\n");
        return;
    }
    temp = fopen(TEMP_FILE, "w");
    if (!temp) {
        printf(">> Error creating temp file.\n");
        fclose(fp);
        return;
    }

    while (fgets(line, sizeof(line), fp)) {
        if (!parseLine(line, &p)) continue;

        if (strcmp(p.nationalID, id) == 0) {
            found = 1;
            printf("\nCurrent record:\n");
            printRecord(&p);
            printf("\nEnter new values:\n");

            readLine("New Names       : ", p.names,    sizeof(p.names));
            readLine("New Gender (M/F): ", p.gender,   sizeof(p.gender));
            readLine("New Phone       : ", p.phone,    sizeof(p.phone));
            readLine("New Cell        : ", p.cell,     sizeof(p.cell));
            readLine("New Village     : ", p.village,  sizeof(p.village));
            readLine("New Start Date  : ", p.startDate,sizeof(p.startDate));
        }
        writeRecord(temp, &p);
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        remove(FILENAME);
        rename(TEMP_FILE, FILENAME);
        printf(">> Record updated successfully.\n");
    } else {
        remove(TEMP_FILE);
        printf(">> No record found with National ID '%s'.\n", id);
    }
}

void deleteRecord(void) {
    FILE *fp, *temp;
    char line[LINE_SIZE];
    char id[20];
    Person p;
    int found = 0;

    printf("\n--- Delete Record ---\n");
    readLine("Enter National ID to delete: ", id, sizeof(id));

    fp = fopen(FILENAME, "r");
    if (!fp) {
        printf(">> No records found.\n");
        return;
    }
    temp = fopen(TEMP_FILE, "w");
    if (!temp) {
        printf(">> Error creating temp file.\n");
        fclose(fp);
        return;
    }

    while (fgets(line, sizeof(line), fp)) {
        char copy[LINE_SIZE];
        strcpy(copy, line);
        if (!parseLine(copy, &p)) continue;

        if (strcmp(p.nationalID, id) == 0) {
            found = 1;
            continue;
        }
        writeRecord(temp, &p);
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        remove(FILENAME);
        rename(TEMP_FILE, FILENAME);
        printf(">> Record deleted successfully.\n");
    } else {
        remove(TEMP_FILE);
        printf(">> No record found with National ID '%s'.\n", id);
    }
}

int main(void) {
    int choice;
    char buffer[20];

    do {
        printf("\n=== UBUDEHE Records Management (Mayange Sector, Bugesera) ===\n");
        printf("1. Add New Record\n");
        printf("2. View All Records\n");
        printf("3. Edit Existing Record\n");
        printf("4. Delete Record\n");
        printf("0. Exit\n");
        printf("Enter choice: ");

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) break;
        choice = atoi(buffer);

        switch (choice) {
            case 1: addRecord();    break;
            case 2: viewRecords();  break;
            case 3: editRecord();   break;
            case 4: deleteRecord(); break;
            case 0: printf("Program closed. Goodbye!\n"); break;
            default: printf(">> Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    return 0;
}
