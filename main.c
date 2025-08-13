#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Student {
    int id;
    char name[50];
    int age;
    char hometown[50];
    char className[50];
    char phone[20];
    struct Student *next; // for singly linked list
} Student;

typedef struct GradStudent {
    int id;
    char name[50];
    int age;
    char hometown[50];
    char className[50];
    char phone[20];
    struct GradStudent *prev, *next; // for doubly linked list
} GradStudent;

Student *head = NULL;
GradStudent *gradHead = NULL;

// Helper function to remove newline from fgets
void trimNewline(char *str) {
    str[strcspn(str, "\n")] = 0;
}

// Add student to singly linked list
void addStudent() {
    Student *newStu = (Student*)malloc(sizeof(Student));

    printf("Enter ID: ");
    scanf("%d", &newStu->id);
    getchar(); // clear newline

    printf("Enter Name: ");
    fgets(newStu->name, sizeof(newStu->name), stdin);
    trimNewline(newStu->name);

    printf("Enter Age: ");
    scanf("%d", &newStu->age);
    getchar();

    printf("Enter Hometown: ");
    fgets(newStu->hometown, sizeof(newStu->hometown), stdin);
    trimNewline(newStu->hometown);

    printf("Enter Class: ");
    fgets(newStu->className, sizeof(newStu->className), stdin);
    trimNewline(newStu->className);

    printf("Enter Phone: ");
    fgets(newStu->phone, sizeof(newStu->phone), stdin);
    trimNewline(newStu->phone);

    newStu->next = head;
    head = newStu;

    printf("Student added!\n");
}

// Display current students
void displayStudents() {
    if (!head) {
        printf("No students.\n");
        return;
    }
    Student *temp = head;
    printf("=== CURRENT STUDENTS ===\n");
    while (temp) {
        printf("ID: %d | Name: %s | Age: %d | Hometown: %s | Class: %s | Phone: %s\n",
               temp->id, temp->name, temp->age, temp->hometown, temp->className, temp->phone);
        temp = temp->next;
    }
}

// Delete student by ID
void deleteStudent() {
    int id;
    printf("Enter ID to delete: ");
    scanf("%d", &id);
    getchar();

    Student *temp = head, *prev = NULL;
    while (temp && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }
    if (!temp) {
        printf("Student not found.\n");
        return;
    }
    if (!prev) head = temp->next;
    else prev->next = temp->next;
    free(temp);
    printf("Student deleted.\n");
}

// Update student by ID
void updateStudent() {
    int id;
    printf("Enter ID to update: ");
    scanf("%d", &id);
    getchar();

    Student *temp = head;
    while (temp && temp->id != id) {
        temp = temp->next;
    }
    if (!temp) {
        printf("Student not found.\n");
        return;
    }

    printf("Enter new Name: ");
    fgets(temp->name, sizeof(temp->name), stdin);
    trimNewline(temp->name);

    printf("Enter new Age: ");
    scanf("%d", &temp->age);
    getchar();

    printf("Enter new Class: ");
    fgets(temp->className, sizeof(temp->className), stdin);
    trimNewline(temp->className);

    printf("Enter new Phone: ");
    fgets(temp->phone, sizeof(temp->phone), stdin);
    trimNewline(temp->phone);

    printf("Student updated.\n");
}

// Mark student as graduated
void graduateStudent() {
    int id;
    printf("Enter ID to graduate: ");
    scanf("%d", &id);
    getchar();

    Student *temp = head, *prev = NULL;
    while (temp && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }
    if (!temp) {
        printf("Student not found.\n");
        return;
    }

    // Remove from current list
    if (!prev) head = temp->next;
    else prev->next = temp->next;

    // Add to graduated list
    GradStudent *grad = (GradStudent*)malloc(sizeof(GradStudent));
    *grad = (GradStudent){
        temp->id, "", temp->age, "", "", "",
        NULL, gradHead
    };
    strcpy(grad->name, temp->name);
    strcpy(grad->hometown, temp->hometown);
    strcpy(grad->className, temp->className);
    strcpy(grad->phone, temp->phone);
    if (gradHead) gradHead->prev = grad;
    gradHead = grad;

    free(temp);
    printf("Student graduated.\n");
}

// Sort students by class using bubble sort
void sortByClass() {
    if (!head) return;
    int swapped;
    do {
        swapped = 0;
        Student *curr = head;
        while (curr->next) {
            if (strcmp(curr->className, curr->next->className) > 0) {
                Student temp = *curr;
                *curr = *curr->next;
                *curr->next = temp;
                Student *tmpPtr = curr->next->next;
                curr->next->next = temp.next;
                curr->next = tmpPtr;
                swapped = 1;
            }
            curr = curr->next;
        }
    } while (swapped);
    printf("Sorted by class.\n");
}

// Search student by name
void searchByName() {
    char name[50];
    printf("Enter name to search: ");
    fgets(name, sizeof(name), stdin);
    trimNewline(name);

    Student *temp = head;
    int found = 0;
    while (temp) {
        if (strcmp(temp->name, name) == 0) {
            printf("ID: %d | Name: %s | Age: %d | Hometown: %s | Class: %s | Phone: %s\n",
                   temp->id, temp->name, temp->age, temp->hometown, temp->className, temp->phone);
            found = 1;
        }
        temp = temp->next;
    }
    if (!found) printf("No student found.\n");
}

// Free memory
void freeAll() {
    while (head) {
        Student *tmp = head;
        head = head->next;
        free(tmp);
    }
    while (gradHead) {
        GradStudent *tmp = gradHead;
        gradHead = gradHead->next;
        free(tmp);
    }
}

int main() {
    int choice;
    do {
        printf("\n---- STUDENT MANAGER ----\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Delete Student by ID\n");
        printf("4. Update Student\n");
        printf("5. Graduate Student\n");
        printf("6. Sort Students by Class\n");
        printf("7. Search by Name\n");
        printf("8. Exit\n");
        printf("Choose: ");
        scanf("%d", &choice);
        getchar(); // clear newline

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: deleteStudent(); break;
            case 4: updateStudent(); break;
            case 5: graduateStudent(); break;
            case 6: sortByClass(); break;
            case 7: searchByName(); break;
            case 8: freeAll(); printf("Goodbye!\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 8);
    return 0;
}
