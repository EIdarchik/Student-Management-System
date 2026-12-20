#include <stdio.h>
#include "inst.h"

void add_students(){
    Student s;

    printf("Create new student profile by using next form ==>\nID Name Surname Major GPA\n============\n");

    while (scanf("%d %49s %49s %49s %f", &s.id, s.name, s.surname, s.major, &s.gpa) != 5) {
        printf("Invalid format! Try again:\n");
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
    }

    FILE *fcheck = fopen("students.txt", "r");
    if (fcheck != NULL){
        Student temp;
        while(fscanf(fcheck, "%d %49s %49s %49s %f", &temp.id, temp.name, temp.surname, temp.major, &temp.gpa) == 5)
        {
            if(temp.id == s.id)
            {
                printf("Student with ID %d already exists!\n============\n", s.id);
                fclose(fcheck);
                return;
            }
        }

        fclose(fcheck);
    }
    

    FILE *fadd = fopen("students.txt", "a");
    

    if (fadd == NULL){
        printf("No database found\n============\n");
        return;
    }

    fprintf(fadd, "%d %s %s %s %.2f\n", s.id, s.name, s.surname, s.major, s.gpa);
    fclose(fadd);
    printf("Student added!\n============\n");    
}
void delete_students(){
    Student s;

    int target;

    printf("Write an ID of student you want to delete\n============\n");
    while (scanf("%d", &target) != 1) {
        printf("Enter a valid ID number:\n");
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
    }

    FILE *fin = fopen("students.txt", "r");
    FILE *fout = fopen("temp.txt", "w");

    if (fin == NULL || fout == NULL) {
        printf("Error opening file\n============\n");
        if (fin != NULL) fclose(fin);
        if (fout != NULL) fclose(fout);
    return;
}

    int found = 0;

    while (fscanf(fin, "%d %49s %49s %49s %f", &s.id, s.name, s.surname, s.major, &s.gpa) == 5) 
    {
        if (s.id == target) {
            found = 1;
        } else {
            fprintf(fout, "%d %s %s %s %.2f\n", s.id, s.name, s.surname, s.major, s.gpa);
        }
    }

    fclose(fin);
    fclose(fout);

    if (found == 1)
    {
        remove("students.txt");
        rename("temp.txt", "students.txt");
        printf("Student deleted!\n============\n");
    }else {
        remove("temp.txt");
        printf("Student not found!\n============\n");
    }
}
void show_students(){
    FILE *fshow = fopen("students.txt", "r");
    if (fshow == NULL){
        printf("No database found\n============\n");
        return;
    }

    Student s;
    int count = 0;

    while(fscanf(fshow, "%d %49s %49s %49s %f", &s.id, s.name, s.surname, s.major, &s.gpa) == 5){
        printf("%d %s %s %s %.2f\n============\n", s.id, s.name, s.surname, s.major, s.gpa);
        count++;
    }
    if(count == 0){
            printf("No students found\n============\n");
        }
    fclose(fshow);
    
}
void update_students(){
    Student s;

    int target;

    printf("Write an ID of student you want to update\n============\n");

    while (scanf("%d", &target) != 1) {
        printf("Enter a valid ID number:\n");
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
    }

    FILE *fin = fopen("students.txt", "r");
    FILE *fout = fopen("temp.txt", "w");

    if (fin == NULL || fout == NULL) {
        printf("Error opening file\n============\n");
        if (fin != NULL) fclose(fin);
        if (fout != NULL) fclose(fout);
    return;
}

    int found = 0;

    while (fscanf(fin, "%d %49s %49s %49s %f", &s.id, s.name, s.surname, s.major, &s.gpa) == 5) 
    {
        if (s.id == target) {
            found = 1;
            printf("Update student profile by using next form ==>\nName Surname Major GPA\n============\n");

            while (scanf("%49s %49s %49s %f", s.name, s.surname, s.major, &s.gpa) != 4) {
                printf("Invalid format! Try again (Name Surname Major GPA):\n");
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF);
            }

            fprintf(fout, "%d %s %s %s %.2f\n", s.id, s.name, s.surname, s.major, s.gpa);
        } else {
            fprintf(fout, "%d %s %s %s %.2f\n", s.id, s.name, s.surname, s.major, s.gpa);
        }
    }

    fclose(fin);
    fclose(fout);

    if (found == 1)
    {
        remove("students.txt");
        rename("temp.txt", "students.txt");
        printf("Student updated!\n============\n");
    }else {
        remove("temp.txt");
        printf("Student not found!\n============\n");
    }
}
int main(int argc, char const *argv[])
{
    int choice;

    while (1)
    {
        printf("1.Add\n2.Delete\n3.Show\n4.Update\n5.Exit\n============\n");

        while (scanf("%d", &choice) != 1 || choice < 1 || choice > 5) {
            printf("Enter a valid number (1-5):\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
        }

        switch (choice)
        {
            case 1:
                add_students();
                break;
            case 2:
                delete_students();
                break;

            case 3:
                show_students();
                break;

            case 4:
                update_students();
                break;

            default:
                return 0;
        }
    }
    return 0;
}
