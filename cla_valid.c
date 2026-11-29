
#include "inverted_search.h"

int cla_validation(int argc, char *argv[], file_list **head)
{
    FILE *fp;
    file_list *temp;
    file_list *new;

    if (argc < 4)
    {
        printf("Error: Minimum 3 files are required\n");
        return FAILURE;
    }

    for (int i = 1; i < argc; i++)
    {
        if (strlen(argv[i]) < 4)
        {
            printf("Invalid extension\n");
            return FAILURE;
        }

        if (strcmp(argv[i] + strlen(argv[i]) - 4, ".txt") != 0)
        {
            printf("Invalid extension\n");
            return FAILURE;
        }

        fp = fopen(argv[i], "r");

        if (fp == NULL)
        {
            printf("File doesn't exist\n");
            return FAILURE;
        }

        if (fgetc(fp) == EOF)
        {
            printf("File is empty\n");
            fclose(fp);
            return FAILURE;
        }

        rewind(fp);
        fclose(fp);

        temp = *head;

        while (temp != NULL)
        {
            if (strcmp(temp->file_name, argv[i]) == 0)
            {
                printf("Duplicate file found\n");
                return FAILURE;
            }

            temp = temp->link;
        }

        new = malloc(sizeof(file_list));

        if (new == NULL)
        {
            return FAILURE;
        }

        strcpy(new->file_name, argv[i]);
        new->link = NULL;

        if (*head == NULL)
        {
            *head = new;
        }
        else
        {
            temp = *head;

            while (temp->link != NULL)
            {
                temp = temp->link;
            }

            temp->link = new;
        }
    }

    printf("File extension is valid\n");

    print_list(*head);

    return SUCCESS;
}

void print_list(file_list *head)
{
    file_list *temp = head;

    while (temp != NULL)
    {
        printf("%s\n", temp->file_name);
        temp = temp->link;
    }
}
