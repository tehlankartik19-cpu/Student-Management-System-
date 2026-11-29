
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define FILE_NAME "students.dat"
#define TEMP_FILE "temp.dat"
#define SUBJECTS 5

typedef struct {
    int roll;
    char name[50];
    int age;
    char course[50];
    float marks[SUBJECTS];
} Student;

// Function declarations
void addStudent(void);
void displayStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);
void inputStudentDetails(Student *s);
void displayOneStudent(Student s);
int rollExists(int roll);
int readInt(const char *message, int min, int max);
float readMarks(const char *message);
void readText(const char *message, char *str, int size);
float calculateTotal(Student s);
float calculatePercentage(Student s);

// Main function
int main(void) {
    int choice;

    do {
        printf("\n====================================\n");
        printf("       STUDENT MANAGEMENT SYSTEM\n");
        printf("====================================\n");

        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");

        printf("------------------------------------\n");

        choice = readInt("Enter your choice: ", 1, 6);

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                updateStudent();
                break;
            case 5:
                deleteStudent();
                break;
            case 6:
                printf("\nThank you for using the system!\n");
                break;
        }

    } while (choice != 6);

    return 0;
}

// Read an integer safely
int readInt(const char *message, int min, int max) {
    char input[100];
    char *end;
    long value;

    while (1) {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\nInput ended. Exiting.\n");
            exit(EXIT_FAILURE);
        }

        errno = 0;
        value = strtol(input, &end, 10);

        if (end == input || errno == ERANGE ||
            value < min || value > max) {
            printf("Invalid input! Enter a number between %d and %d.\n",
                   min, max);
            continue;
        }

        while (*end == ' ' || *end == '\t' ||
               *end == '\n' || *end == '\r') {
            end++;
        }

        if (*end != '\0') {
            printf("Please enter a valid whole number.\n");
            continue;
        }

        return (int)value;
    }
}

// Read text safely
void readText(const char *message, char *str, int size) {
    while (1) {
        printf("%s", message);

        if (fgets(str, size, stdin) == NULL) {
            printf("\nInput ended. Exiting.\n");
            exit(EXIT_FAILURE);
        }

        size_t len = strlen(str);

        if (len > 0 && str[len - 1] == '\n') {
            str[len - 1] = '\0';
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                // Clear extra input
            }
        }

        if (str[0] != '\0') {
            return;
        }

        printf("This field cannot be empty.\n");
    }
}

// Read marks
float readMarks(const char *message) {
    char input[100];
    char *end;
    float marks;

    while (1) {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\nInput ended. Exiting.\n");
            exit(EXIT_FAILURE);
        }

        errno = 0;
        marks = strtof(input, &end);

        while (*end == ' ' || *end == '\t' ||
               *end == '\n' || *end == '\r') {
            end++;
        }

        if (end == input || *end != '\0' ||
            errno == ERANGE || marks < 0 || marks > 100) {
            printf("Enter valid marks between 0 and 100.\n");
            continue;
        }

        return marks;
    }
}

// Calculate total marks
float calculateTotal(Student s) {
    float total = 0;

    for (int i = 0; i < SUBJECTS; i++) {
        total += s.marks[i];
    }

    return total;
}

// Calculate percentage
float calculatePercentage(Student s) {
    return calculateTotal(s) / SUBJECTS;
}

// Check whether roll number already exists
int rollExists(int roll) {
    FILE *fp = fopen(FILE_NAME, "rb");
    Student s;

    if (fp == NULL) {
        return 0;
    }

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.roll == roll) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// Enter student details
void inputStudentDetails(Student *s) {
    readText("Enter student name: ", s->name, sizeof(s->name));

    s->age = readInt("Enter student age: ", 1, 100);

    readText("Enter course name: ", s->course,
             sizeof(s->course));

    for (int i = 0; i < SUBJECTS; i++) {
        char message[60];

        snprintf(message, sizeof(message),
                 "Enter marks for subject %d (0-100): ", i + 1);

        s->marks[i] = readMarks(message);
    }
}

// Display one student
void displayOneStudent(Student s) {
    printf("\n------------------------------------\n");
    printf("Roll Number : %d\n", s.roll);
    printf("Name        : %s\n", s.name);
    printf("Age         : %d\n", s.age);
    printf("Course      : %s\n", s.course);

    for (int i = 0; i < SUBJECTS; i++) {
        printf("Subject %d Marks: %.2f\n",
               i + 1, s.marks[i]);
    }

    printf("Total Marks : %.2f / 500\n", calculateTotal(s));
    printf("Percentage  : %.2f%%\n",
           calculatePercentage(s));
    printf("------------------------------------\n");
}

// Add student
void addStudent(void) {
    FILE *fp;
    Student s;

    printf("\n--- ADD NEW STUDENT ---\n");

    s.roll = readInt("Enter roll number: ", 1, 1000000);

    if (rollExists(s.roll)) {
        printf("A student with this roll number already exists!\n");
        return;
    }

    inputStudentDetails(&s);

    fp = fopen(FILE_NAME, "ab");

    if (fp == NULL) {
        printf("Error opening student file!\n");
        return;
    }

    if (fwrite(&s, sizeof(Student), 1, fp) == 1) {
        printf("\nStudent added successfully!\n");
    } else {
        printf("\nError saving student record!\n");
    }

    fclose(fp);
}

// Display all students
void displayStudents(void) {
    FILE *fp = fopen(FILE_NAME, "rb");
    Student s;
    int count = 0;

    printf("\n--- ALL STUDENT RECORDS ---\n");

    if (fp == NULL) {
        printf("No student records found.\n");
        return;
    }

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        displayOneStudent(s);
        count++;
    }

    if (ferror(fp)) {
        printf("Error reading student records.\n");
    } else if (count == 0) {
        printf("No student records found.\n");
    } else {
        printf("\nTotal students: %d\n", count);
    }

    fclose(fp);
}

// Search student
void searchStudent(void) {
    FILE *fp = fopen(FILE_NAME, "rb");
    Student s;
    int roll, found = 0;

    printf("\n--- SEARCH STUDENT ---\n");

    roll = readInt("Enter roll number: ", 1, 1000000);

    if (fp == NULL) {
        printf("No student records found.\n");
        return;
    }

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.roll == roll) {
            displayOneStudent(s);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student not found!\n");
    }

    fclose(fp);
}

// Update student
void updateStudent(void) {
    FILE *fp = fopen(FILE_NAME, "rb+");
    Student s;
    int roll, found = 0;

    printf("\n--- UPDATE STUDENT ---\n");

    roll = readInt("Enter roll number to update: ",
                   1, 1000000);

    if (fp == NULL) {
        printf("No student records found.\n");
        return;
    }

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.roll == roll) {
            printf("\nCurrent student details:\n");
            displayOneStudent(s);

            printf("\nEnter updated details:\n");
            inputStudentDetails(&s);

            if (fseek(fp, -(long)sizeof(Student), SEEK_CUR) != 0) {
                printf("Error locating student record.\n");
                fclose(fp);
                return;
            }

            if (fwrite(&s, sizeof(Student), 1, fp) == 1) {
                printf("\nStudent updated successfully!\n");
            } else {
                printf("Error updating student record.\n");
            }

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student not found!\n");
    }

    fclose(fp);
}

// Delete student
void deleteStudent(void) {
    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *temp;
    Student s;
    int roll, found = 0;

    printf("\n--- DELETE STUDENT ---\n");

    roll = readInt("Enter roll number to delete: ",
                   1, 1000000);

    if (fp == NULL) {
        printf("No student records found.\n");
        return;
    }

    temp = fopen(TEMP_FILE, "wb");

    if (temp == NULL) {
        printf("Unable to create temporary file.\n");
        fclose(fp);
        return;
    }

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.roll == roll) {
            found = 1;
        } else {
            if (fwrite(&s, sizeof(Student), 1, temp) != 1) {
                printf("Error writing temporary file.\n");
                fclose(fp);
                fclose(temp);
                remove(TEMP_FILE);
                return;
            }
        }
    }

    if (ferror(fp)) {
        printf("Error reading student records.\n");
        fclose(fp);
        fclose(temp);
        remove(TEMP_FILE);
        return;
    }

    fclose(fp);

    if (fclose(temp) != 0) {
        printf("Error closing temporary file.\n");
        remove(TEMP_FILE);
        return;
    }

    if (!found) {
        printf("Student not found!\n");
        remove(TEMP_FILE);
        return;
    }

    if (remove(FILE_NAME) != 0) {
        printf("Error replacing student file.\n");
        remove(TEMP_FILE);
        return;
    }

    if (rename(TEMP_FILE, FILE_NAME) != 0) {
        printf("Error completing deletion. Backup may be needed.\n");
        return;
    }

    printf("\nStudent deleted successfully!\n");
}
