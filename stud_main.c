#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

void get_name(char *name)
{
    int len;
    while (1)
    {
        printf("Enter name: ");
        fgets(name, 50, stdin);
        len = strlen(name);
        if (len > 0 && name[len - 1] == '\n')
            name[len - 1] = '\0';

        if (strlen(name) > 0)
            return;
        printf("Name cannot be empty.\n");
    }
}

float get_percentage(void)
{
    float pct;
    while (1)
    {
        printf("Enter percentage (0 - 100): ");
        if (scanf("%f", &pct) == 1 && pct >= 0.0f && pct <= 100.0f)
        {
            while (getchar() != '\n');
            return pct;
        }
        while (getchar() != '\n');
        printf("Invalid percentage. Try again.\n");
    }
}

void sort_records(struct student *head)
{
    char ch, tmp_name[50];
    int tmp_roll;
    float tmp_pct;
    struct student *p, *q;

    if (head == NULL || head->next == NULL)
    {
        printf("Not enough records to sort.\n");
        return;
    }

    printf("\nN/n : Sort with name\n");
    printf("P/p : Sort with percentage\n");
    printf("Enter choice: ");
    scanf(" %c", &ch);
    while (getchar() != '\n');

    if (ch != 'N' && ch != 'n' && ch != 'P' && ch != 'p')
    {
        printf("Invalid choice.\n");
        return;
    }

    for (p = head; p != NULL; p = p->next)
    {
        for (q = p->next; q != NULL; q = q->next)
        {
            if (((ch == 'N' || ch == 'n') && strcmp(p->name, q->name) > 0) ||
                ((ch == 'P' || ch == 'p') && p->percentage < q->percentage))
            {
                tmp_roll = p->rollno;
                p->rollno = q->rollno;
                q->rollno = tmp_roll;

                strcpy(tmp_name, p->name);
                strcpy(p->name, q->name);
                strcpy(q->name, tmp_name);

                tmp_pct = p->percentage;
                p->percentage = q->percentage;
                q->percentage = tmp_pct;
            }
        }
    }

    printf("List sorted successfully.\n");
}

void reverse_list(struct student **head)
{
    struct student *prev = NULL, *curr = *head, *next = NULL;

    if (*head == NULL || (*head)->next == NULL)
    {
        printf("Not enough records to reverse.\n");
        return;
    }

    while (curr != NULL)
    {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }

    *head = prev;
    printf("List reversed successfully.\n");
}

int main(void)
{
    struct student *head = NULL;
    char ch;

    load_records(&head);

    while (1)
    {
        printf("\n===== STUDENT RECORD MENU =====\n");
        printf("a/A : Add new record\n");
        printf("d/D : Delete a record\n");
        printf("s/S : Show the list\n");
        printf("m/M : Modify a record\n");
        printf("v/V : Save records\n");
        printf("e/E : Exit\n");
        printf("t/T : Sort the list\n");
        printf("l/L : Delete all the records\n");
        printf("r/R : Reverse the list\n");
        printf("Enter your choice: ");

        scanf(" %c", &ch);
        while (getchar() != '\n');

        switch (ch)
        {
            case 'a': case 'A': add_record(&head); break;
            case 'd': case 'D': delete_record(&head); break;
            case 's': case 'S': show_records(head); break;
            case 'm': case 'M': modify_record(head); break;
            case 'v': case 'V': save_records(head); break;
            case 't': case 'T': sort_records(head); break;
            case 'l': case 'L': delete_all(&head); break;
            case 'r': case 'R': reverse_list(&head); break;

            case 'e': case 'E':
                printf("\nS/s : Save and exit\n");
                printf("E/e : Exit without saving\n");
                printf("Enter choice: ");
                scanf(" %c", &ch);
                while (getchar() != '\n');

                if (ch == 'S' || ch == 's')
                {
                    save_records(head);
                    delete_all(&head);
                    return 0;
                }
                else if (ch == 'E' || ch == 'e')
                {
                    delete_all(&head);
                    return 0;
                }
                else
                {
                    printf("Invalid choice.\n");
                }
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }
    }
}
