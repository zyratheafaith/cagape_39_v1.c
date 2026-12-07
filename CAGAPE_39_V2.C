/*
Project Title: Typing Speed Records
Student Name: Zyra Thea Faith Cagape
Section: BSIT 1A
Date: December 7, 2026
Phase 2: Structures and Pointers
*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_RECORDS 100
#define NAME_LEN 50
#define SENTENCE_LEN 200

typedef struct {
    char studentName[NAME_LEN];
    char typedSentence[SENTENCE_LEN];
    int timeSeconds;
} TypingRecord;

/* Removes the newline added by fgets. */
void removeNewline(char text[]) {
    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n') text[len - 1] = '\0';
}

/* Reads a non-empty line and prevents text from overflowing the array. */
void readLine(const char prompt[], char destination[], int size) {
    int ch;
    do {
        printf("%s", prompt);
        if (fgets(destination, size, stdin) == NULL) {
            destination[0] = '\0';
            return;
        }
        if (strchr(destination, '\n') == NULL) {
            while ((ch = getchar()) != '\n' && ch != EOF) { }
        }
        removeNewline(destination);
        if (strlen(destination) == 0) printf("Input cannot be empty. Try again.\n");
    } while (strlen(destination) == 0);
}

/* Converts a student's name to consistent proper case. */
void formatName(char name[]) {
    int i, newWord = 1;
    for (i = 0; name[i] != '\0'; i++) {
        if (isspace((unsigned char)name[i])) newWord = 1;
        else if (newWord) {
            name[i] = (char)toupper((unsigned char)name[i]);
            newWord = 0;
        } else {
            name[i] = (char)tolower((unsigned char)name[i]);
        }
    }
}

/* Counts words in the sentence. */
int countWords(const char sentence[]) {
    int i, words = 0, insideWord = 0;
    for (i = 0; sentence[i] != '\0'; i++) {
        if (isspace((unsigned char)sentence[i])) insideWord = 0;
        else if (!insideWord) {
            words++;
            insideWord = 1;
        }
    }
    return words;
}

/* Calculates words per minute. */
double calculateWPM(const char sentence[], int seconds) {
    if (seconds <= 0) return 0.0;
    return (double)countWords(sentence) * 60.0 / seconds;
}

/* Reads a valid positive number of seconds. */
int readPositiveTime(void) {
    char input[30], extra;
    int seconds;
    while (1) {
        readLine("Enter time in seconds: ", input, sizeof(input));
        if (sscanf(input, "%d %c", &seconds, &extra) == 1 && seconds > 0)
            return seconds;
        printf("Invalid time. Enter a whole number greater than zero.\n");
    }
}

/* Adds a record and changes the caller's count through a pointer. */
void addRecord(TypingRecord records[], int *count) {
    if (*count >= MAX_RECORDS) {
        printf("The record list is full.\n");
        return;
    }
    readLine("Enter student name: ", records[*count].studentName, NAME_LEN);
    formatName(records[*count].studentName);
    readLine("Enter typed sentence: ", records[*count].typedSentence, SENTENCE_LEN);
    records[*count].timeSeconds = readPositiveTime();
    (*count)++;
    printf("Record added successfully.\n");
}

/* Displays one record using a structure pointer and the -> operator. */
void displayOne(TypingRecord *record, int number) {
    printf("%-4d %-22s %-35.35s %-10d %8.2f\n",
           number, record->studentName, record->typedSentence,
           record->timeSeconds,
           calculateWPM(record->typedSentence, record->timeSeconds));
}

/* Displays every record. */
void displayRecords(TypingRecord records[], int count) {
    int i;
    if (count == 0) {
        printf("No records available.\n");
        return;
    }
    printf("\n%-4s %-22s %-35s %-10s %8s\n",
           "No.", "Student", "Typed Sentence", "Seconds", "WPM");
    printf("-------------------------------------------------------------------------------\n");
    for (i = 0; i < count; i++) displayOne(&records[i], i + 1);
}

/* Updates a record through a pointer parameter. */
void updateRecord(TypingRecord *record) {
    char input[30];
    int choice;
    printf("1. Student name\n2. Typed sentence\n3. Time in seconds\n");
    readLine("Choose field to update: ", input, sizeof(input));
    if (sscanf(input, "%d", &choice) != 1) choice = 0;

    if (choice == 1) {
        readLine("Enter new student name: ", record->studentName, NAME_LEN);
        formatName(record->studentName);
    } else if (choice == 2) {
        readLine("Enter new typed sentence: ", record->typedSentence, SENTENCE_LEN);
    } else if (choice == 3) {
        record->timeSeconds = readPositiveTime();
    } else {
        printf("Invalid field choice.\n");
        return;
    }
    printf("Record updated successfully.\n");
}

/* Selects and updates an existing record. */
void chooseUpdate(TypingRecord records[], int count) {
    char input[30];
    int position;
    if (count == 0) {
        printf("No records to update.\n");
        return;
    }
    displayRecords(records, count);
    readLine("Enter record number to update: ", input, sizeof(input));
    if (sscanf(input, "%d", &position) != 1 || position < 1 || position > count) {
        printf("Invalid record number.\n");
        return;
    }
    updateRecord(&records[position - 1]);
}

/* Deletes a record and shifts the remaining structures. */
void deleteRecord(TypingRecord records[], int *count) {
    char input[30];
    int position, i;
    if (*count == 0) {
        printf("No records to delete.\n");
        return;
    }
    displayRecords(records, *count);
    readLine("Enter record number to delete: ", input, sizeof(input));
    if (sscanf(input, "%d", &position) != 1 || position < 1 || position > *count) {
        printf("Invalid record number.\n");
        return;
    }
    for (i = position - 1; i < *count - 1; i++) {
        records[i] = records[i + 1];
    }
    (*count)--;
    printf("Record deleted successfully.\n");
}

/* Searches student names using a case-insensitive partial match. */
void searchRecord(TypingRecord records[], int count) {
    char keyword[NAME_LEN];
    int i, j, found = 0;
    readLine("Enter student name or part of name to search: ", keyword, NAME_LEN);
    printf("\nSearch results:\n");
    printf("%-4s %-22s %-35s %-10s %8s\n",
           "No.", "Student", "Typed Sentence", "Seconds", "WPM");
    for (i = 0; i < count; i++) {
        for (j = 0; records[i].studentName[j] != '\0' && keyword[j] != '\0'; j++) {
            if (tolower((unsigned char)records[i].studentName[j]) !=
                tolower((unsigned char)keyword[j])) break;
        }
        if (keyword[j] == '\0') {
            displayOne(&records[i], i + 1);
            found = 1;
        }
    }
    if (!found) printf("No matching student found.\n");
}

/* Sorts whole structures by student name from A to Z. */
void sortByName(TypingRecord records[], int count) {
    int i, j;
    TypingRecord temp;
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if (strcmp(records[j].studentName, records[j + 1].studentName) > 0) {
                temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }
    printf("Records sorted by student name (A-Z).\n");
}

/* Sorts whole structures by time, from fastest to slowest. */
void sortByTime(TypingRecord records[], int count) {
    int i, j;
    TypingRecord temp;
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if (records[j].timeSeconds > records[j + 1].timeSeconds) {
                temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }
    printf("Records sorted by time (lowest seconds first).\n");
}

/* Displays the main menu. */
void showMenu(void) {
    printf("\n========== TYPING SPEED RECORDS ==========\n");
    printf("1. Add Record\n");
    printf("2. Display All Records\n");
    printf("3. Update Record\n");
    printf("4. Delete Record\n");
    printf("5. Search Student\n");
    printf("6. Sort by Student Name (A-Z)\n");
    printf("7. Sort by Time (Fastest First)\n");
    printf("8. Exit\n");
}

/* Preloads five sample records. */
void loadSamples(TypingRecord records[], int *count) {
    strcpy(records[0].studentName, "Ana Cruz");
    strcpy(records[0].typedSentence, "Practice makes progress every day.");
    records[0].timeSeconds = 20;

    strcpy(records[1].studentName, "Ben Santos");
    strcpy(records[1].typedSentence, "Learning to type takes patience.");
    records[1].timeSeconds = 25;

    strcpy(records[2].studentName, "Carlo Reyes");
    strcpy(records[2].typedSentence, "Technology helps people communicate.");
    records[2].timeSeconds = 22;

    strcpy(records[3].studentName, "Dina Lopez");
    strcpy(records[3].typedSentence, "Accuracy is important when typing.");
    records[3].timeSeconds = 18;

    strcpy(records[4].studentName, "Eric Garcia");
    strcpy(records[4].typedSentence, "Small improvements lead to better skills.");
    records[4].timeSeconds = 30;

    *count = 5;
}

int main(void) {
    TypingRecord records[MAX_RECORDS];
    int count = 0, choice;
    char input[30];

    loadSamples(records, &count);
    do {
        showMenu();
        readLine("Enter your choice: ", input, sizeof(input));
        if (sscanf(input, "%d", &choice) != 1) choice = 0;

        switch (choice) {
            case 1:
                addRecord(records, &count);
                break;
            case 2:
                displayRecords(records, count);
                break;
            case 3:
                chooseUpdate(records, count);
                break;
            case 4:
                deleteRecord(records, &count);
                break;
            case 5:
                if (count == 0) printf("No records available.\n");
                else searchRecord(records, count);
                break;
            case 6:
                sortByName(records, count);
                break;
            case 7:
                sortByTime(records, count);
                break;
            case 8:
                printf("Thank you for using Typing Speed Records!\n");
                break;
            default:
                printf("Invalid menu choice. Please select 1 to 8.\n");
        }
    } while (choice != 8);

    return 0;
}
