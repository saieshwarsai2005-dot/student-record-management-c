#include <stdio.h>
#include <string.h>
#include "student.h"

static void edit_node(struct student *node)
{
    printf("Current -> Roll No: %d | Name: %s | Percentage: %.2f\n",
           node->rollno, node->name, node->percentage);
    printf("Enter new details:\n");
    get_name(node->name);
    node->percentage = get_percentage();
    printf("Record updated successfully.\n");
}

void modify_record(struct student *head)
{
    char ch, name[50];
    int roll, count = 0;
    float pct;
    struct student *temp, *match = NULL;

    if (head == NULL)
    {
        printf("No student records available.\n");
        return;
    }

    printf("\nEnter which record to search for modification\n");
    printf("R/r : Search by roll number\n");
    printf("N/n : Search by name\n");
    printf("P/p : Search by percentage\n");
    printf("Enter choice: ");
    scanf(" %c", &ch);
    while (getchar() != '\n');

    if (ch == 'R' || ch == 'r')
    {
        printf("Enter roll number: ");
        if (scanf("%d", &roll) != 1)
        {
            while (getchar() != '\n');
            printf("Invalid roll number.\n");
            return;
        }
        while (getchar() != '\n');

        for (temp = head; temp != NULL; temp = temp->next)
        {
            if (temp->rollno == roll)
            {
                edit_node(temp);
                return;
            }
        }
        printf("Record not found.\n");
    }
    else if (ch == 'N' || ch == 'n')
    {
        get_name(name);

        for (temp = head; temp != NULL; temp = temp->next)
        {
            if (strcmp(temp->name, name) == 0)
            {
                match = temp;
                count++;
            }
        }

        if (count == 0)
        {
            printf("Record not found.\n");
        }
        else if (count == 1)
        {
            edit_node(match);
        }
        else
        {
            printf("\nMatching records:\n");
            printf("%-10s %-25s %s\n", "Roll No.", "Name", "Percentage");
            for (temp = head; temp != NULL; temp = temp->next)
            {
                if (strcmp(temp->name, name) == 0)
                    printf("%-10d %-25s %.2f\n", temp->rollno, temp->name, temp->percentage);
            }
            printf("Enter roll number to modify: ");
            if (scanf("%d", &roll) == 1)
            {
                while (getchar() != '\n');
                for (temp = head; temp != NULL; temp = temp->next)
                {
                    if (temp->rollno == roll)
                    {
                        edit_node(temp);
                        return;
                    }
                }
            }
            else
            {
                while (getchar() != '\n');
            }
            printf("Record not found.\n");
        }
    }
    else if (ch == 'P' || ch == 'p')
    {
        pct = get_percentage();

        for (temp = head; temp != NULL; temp = temp->next)
        {
            if (temp->percentage - pct > -0.01f && temp->percentage - pct < 0.01f)
            {
                match = temp;
                count++;
            }
        }

        if (count == 0)
        {
            printf("Record not found.\n");
        }
        else if (count == 1)
        {
            edit_node(match);
        }
        else
        {
            printf("\nMatching records:\n");
            printf("%-10s %-25s %s\n", "Roll No.", "Name", "Percentage");
            for (temp = head; temp != NULL; temp = temp->next)
            {
                if (temp->percentage - pct > -0.01f && temp->percentage - pct < 0.01f)
                    printf("%-10d %-25s %.2f\n", temp->rollno, temp->name, temp->percentage);
            }
            printf("Enter roll number to modify: ");
            if (scanf("%d", &roll) == 1)
            {
                while (getchar() != '\n');
                for (temp = head; temp != NULL; temp = temp->next)
                {
                    if (temp->rollno == roll)
                    {
                        edit_node(temp);
                        return;
                    }
                }
            }
            else
            {
                while (getchar() != '\n');
            }
            printf("Record not found.\n");
        }
    }
    else
    {
        printf("Invalid choice.\n");
    }
}
