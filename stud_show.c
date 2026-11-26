#include <stdio.h>
#include "student.h"

void show_records(struct student *head)
{
    if (head == NULL)
    {
        printf("No student records available.\n");
        return;
    }

    printf("\n%-10s %-25s %s\n", "Roll No.", "Name", "Percentage");
    printf("-----------------------------------------------\n");

    while (head != NULL)
    {
        printf("%-10d %-25s %.2f\n", head->rollno, head->name, head->percentage);
        head = head->next;
    }
}
