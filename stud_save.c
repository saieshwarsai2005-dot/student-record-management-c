#include <stdio.h>
#include <stdlib.h>
#include "student.h"

void save_records(struct student *head)
{
    FILE *fp = fopen("student.dat", "wb");
    if (fp == NULL)
    {
        printf("Error opening student.dat.\n");
        return;
    }

    while (head != NULL)
    {
        fwrite(head, sizeof(struct student), 1, fp);
        head = head->next;
    }

    fclose(fp);
    printf("Records saved to student.dat.\n");
}

void load_records(struct student **head)
{
    FILE *fp = fopen("student.dat", "rb");
    struct student data, *new_node, *tail = NULL;

    if (fp == NULL)
        return;

    while (fread(&data, sizeof(struct student), 1, fp) == 1)
    {
        new_node = malloc(sizeof(struct student));
        if (new_node == NULL)
            break;

        *new_node = data;
        new_node->next = NULL;

        if (*head == NULL)
            *head = new_node;
        else
            tail->next = new_node;

        tail = new_node;
    }

    fclose(fp);
}
