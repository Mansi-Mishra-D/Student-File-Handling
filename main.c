#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct Student {
    int roll;
    char name[50];
    float marks;
};

void addStudent();
void displayStudents();
void searchStudent();
void deleteStudent();

int main()
{
    int choice;
    do {
        printf("\n===== Student Record Management System =====\n");
        printf("1. Add Student\n");
        printf("2. Display All Student\n");
        printf("3. Search Student by Roll Number\n");
        printf("4. Delete Student by Roll Number\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        if(scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input! Please enter a number.\n");
            while (getchar() != '\n');
            choice = 0;
            continue;
        }
        switch(choice)
        {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: printf("\nExiting program... Goodbye!\n"); break;
            default: printf("\nInvalid choice! Try again.\n");
        }
    } while(choice != 5);
    return 0;
}

void addStudent()
{
    struct Student s;
    FILE *fp = fopen("student.txt", "a");
    size_t len;
    if(fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    } 
    printf("\nEnter Roll Number: ");
    scanf("%d",&s.roll);
    while(getchar() != '\n');
    printf("Enter Name: ");
    if (fgets(s.name, sizeof(s.name), stdin) != NULL)
    {
    len = strlen(s.name);
    if(len > 0 && s.name[len - 1]=='\n')
    {
        s.name[len - 1] = '\0';
    }
    }
    printf("Enter Marks: ");
    scanf("%f",&s.marks);

    fprintf(fp, "%d,%s,%.2f\n", s.roll, s.name, s.marks);
    fclose(fp);
    printf("✅ Student added successfully!\n");
}

void displayStudents() {
    struct Student s;
    FILE *fp = fopen("student.txt", "r");
    if(fp == NULL) {
        printf("\nNo records found! Add some students first.\n");
        return;
    }

    printf("\n----- Student Records -----\n");
    while(fscanf(fp,"%d,%[^,],%f",&s.roll,s.name,&s.marks) == 3)
    {
        printf("Roll: %d | Name: %s | Marks: %.2f\n",s.roll,s.name,s.marks);
    }
    fclose(fp);
}

void searchStudent()
{
    struct Student s;
    FILE *fp = fopen("student.txt", "r");
    int roll, found = 0;
    if(fp == NULL)
    {
        printf("\nNo records found!\n");
        return;
    }
    printf("\nEnter Roll Number to Search: ");
    scanf("%d", &roll);
    while(fscanf(fp, "%d,%[^,],%f\n", &s.roll, s.name, &s.marks) == 3)
    {
        if(s.roll == roll)
        {
            printf("\n✅ Record Found:\n");
            printf("Roll: %d | Name: %s | Marks: %.2f\n", s.roll, s.name, s.marks);
            found = 1;
            break;
        }
    }
    if(!found) printf("\n❌ No student found with Roll Number %d.\n", roll);
    fclose(fp);
}

void deleteStudent()
{
    struct Student s;
    FILE *fp = fopen("student.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    int roll, found = 0;
    if(fp == NULL)
    {
        printf("\nNo records found!\n");
        return;
    }
    printf("\nEnter Roll Number to Delete: ");
    scanf("%d", &roll);

    while(fscanf(fp, "%d,%[^,],%f\n", &s.roll, s.name, &s.marks) == 3)
    {
        if(s.roll != roll)
        {
            fprintf(temp, "%d,%s,%.2f\n", s.roll, s.name, s.marks);
        } 
        else{
            found = 1;
        }
    }
    fclose(fp);
    fclose(temp);
    remove("student.txt");
    rename("temp.txt", "student.txt");
    if(found)
    printf("\n✅ Record with Roll Number %d deleted successfully!\n", roll);
    else
    printf("\n❌ No student found with Roll Number %d.\n", roll);
}