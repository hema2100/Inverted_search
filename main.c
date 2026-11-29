#include "inverted_search.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    file_list *head = NULL;
    main_node *HT[HT_SIZE] = {NULL};
    int choice;
    int create_flag = 0;
    int update_flag = 0;

    if (cla_validation(argc, argv, &head) == SUCCESS)
    {
        printf("Validation successful\n");
    }
    else
    {
        printf("Validation failure\n");
        return FAILURE;
    }

    do
    {
        printf("\n1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Database\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                if (create_flag == 1)
                {
                    printf("Error: Database already created\n");
                }
                else if (update_flag == 1)
                {
                    printf("Error: Cannot create after update\n");
                }
                else if (create_database(head, HT) == SUCCESS)
                {
                    create_flag = 1;
                    printf("Create database success\n");
                }
                else
                {
                    printf("Create database failure\n");
                }
                break;

            case 2:
                if (display_database(HT) == SUCCESS)
                {
                    printf("Display database success\n");
                }
                else
                {
                    printf("Display database failure\n");
                }
                break;

            case 3:
                if (search(HT) == SUCCESS)
                {
                    printf("Search database success\n");
                }
                else
                {
                    printf("Search database failure\n");
                }
                break;

            case 4:
                if (save_database(HT) == SUCCESS)
                {
                    printf("Save database success\n");
                }
                else
                {
                    printf("Save database failure\n");
                }
                break;

            case 5:
                if (update_flag == 1)
                {
                    printf("Error: Database already updated\n");
                }
                else if (create_flag == 1)
                {
                    printf("Error: Cannot update after create\n");
                }
                else if (update_database(HT) == SUCCESS)
                {
                    update_flag = 1;
                    printf("Update database success\n");
                }
                else
                {
                    printf("Update database failure\n");
                }
                break;

            case 6:
            printf("Exiting...\n");

            free_database(HT);
            free_file_list(&head);

    break;

            default:
                printf("Invalid choice\n");
        }

    } while (choice != 6);

    return SUCCESS;
}
