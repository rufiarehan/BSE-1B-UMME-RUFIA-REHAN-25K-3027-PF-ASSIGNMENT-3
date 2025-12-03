#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int studentID;
    char fullName[100];
    char batch[20];           
    char membershipType[10];  
    char registrationDate[11];
    char dateOfBirth[11];     
    char interest[10];       
} Student;

int loadDatabase(const char *filename, Student **students, int *count);
int saveDatabase(const char *filename, Student *students, int count);
int addStudent(Student s, const char *filename);
int findStudentByID(Student *students, int count, int studentID);
void updateStudent(Student *students, int count, int studentID);
void deleteStudent(Student **students, int *count, int studentID);
void displayAllStudents(Student *students, int count);
void batchReport(Student *students, int count, char *batch);

int loadDatabase(const char *filename, Student **students, int *count) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        *students = NULL;
        *count = 0;
        return 0; 
    }

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp);

    *count = size / sizeof(Student);
    *students = (Student *)malloc(sizeof(Student) * (*count));
    if (*students == NULL) {
        fclose(fp);
        return -1; 
    }

    fread(*students, sizeof(Student), *count, fp);
    fclose(fp);
    return 1;
}

int saveDatabase(const char *filename, Student *students, int count) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        printf("Error: Cannot open file for writing.\n");
        return 0;
    }
    fwrite(students, sizeof(Student), count, fp);
    fclose(fp);
    return 1;
}

int addStudent(Student s, const char *filename) {
    FILE *fp = fopen(filename, "ab");
    if (!fp) {
        printf("Error: Cannot open file for appending.\n");
        return 0;
    }
    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);
    return 1;
}

int findStudentByID(Student *students, int count, int studentID) {
	int i;
    for ( i = 0; i < count; i++) {
        if (students[i].studentID == studentID)
            return i;
    }
    return -1;
}

void updateStudent(Student *students, int count, int studentID) {
    int index = findStudentByID(students, count, studentID);
    if (index == -1) {
        printf("Student with ID %d not found.\n", studentID);
        return;
    }

    printf("Enter new batch (CS/SE/Cyber Security/AI): ");
    scanf(" %[^\n]", students[index].batch);
    printf("Enter new membership type (IEEE/ACM): ");
    scanf(" %[^\n]", students[index].membershipType);

    printf("Record updated successfully!\n");
}


void deleteStudent(Student **students, int *count, int studentID) {
    int index = findStudentByID(*students, *count, studentID);
    if (index == -1) {
        printf("Student with ID %d not found.\n", studentID);
        return;
    }
int i;
    for (i = index; i < (*count) - 1; i++)
        (*students)[i] = (*students)[i + 1];

    *count -= 1;
    *students = realloc(*students, sizeof(Student) * (*count));
    printf("Student deleted successfully!\n");
}

void displayAllStudents(Student *students, int count) {
    if (count == 0) {
        printf("No students registered.\n");
        return;
    }
    printf("\n%-5s %-20s %-15s %-10s %-12s %-12s %-8s\n",
           "ID", "Name", "Batch", "Membership", "Reg Date", "DOB", "Interest");
           int i;
    for ( i = 0; i < count; i++) {
        printf("%-5d %-20s %-15s %-10s %-12s %-12s %-8s\n",
               students[i].studentID,
               students[i].fullName,
               students[i].batch,
               students[i].membershipType,
               students[i].registrationDate,
               students[i].dateOfBirth,
               students[i].interest);
    }
}

void batchReport(Student *students, int count, char *batch) {
    printf("\nBatch-wise report for %s:\n", batch);
    printf("%-5s %-20s %-10s %-8s\n", "ID", "Name", "Membership", "Interest");
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(students[i].batch, batch) == 0) {
            printf("%-5d %-20s %-10s %-8s\n",
                   students[i].studentID,
                   students[i].fullName,
                   students[i].membershipType,
                   students[i].interest);
        }
    }
}


int main() {
    Student *students = NULL;
    int count = 0;
    int choice;

    loadDatabase("members.dat", &students, &count);

    do {
        printf("\n=== IEEE/ACM Membership Manager ===\n");
        printf("1. Register New Student\n");
        printf("2. Update Student Record\n");
        printf("3. Delete Student Record\n");
        printf("4. View All Students\n");
        printf("5. Generate Batch Report\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Student s;
            printf("Enter Student ID: ");
            scanf("%d", &s.studentID);

            if (findStudentByID(students, count, s.studentID) != -1) {
                printf("Student ID already exists!\n");
                continue;
            }

            printf("Enter Full Name: ");
            scanf(" %[^\n]", s.fullName);
            printf("Enter Batch (CS/SE/Cyber Security/AI): ");
            scanf(" %[^\n]", s.batch);
            printf("Enter Membership Type (IEEE/ACM): ");
            scanf(" %[^\n]", s.membershipType);
            printf("Enter Registration Date (YYYY-MM-DD): ");
            scanf(" %[^\n]", s.registrationDate);
            printf("Enter Date of Birth (YYYY-MM-DD): ");
            scanf(" %[^\n]", s.dateOfBirth);
            printf("Enter Interest (IEEE/ACM/Both): ");
            scanf(" %[^\n]", s.interest);

            students = realloc(students, sizeof(Student) * (count + 1));
            students[count++] = s;
            addStudent(s, "members.dat");
            printf("Student added successfully!\n");
        } else if (choice == 2) {
            int id;
            printf("Enter Student ID to update: ");
            scanf("%d", &id);
            updateStudent(students, count, id);
            saveDatabase("members.dat", students, count);
        } else if (choice == 3) {
            int id;
            printf("Enter Student ID to delete: ");
            scanf("%d", &id);
            deleteStudent(&students, &count, id);
            saveDatabase("members.dat", students, count);
        } else if (choice == 4) {
            displayAllStudents(students, count);
        } else if (choice == 5) {
            char batch[20];
            printf("Enter batch for report (CS/SE/Cyber Security/AI): ");
            scanf(" %[^\n]", batch);
            batchReport(students, count, batch);
        } else if (choice == 6) {
            saveDatabase("members.dat", students, count);
            printf("Exiting program. Goodbye!\n");
        } else {
            printf("Invalid choice! Try again.\n");
        }

    } while (choice != 6);

    free(students);
    return 0;
}



