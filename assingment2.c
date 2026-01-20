#include <stdio.h>
#include <string.h>

void addinfo(int a[][5], char b[][20], int rollnumber, int mark1, int mark2, int mark3, int NFDA, char name[]) {
    for (int i = 0; i < 20; i++) {
        if (a[i][0] == 0) {
            a[i][0] = rollnumber;
            a[i][1] = mark1;
            a[i][2] = mark2;
            a[i][3] = mark3;
            a[i][4] = NFDA;
            strcpy(b[i], name);
            printf("Student added successfully!\n");
            break;
        }
    }
}

float average_marks(int a[][5], int i) {
    return (a[i][1] + a[i][2] + a[i][3]) / 3.0;
}

float attendance_percentage(int a[][5], int i, int totalNoOfDays) {
    return (a[i][4] * 100.0) / totalNoOfDays;
}

void change_marks(int a[][5], int mark1, int mark2, int mark3, int i) {
    a[i][1] = mark1;
    a[i][2] = mark2;
    a[i][3] = mark3;
    printf("Marks updated successfully!\n");
}

char grade(float avg) {
    if (avg >= 90) return 'A';
    else if (avg >= 70) return 'B';
    else if (avg >= 60) return 'C';
    else if (avg >= 50) return 'D';
    else return 'E';
}

void display(int a[][5], char b[][20], int totalNoOfDays) {
    printf("\n%-15s %-20s %-10s %-10s %-10s %-10s %-15s %-10s\n", "Roll Number", "Name", "mark1", "mark2", "mark3", "Average", "Attendance", "Grade");
    printf("--------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < 20; i++) {
        if (a[i][0] != 0) {
            float avg = average_marks(a, i);
            float attendance = attendance_percentage(a, i, totalNoOfDays);
            char g = grade(avg);
            printf("%-15d %-20s %-10d %-10d %-10d %-10.2f %-15.2f %-10c\n",
                   a[i][0], b[i], a[i][1], a[i][2], a[i][3], avg, attendance, g);
        }
    }
}

void shortlist_low_attendance(int a[][5], char b[][20], int totalNoOfDays) {
    printf("\nStudents with Attendance < 75%%:\n");
    printf("%-15s %-20s %-15s\n", "Roll Number", "Name", "Attendance (%)");
    printf("--------------------------------------------------------\n");

    for (int i = 0; i < 20; i++) {
        if (a[i][0] != 0) {
            float attendance = attendance_percentage(a, i, totalNoOfDays);
            if (attendance < 75.0) {
                printf("%-15d %-20s %-15.2f\n", a[i][0], b[i], attendance);
            }
        }
    }
}
int main() {
    int totalNoOfDays = 50;
    int student_data[20][5] = {
        {101, 78, 85, 91, 46},
        {102, 65, 72, 68, 42},
        {103, 89, 93, 95, 50}, };
    char names[20][20] = {
        "Aditi Sharma",
        "Rohan Patel",
        "Meera Nair",
    };

    int choice;
    do {
        printf("\n------------------------------\n");
        printf("         MENU OPTIONS         \n");
        printf("------------------------------\n");
        printf("1. Add new student data\n");
        printf("2. Change marks of an existing student\n");
        printf("3. Get a report on all students\n");
        printf("4. Shortlist students with attendance < 75%%\n");
        printf("5. Change total number of attendance days\n");
        printf("6. Exit\n");
        printf("Current total number of attendance days: %d\n", totalNoOfDays);
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                int roll, m1, m2, m3, att;
                char name[20];
                printf("Enter roll number: ");
                scanf("%d", &roll);

                int exists = 0;
                for (int i = 0; i < 20; i++) {
                    if (student_data[i][0] == roll) {
                        exists = 1;
                        break;
                    }
                }

                if (exists) {
                    printf("Roll number already exists!\n");
                    break;
                }

                printf("Enter name: ");
                scanf(" %19s", name);
                printf("Enter marks (3 subjects): ");
                scanf("%d %d %d", &m1, &m2, &m3);
                printf("Enter attendance days: ");
                scanf("%d", &att);
                addinfo(student_data, names, roll, m1, m2, m3, att, name);
                break;
            }
            case 2: {
                int roll, m1, m2, m3, index = -1;
                printf("Enter roll number: ");
                scanf("%d", &roll);

                for (int i = 0; i < 20; i++) {
                    if (student_data[i][0] == roll) {
                        index = i;
                        break;
                    }
                }

                if (index != -1) {
                    printf("Enter new marks (3 subjects): ");
                    scanf("%d %d %d", &m1, &m2, &m3);
                    change_marks(student_data, m1, m2, m3, index);
                } else {
                    printf("Student not found!\n");
                }
                break;
            }
            case 3:
                display(student_data, names, totalNoOfDays);
                break;
            case 4:
                shortlist_low_attendance(student_data, names, totalNoOfDays);
                break;
            case 5:
                printf("Enter new total number of attendance days: ");
                scanf("%d", &totalNoOfDays);
                break;
            case 6:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}
