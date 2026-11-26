#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

static void remove_by_roll(struct student **head, int roll)
{
    struct student *curr = *head, *prev = NULL;

    while (curr != NULL && curr->rollno != roll)
    {
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL)
    {
        printf("Roll No %d not found.\n", roll);
        return;
    }

    if (prev == NULL)
        *head = curr->next;
    else
        prev->next = curr->next;

    free(curr);
    printf("Record deleted successfully.\n");
}

void delete_record(struct student **head)
{
    char ch, name[50];
    int roll, count = 0;
    struct student *temp;

    if (*head == NULL)
    {
        printf("No student records available.\n");
        return;
    }

    printf("\nR/r : Enter roll number to delete\n");
    printf("N/n : Enter name to delete\n");
    printf("Enter choice: ");
    scanf(" %c", &ch);
    while (getchar() != '\n');

    if (ch == 'R' || ch == 'r')
    {
        printf("Enter roll number: ");
        if (scanf("%d", &roll) != 1 || roll <= 0)
        {
            while (getchar() != '\n');
            printf("Invalid roll number.\n");
            return;
        }
        while (getchar() != '\n');
        remove_by_roll(head, roll);
    }
    else if (ch == 'N' || ch == 'n')
    {
        get_name(name);

        for (temp = *head; temp != NULL; temp = temp->next)
        {
            if (strcmp(temp->name, name) == 0)
            {
                roll = temp->rollno;
                count++;
            }
        }

        if (count == 0)
        {
            printf("No record found with name %s.\n", name);
        }
        else if (count == 1)
        {
            remove_by_roll(head, roll);
        }
        else
        {
            printf("\nMatching records:\n");
            printf("%-10s %-25s %s\n", "Roll No.", "Name", "Percentage");
            for (temp = *head; temp != NULL; temp = temp->next)
            {
                if (strcmp(temp->name, name) == 0)
                    printf("%-10d %-25s %.2f\n", temp->rollno, temp->name, temp->percentage);
            }
            printf("Enter roll number to delete: ");
            if (scanf("%d", &roll) == 1)
            {
                while (getchar() != '\n');
                remove_by_roll(head, roll);
            }
            else
            {
                while (getchar() != '\n');
                printf("Invalid roll number.\n");
            }
        }
    }
    else
    {
        printf("Invalid choice.\n");
    }
}

void delete_all(struct student **head)
{
    struct student *temp;

    if (*head == NULL)
    {
        printf("List is already empty.\n");
        return;
    }

    while (*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
    printf("All records deleted from memory.\n");
}
