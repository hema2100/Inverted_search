#include "inverted_search.h"

int update_database(main_node *HT[])
{
    char file_name[50];
    char word[50];
    char f_name[50];
    int index;
    int file_count;
    int word_count;
    int length;
    int records = 0;

    FILE *fp;

    main_node *tempHT[HT_SIZE] = {NULL};

    printf("Enter the backup file name: ");
    scanf("%49s", file_name);

    length = strlen(file_name);

    if (length < 4 || strcmp(file_name + length - 4, ".txt") != 0)
    {
        printf("Error: Invalid file extension\n");
        return FAILURE;
    }

    fp = fopen(file_name, "r");

    if (fp == NULL)
    {
        printf("Error: File open failure\n");
        return FAILURE;
    }

    while (1)
    {
        int result = fscanf(fp, " #%d;%49[^;];%d;%49[^;];%d#",
                           &index, word, &file_count, f_name, &word_count);

        if (result == EOF)
        {
            break;
        }

        if (result != 5)
        {
            printf("Error: Invalid backup file format\n");
            fclose(fp);
            free_database(tempHT);
            return FAILURE;
        }

        if (index < 0 || index >= HT_SIZE)
        {
            printf("Error: Invalid hash index\n");
            fclose(fp);
            free_database(tempHT);
            return FAILURE;
        }

        if (word[0] == '\0' || f_name[0] == '\0')
        {
            printf("Error: Invalid word or file name\n");
            fclose(fp);
            free_database(tempHT);
            return FAILURE;
        }

        if (file_count <= 0 || word_count <= 0)
        {
            printf("Error: Invalid count in backup file\n");
            fclose(fp);
            free_database(tempHT);
            return FAILURE;
        }

        if (hash_function(word) != index)
        {
            printf("Error: Hash index mismatch\n");
            fclose(fp);
            free_database(tempHT);
            return FAILURE;
        }

        main_node *m_temp = tempHT[index];
        main_node *prev = NULL;

        while (m_temp != NULL)
        {
            if (strcmp(m_temp->word, word) == 0)
            {
                break;
            }

            prev = m_temp;
            m_temp = m_temp->main_link;
        }

        if (m_temp == NULL)
        {
            main_node *new_main = malloc(sizeof(main_node));

            if (new_main == NULL)
            {
                printf("Error: Memory allocation failure\n");
                fclose(fp);
                free_database(tempHT);
                return FAILURE;
            }

            strcpy(new_main->word, word);
            new_main->file_count = 0;
            new_main->sub_link = NULL;
            new_main->main_link = NULL;

            if (tempHT[index] == NULL)
            {
                tempHT[index] = new_main;
            }
            else
            {
                prev->main_link = new_main;
            }

            m_temp = new_main;
        }

        sub_node *s_temp = m_temp->sub_link;

        while (s_temp != NULL)
        {
            if (strcmp(s_temp->file_name, f_name) == 0)
            {
                printf("Error: Duplicate record in backup file\n");
                fclose(fp);
                free_database(tempHT);
                return FAILURE;
            }

            s_temp = s_temp->sub_link;
        }

        if (insert_at_first(&m_temp, &m_temp->sub_link, f_name) == FAILURE)
        {
            printf("Error: Memory allocation failure\n");
            fclose(fp);
            free_database(tempHT);
            return FAILURE;
        }

        m_temp->sub_link->word_count = word_count;

        records++;
    }

    fclose(fp);

    if (records == 0)
    {
        printf("Error: Backup file is empty\n");
        free_database(tempHT);
        return FAILURE;
    }

    /* Validate stored file_count against rebuilt database */
    for (index = 0; index < HT_SIZE; index++)
    {
        main_node *m_temp = tempHT[index];

        while (m_temp != NULL)
        {
            sub_node *s_temp = m_temp->sub_link;
            int actual_count = 0;

            while (s_temp != NULL)
            {
                actual_count++;
                s_temp = s_temp->sub_link;
            }

            if (actual_count != m_temp->file_count)
            {
                printf("Error: File count mismatch\n");
                free_database(tempHT);
                return FAILURE;
            }

            m_temp = m_temp->main_link;
        }
    }

    /* Ensure the original database is empty */
    for (index = 0; index < HT_SIZE; index++)
    {
        if (HT[index] != NULL)
        {
            printf("Error: Database is not empty\n");
            free_database(tempHT);
            return FAILURE;
        }
    }

    /* Transfer temporary database to original hash table */
    for (index = 0; index < HT_SIZE; index++)
    {
        HT[index] = tempHT[index];
        tempHT[index] = NULL;
    }

    printf("Database updated successfully\n");

    return SUCCESS;
}