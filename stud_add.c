#include <stdio.h>
#include <stdlib.h>
#include "student.h"

void add_record(struct student **head)
{
    struct student *new_node = malloc(sizeof(struct student));
    struct student *temp;
    int roll = 1, found;

    if (new_node == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    /* Find smallest unused positive roll number */
    while (1)
    {
        found = 0;
        for (temp = *head; temp != NULL; temp = temp->next)
        {
            if (temp->rollno == roll)
            {
                found = 1;
                break;
            }
        }
        if (!found)
            break;
        roll++;
    }

    new_node->rollno = roll;
    printf("Assigned Roll No: %d\n", roll);
    get_name(new_node->name);
    new_node->percentage = get_percentage();
    new_node->next = NULL;

    if (*head == NULL)
    {
        *head = new_node;
    }
    else
    {
        temp = *head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = new_node;
    }

    printf("Record added successfully.\n");
}
