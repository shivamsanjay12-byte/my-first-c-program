#include <stdio.h>

struct Student
{
    int roll;
    char name[50];
    float marks[3];
    float total;
    float average;
};

// Function to calculate result
void calculate(struct Student *s)
{
    int i;
    s->total = 0;

    for (i = 0; i < 3; i++)
    {
        s->total += s->marks[i];
    }

    s->average = s->total / 3;
}

// Function to add students
void addStudent(struct Student s[], int n)
{
    int i, j;

    for (i = 0; i < n; i++)
    {
        printf("\nEnter details of student %d\n", i + 1);

        printf("Enter Roll Number: ");
        scanf("%d", &s[i].roll);

        printf("Enter Name: ");
        scanf(" %49[^\n]", s[i].name);

        for (j = 0; j < 3; j++)
        {
            printf("Enter marks of subject %d: ", j + 1);
            scanf("%f", &s[i].marks[j]);
        }

        calculate(&s[i]);
    }
}

// Function to display students
void display(struct Student s[], int n)
{
    int i;

    printf("\n--- Student Records ---\n");

    for (i = 0; i < n; i++)
    {
        printf("\nRoll Number: %d", s[i].roll);
        printf("\nName: %s", s[i].name);
        printf("\nTotal Marks: %.2f", s[i].total);
        printf("\nAverage Marks: %.2f\n", s[i].average);
    }
}

// Function to search student
void search(struct Student s[], int n)
{
    int roll, i, found = 0;

    printf("\nEnter Roll Number to search: ");
    scanf("%d", &roll);

    for (i = 0; i < n; i++)
    {
        if (s[i].roll == roll)
        {
            printf("\nStudent Found!");
            printf("\nName: %s", s[i].name);
            printf("\nTotal: %.2f", s[i].total);
            printf("\nAverage: %.2f\n", s[i].average);

            found = 1;
            break;
        }
    }

    if (found == 0)
        printf("Student not found.\n");
}

// Function to save records in file
void saveFile(struct Student s[], int n)
{
    int i;
    FILE *fp;

    fp = fopen("students.txt", "w");

    if (fp == NULL)
    {
        printf("File cannot be opened.\n");
        return;
    }

    for (i = 0; i < n; i++)
    {
        fprintf(fp, "%d %s %.2f %.2f %.2f %.2f %.2f\n",
                s[i].roll, s[i].name,
                s[i].marks[0], s[i].marks[1],
                s[i].marks[2], s[i].total,
                s[i].average);
    }

    fclose(fp);
    printf("\nRecords saved successfully!\n");
}

// Function to retrieve records from file
void retrieveFile()
{
    int roll;
    char name[50];
    float m1, m2, m3, total, average;
    FILE *fp;

    fp = fopen("students.txt", "r");

    if (fp == NULL)
    {
        printf("No saved records found.\n");
        return;
    }

    printf("\n--- Records From File ---\n");

    while (fscanf(fp, "%d %49s %f %f %f %f %f",
                  &roll, name, &m1, &m2, &m3,
                  &total, &average) == 7)
    {
        printf("\nRoll: %d", roll);
        printf("\nName: %s", name);
        printf("\nTotal: %.2f", total);
        printf("\nAverage: %.2f\n", average);
    }

    fclose(fp);
}

// Main function
int main()
{
    struct Student s[5];
    int choice;

    do
    {
        printf("\n===== STUDENT MANAGEMENT SYSTEM =====");
        printf("\n1. Add Student");
        printf("\n2. Display Students");
        printf("\n3. Search Student");
        printf("\n4. Save Records");
        printf("\n5. Retrieve Records");
        printf("\n6. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addStudent(s, 5);
                break;

            case 2:
                display(s, 5);
                break;

            case 3:
                search(s, 5);
                break;

            case 4:
                saveFile(s, 5);
                break;

            case 5:
                retrieveFile();
                break;

            case 6:
                printf("Exiting Program...");
                break;

            default:
                printf("Invalid Choice!");
        }

    } while (choice != 6);

    return 0;
}

