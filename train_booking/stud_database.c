#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RECORDS 100
#define FILENAME "student_database.dat"

typedef struct {
    char studentId[20];
    char name[50];
    char dob[11];  // DD-MM-YYYY format
    float matricPercent;
    float interPercent;
    float gradPercent;
    char contact[15];
    char email[50];
} Student;

Student database[MAX_RECORDS];
int recordCount = 0;

// Function prototypes
void displayMenu();
void addRecord();
void printRecords();
void saveDatabase();
void loadDatabase();
void deleteRecord();
void editRecord();
void findRecord();
void reverseDisplay();
int validateStudentId(const char *id);
int isDuplicateId(const char *id);

int main() {
    loadDatabase();
    
    char choice;
    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf(" %c", &choice);
        choice = tolower(choice);
        
        switch(choice) {
            case 'a': addRecord(); break;
            case 'p': printRecords(); break;
            case 's': saveDatabase(); break;
            case 'd': deleteRecord(); break;
            case 'e': editRecord(); break;
            case 'f': findRecord(); break;
            case 'r': reverseDisplay(); break;
            case 'q': saveDatabase(); printf("Exiting...\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }
    } while(choice != 'q');
    
    return 0;
}

void displayMenu() {
    printf("\n------------------MENU---------------------------\n");
    printf("a/A : Add a new student record\n");
    printf("p/P : Print the records from database\n");
    printf("s/S : Save the database in a file\n");
    printf("d/D : Delete a record\n");
    printf("e/E : Edit a record\n");
    printf("f/F : Find a student\n");
    printf("r/R : Reverse the records of current display\n");
    printf("q/Q : Quit from app\n");
    printf("-------------------------------------------------\n");
}

void addRecord() {
    if(recordCount >= MAX_RECORDS) {
        printf("Database full! Cannot add more records.\n");
        return;
    }
    
    Student newStudent;
    printf("\nEnter Student ID (Format: V24HE5A1): ");
    scanf("%s", newStudent.studentId);
    
    if(!validateStudentId(newStudent.studentId)) {
        printf("Invalid ID format! Use format like V24HE5A1\n");
        return;
    }
    
    if(isDuplicateId(newStudent.studentId)) {
        printf("Student ID already exists!\n");
        return;
    }
    
    printf("Enter Name: ");
    scanf(" %[^\n]", newStudent.name);
    printf("Enter DOB (DD-MM-YYYY): ");
    scanf("%s", newStudent.dob);
    printf("Enter Matriculation Percentage: ");
    scanf("%f", &newStudent.matricPercent);
    printf("Enter Intermediate Percentage: ");
    scanf("%f", &newStudent.interPercent);
    printf("Enter Graduation Percentage: ");
    scanf("%f", &newStudent.gradPercent);
    printf("Enter Contact Number: ");
    scanf("%s", newStudent.contact);
    printf("Enter Email ID: ");
    scanf("%s", newStudent.email);
    
    database[recordCount++] = newStudent;
    printf("Record added successfully!\n");
}

void printRecords() {
    if(recordCount == 0) {
        printf("No records to display!\n");
        return;
    }
    
    printf("\n%-10s %-20s %-12s %-8s %-8s %-8s %-15s %-20s\n", 
           "ID", "Name", "DOB", "Matric", "Inter", "Grad", "Contact", "Email");
    printf("---------------------------------------------------------------------------------------------------------\n");
    
    for(int i = 0; i < recordCount; i++) {
        printf("%-10s %-20s %-12s %-8.2f %-8.2f %-8.2f %-15s %-20s\n",
               database[i].studentId,
               database[i].name,
               database[i].dob,
               database[i].matricPercent,
               database[i].interPercent,
               database[i].gradPercent,
               database[i].contact,
               database[i].email);
    }
}

void saveDatabase() {
    FILE *file = fopen(FILENAME, "wb");
    if(file == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }
    
    fwrite(&recordCount, sizeof(int), 1, file);
    fwrite(database, sizeof(Student), recordCount, file);
    fclose(file);
    printf("Database saved successfully!\n");
}

void loadDatabase() {
    FILE *file = fopen(FILENAME, "rb");
    if(file == NULL) {
        printf("No existing database found. Starting fresh.\n");
        return;
    }
    
    fread(&recordCount, sizeof(int), 1, file);
    fread(database, sizeof(Student), recordCount, file);
    fclose(file);
    printf("Database loaded successfully! (%d records)\n", recordCount);
}

void deleteRecord() {
    if(recordCount == 0) {
        printf("No records to delete!\n");
        return;
    }
    
    char id[20];
    printf("Enter Student ID to delete: ");
    scanf("%s", id);
    
    int found = 0;
    for(int i = 0; i < recordCount; i++) {
        if(strcmp(database[i].studentId, id) == 0) {
            found = 1;
            // Shift all elements after i one position left
            for(int j = i; j < recordCount - 1; j++) {
                database[j] = database[j + 1];
            }
            recordCount--;
            printf("Record deleted successfully!\n");
            break;
        }
    }
    
    if(!found) {
        printf("Record not found!\n");
    }
}

void editRecord() {
    if(recordCount == 0) {
        printf("No records to edit!\n");
        return;
    }
    
    char id[20];
    printf("Enter Student ID to edit: ");
    scanf("%s", id);
    
    int found = -1;
    for(int i = 0; i < recordCount; i++) {
        if(strcmp(database[i].studentId, id) == 0) {
            found = i;
            break;
        }
    }
    
    if(found == -1) {
        printf("Record not found!\n");
        return;
    }
    
    printf("\nEdit Menu:\n");
    printf("1. Name\n2. DOB\n3. Matric Percentage\n");
    printf("4. Intermediate Percentage\n5. Graduation Percentage\n");
    printf("6. Contact\n7. Email\n");
    printf("Enter field to edit (1-7): ");
    
    int choice;
    scanf("%d", &choice);
    
    switch(choice) {
        case 1:
            printf("Enter new Name: ");
            scanf(" %[^\n]", database[found].name);
            break;
        case 2:
            printf("Enter new DOB (DD-MM-YYYY): ");
            scanf("%s", database[found].dob);
            break;
        case 3:
            printf("Enter new Matric Percentage: ");
            scanf("%f", &database[found].matricPercent);
            break;
        case 4:
            printf("Enter new Intermediate Percentage: ");
            scanf("%f", &database[found].interPercent);
            break;
        case 5:
            printf("Enter new Graduation Percentage: ");
            scanf("%f", &database[found].gradPercent);
            break;
        case 6:
            printf("Enter new Contact: ");
            scanf("%s", database[found].contact);
            break;
        case 7:
            printf("Enter new Email: ");
            scanf("%s", database[found].email);
            break;
        default:
            printf("Invalid choice!\n");
            return;
    }
    
    printf("Record updated successfully!\n");
}

void findRecord() {
    if(recordCount == 0) {
        printf("No records to search!\n");
        return;
    }
    
    char id[20];
    printf("Enter Student ID to find: ");
    scanf("%s", id);
    
    int found = 0;
    for(int i = 0; i < recordCount; i++) {
        if(strcmp(database[i].studentId, id) == 0) {
            found = 1;
            printf("\nStudent Record Found:\n");
            printf("ID: %s\n", database[i].studentId);
            printf("Name: %s\n", database[i].name);
            printf("DOB: %s\n", database[i].dob);
            printf("Matric Percentage: %.2f\n", database[i].matricPercent);
            printf("Intermediate Percentage: %.2f\n", database[i].interPercent);
            printf("Graduation Percentage: %.2f\n", database[i].gradPercent);
            printf("Contact: %s\n", database[i].contact);
            printf("Email: %s\n", database[i].email);
            break;
        }
    }
    
    if(!found) {
        printf("Record not found!\n");
    }
}

void reverseDisplay() {
    if(recordCount == 0) {
        printf("No records to display!\n");
        return;
    }
    
    printf("\nRecords in Reverse Order:\n");
    printf("%-10s %-20s %-12s %-8s %-8s %-8s %-15s %-20s\n", 
           "ID", "Name", "DOB", "Matric", "Inter", "Grad", "Contact", "Email");
    printf("---------------------------------------------------------------------------------------------------------\n");
    
    for(int i = recordCount - 1; i >= 0; i--) {
        printf("%-10s %-20s %-12s %-8.2f %-8.2f %-8.2f %-15s %-20s\n",
               database[i].studentId,
               database[i].name,
               database[i].dob,
               database[i].matricPercent,
               database[i].interPercent,
               database[i].gradPercent,
               database[i].contact,
               database[i].email);
    }
}

int validateStudentId(const char *id) {
    // Basic validation for format V24HE5A1
    if(strlen(id) != 8) return 0;
    if(id[0] != 'V') return 0;
    if(!isdigit(id[1])) return 0;
    if(!isdigit(id[2])) return 0;
    if(!isalpha(id[3])) return 0;
    if(!isalpha(id[4])) return 0;
    if(!isdigit(id[5])) return 0;
    if(!isalpha(id[6])) return 0;
    if(!isdigit(id[7])) return 0;
    return 1;
}

int isDuplicateId(const char *id) {
    for(int i = 0; i < recordCount; i++) {
        if(strcmp(database[i].studentId, id) == 0) {
            return 1;
        }
    }
    return 0;
}
