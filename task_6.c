#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define FILENAME "members.dat"
#define MAX_NAME_LENGTH 100
#define MAX_BATCH_LENGTH 20
#define MAX_DATE_LENGTH 11 // YYYY-MM-DD + null terminator

typedef struct {
    int studentID;
    char fullName[MAX_NAME_LENGTH];
    char batch[MAX_BATCH_LENGTH];
    char membershipType[MAX_BATCH_LENGTH]; // IEEE / ACM
    char registrationDate[MAX_DATE_LENGTH];
    char dateOfBirth[MAX_DATE_LENGTH];
    char interest[MAX_BATCH_LENGTH]; // IEEE/ACM/Both
} Student;

Student *students = NULL;
int studentCount = 0;
int studentCapacity = 0;

void resizeStudentArray() {
    if (studentCapacity == 0) {
        studentCapacity = 5;
        students = (Student *)malloc(sizeof(Student) * studentCapacity);
    } else {
        studentCapacity *= 2;
        students = (Student *)realloc(students, sizeof(Student) * studentCapacity);
    }
    if (students == NULL) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }
}

void saveDatabase() {
    FILE *file = fopen(FILENAME, "wb");
    if (file == NULL) {
        perror("Error opening file for writing");
        return;
    }
    fwrite(&studentCount, sizeof(int), 1, file);
    fwrite(students, sizeof(Student), studentCount, file);
    fclose(file);
    printf("Database saved successfully.\n");
}

void loadDatabase() {
    FILE *file = fopen(FILENAME, "rb");
    if (file == NULL) {
        printf("No existing database found. Starting fresh.\n");
        return;
    }

    fread(&studentCount, sizeof(int), 1, file);
    studentCapacity = studentCount;
    students = (Student *)malloc(sizeof(Student) * studentCapacity);
    if (students == NULL) {
        perror("Memory allocation failed during load");
        fclose(file);
        exit(EXIT_FAILURE);
    }
    fread(students, sizeof(Student), studentCount, file);
    fclose(file);
    printf("Database loaded successfully with %d records.\n", studentCount);
}

bool isStudentIDUnique(int id) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentID == id) {
            return false;
        }
    }
    return true;
}

void addStudent() {
    if (studentCount == studentCapacity) {
        resizeStudentArray();
    }

    Student newStudent;
    printf("\nEnter new student details:\n");
    printf("Student ID: ");
    scanf("%d", &newStudent.studentID);
    while (!isStudentIDUnique(newStudent.studentID)) {
        printf("ID already exists. Please enter a unique Student ID: ");
        scanf("%d", &newStudent.studentID);
    }
    printf("Full Name: ");
    scanf(" %[^]", newStudent.fullName);
    printf("Batch (CS, SE, Cyber Security, AI): ");
    scanf(" %[^]", newStudent.batch);
    printf("Membership Type (IEEE / ACM): ");
    scanf(" %[^]", newStudent.membershipType);
    printf("Registration Date (YYYY-MM-DD): ");
    scanf(" %[^]", newStudent.registrationDate);
    printf("Date of Birth (YYYY-MM-DD): ");
    scanf(" %[^]", newStudent.dateOfBirth);
    printf("Interest (IEEE/ACM/Both): ");
    scanf(" %[^]", newStudent.interest);

    students[studentCount++] = newStudent;
    printf("Student added.\n");
}

void updateStudent() {
    int id;
    printf("\nEnter Student ID to update: ");
    scanf("%d", &id);

    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentID == id) {
            printf("Found student %s. What do you want to update?\n", students[i].fullName);
            printf("1. Batch\n2. Membership Type\nEnter choice: ");
            int choice;
            scanf("%d", &choice);
            if (choice == 1) {
                printf("New Batch: ");
                scanf(" %[^]", students[i].batch);
            } else if (choice == 2) {
                printf("New Membership Type (IEEE / ACM): ");
                scanf(" %[^]", students[i].membershipType);
            } else {
                printf("Invalid choice.\n");
            }
            printf("Student record updated.\n");
            return;
        }
    }
    printf("Student with ID %d not found.\n", id);
}

void deleteStudent() {
    int id;
    printf("\nEnter Student ID to delete: ");
    scanf("%d", &id);

    int foundIndex = -1;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentID == id) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex != -1) {
        for (int i = foundIndex; i < studentCount - 1; i++) {
            students[i] = students[i+1];
        }
        studentCount--;
        printf("Student with ID %d deleted.\n", id);
    } else {
        printf("Student with ID %d not found.\n", id);
    }
}

void viewAllRegistrations() {
    if (studentCount == 0) {
        printf("\nNo student records available.\n");
        return;
    }
    printf("\n--- All Student Registrations ---\n");
    for (int i = 0; i < studentCount; i++) {
        printf("ID: %d, Name: %s, Batch: %s, Membership: %s, Reg Date: %s, DoB: %s, Interest: %s\n",
               students[i].studentID, students[i].fullName, students[i].batch,
               students[i].membershipType, students[i].registrationDate,
               students[i].dateOfBirth, students[i].interest);
    }
}

void generateBatchReport() {
    char targetBatch[MAX_BATCH_LENGTH];
    printf("\nEnter batch for report (e.g., AI): ");
    scanf(" %[^]", targetBatch);

    if (studentCount == 0) {
        printf("\nNo student records available to generate report.\n");
        return;
    }

    printf("\n--- Report for Batch: %s ---\n", targetBatch);
    bool found = false;
    for (int i = 0; i < studentCount; i++) {
        if (strcmp(students[i].batch, targetBatch) == 0) {
            printf("ID: %d, Name: %s, Membership: %s, Interest: %s\n",
                   students[i].studentID, students[i].fullName, students[i].membershipType, students[i].interest);
            found = true;
        }
    }
    if (!found) {
        printf("No students found in batch '%s'.\n", targetBatch);
    }
}

void displayMenu() {
    printf("\n--- Membership Manager Menu ---\n");
    printf("1. Register new student\n");
    printf("2. Update student information\n");
    printf("3. Delete student registration\n");
    printf("4. View all registrations\n");
    printf("5. Generate batch-wise report\n");
    printf("6. Exit\n");
    printf("Enter your choice: ");
}

int main() {
    loadDatabase();

    int choice;
    do {
        displayMenu();
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1: addStudent(); break;
            case 2: updateStudent(); break;
            case 3: deleteStudent(); break;
            case 4: viewAllRegistrations(); break;
            case 5: generateBatchReport(); break;
            case 6: saveDatabase(); break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    free(students);
    return 0;
}
