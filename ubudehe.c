#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "UBUDEHE.txt"
#define MAXLINE 512

typedef struct {
    char nationalID[64];
    char names[64];
    char gender[8];
    char phone[20];
    char cell[64];
    char village[64];
    char startDate[16];
} Record;

void flushInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void trimNewline(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[len - 1] = '\0';
        len--;
    }
}

void readField(const char *prompt, char *buffer, int size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) != NULL) {
        trimNewline(buffer);
    } else {
        buffer[0] = '\0';
    }
}

void addRecord(void) {
    Record r;
    FILE *fp = fopen(FILENAME, "a");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        return;
    }

    readField("NationalID : ", r.nationalID, sizeof(r.nationalID));
    readField("Names      : ", r.names, sizeof(r.names));
    readField("Gender     : ", r.gender, sizeof(r.gender));
    readField("Phone      : ", r.phone, sizeof(r.phone));
    readField("Cell       : ", r.cell, sizeof(r.cell));
    readField("Village    : ", r.village, sizeof(r.village));
    readField("StartDate  : ", r.startDate, sizeof(r.startDate));

    fprintf(fp, "%s|%s|%s|%s|%s|%s|%s\n",
            r.nationalID, r.names, r.gender, r.phone,
            r.cell, r.village, r.startDate);

    fclose(fp);
    printf("\nRecord added successfully.\n");
}

int parseLine(char *line, Record *r) {
    char *token;
    char *fields[7];
    int i = 0;

    trimNewline(line);
    if (strlen(line) == 0) return 0;

    token = strtok(line, "|");
    while (token != NULL && i < 7) {
        fields[i++] = token;
        token = strtok(NULL, "|");
    }
    if (i < 7) return 0;

    strcpy(r->nationalID, fields[0]);
    strcpy(r->names, fields[1]);
    strcpy(r->gender, fields[2]);
    strcpy(r->phone, fields[3]);
    strcpy(r->cell, fields[4]);
    strcpy(r->village, fields[5]);
    strcpy(r->startDate, fields[6]);
    return 1;
}

void printRecord(const Record *r, int index) {
    printf("\n--- Record %d ---\n", index);
    printf("NationalID : %s\n", r->nationalID);
    printf("Names      : %s\n", r->names);
    printf("Gender     : %s\n", r->gender);
    printf("Phone      : %s\n", r->phone);
    printf("Cell       : %s\n", r->cell);
    printf("Village    : %s\n", r->village);
    printf("StartDate  : %s\n", r->startDate);
}

void viewRecords(void) {
    FILE *fp = fopen(FILENAME, "r");
    char line[MAXLINE];
    Record r;
    int count = 0;

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    printf("\n=== All UBUDEHE Records ===\n");
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (parseLine(line, &r)) {
            count++;
            printRecord(&r, count);
        }
    }
    fclose(fp);

    if (count == 0) {
        printf("No records found.\n");
    } else {
        printf("\nTotal records: %d\n", count);
    }
}

void editRecord(void) {
    char targetID[64];
    char line[MAXLINE];
    Record records[1000];
    int count = 0;
    int found = -1;
    int i;

    FILE *fp = fopen(FILENAME, "r");
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL && count < 1000) {
        if (parseLine(line, &records[count])) {
            count++;
        }
    }
    fclose(fp);

    readField("Enter NationalID to edit: ", targetID, sizeof(targetID));

    for (i = 0; i < count; i++) {
        if (strcmp(records[i].nationalID, targetID) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Record with NationalID %s not found.\n", targetID);
        return;
    }

    printf("\nCurrent record:\n");
    printRecord(&records[found], found + 1);
    printf("\nEnter new values:\n");

    readField("NationalID : ", records[found].nationalID, sizeof(records[found].nationalID));
    readField("Names      : ", records[found].names, sizeof(records[found].names));
    readField("Gender     : ", records[found].gender, sizeof(records[found].gender));
    readField("Phone      : ", records[found].phone, sizeof(records[found].phone));
    readField("Cell       : ", records[found].cell, sizeof(records[found].cell));
    readField("Village    : ", records[found].village, sizeof(records[found].village));
    readField("StartDate  : ", records[found].startDate, sizeof(records[found].startDate));

    fp = fopen(FILENAME, "w");
    if (fp == NULL) {
        printf("Error: could not open file for writing.\n");
        return;
    }
    for (i = 0; i < count; i++) {
        fprintf(fp, "%s|%s|%s|%s|%s|%s|%s\n",
                records[i].nationalID, records[i].names, records[i].gender,
                records[i].phone, records[i].cell, records[i].village,
                records[i].startDate);
    }
    fclose(fp);

    printf("\nRecord updated successfully.\n");
}

void deleteRecord(void) {
    char targetID[64];
    char line[MAXLINE];
    Record records[1000];
    int count = 0;
    int found = -1;
    int i;

    FILE *fp = fopen(FILENAME, "r");
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL && count < 1000) {
        if (parseLine(line, &records[count])) {
            count++;
        }
    }
    fclose(fp);

    readField("Enter NationalID to delete: ", targetID, sizeof(targetID));

    for (i = 0; i < count; i++) {
        if (strcmp(records[i].nationalID, targetID) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Record with NationalID %s not found.\n", targetID);
        return;
    }

    fp = fopen(FILENAME, "w");
    if (fp == NULL) {
        printf("Error: could not open file for writing.\n");
        return;
    }
    for (i = 0; i < count; i++) {
        if (i == found) continue;
        fprintf(fp, "%s|%s|%s|%s|%s|%s|%s\n",
                records[i].nationalID, records[i].names, records[i].gender,
                records[i].phone, records[i].cell, records[i].village,
                records[i].startDate);
    }
    fclose(fp);

    printf("\nRecord deleted successfully.\n");
}

int main(void) {
    int choice;
    char buffer[32];

    do {
        printf("\n=== UBUDEHE Records Management (Mayange Sector, Bugesera) ===\n\n");
        printf("1. Add New Record\n");
        printf("2. View All Records\n");
        printf("3. Edit Existing Record\n");
        printf("4. Delete Record\n");
        printf("0. Exit\n\n");
        printf("Enter choice: ");

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) break;
        choice = atoi(buffer);

        switch (choice) {
            case 1: addRecord(); break;
            case 2: viewRecords(); break;
            case 3: editRecord(); break;
            case 4: deleteRecord(); break;
            case 0: printf("\nGoodbye.\n"); break;
            default: printf("\nInvalid choice. Try again.\n");
        }
    } while (choice != 0);

    return 0;
}
