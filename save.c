#include "inverted_search.h"

// Save database into backup file
int save_database(main_node *HT[])
{
    char file_name[50];
    FILE *fp;
    int index;

    printf("Enter the backup file name: ");
    scanf("%49s", file_name);

    int length = strlen(file_name);

    if (length < 4 || strcmp(file_name + length - 4, ".txt") != 0)
    {
        printf("Invalid file extension\n");
        return FAILURE;
    }

    fp = fopen(file_name, "w");

    if (fp == NULL)
    {
        printf("File open failure\n");
        return FAILURE;
    }

    for (index = 0; index < HT_SIZE; index++)
    {
        main_node *m_temp = HT[index];

        while (m_temp != NULL)
        {
            sub_node *s_temp = m_temp->sub_link;

            while (s_temp != NULL)
            {
                fprintf(fp, "#%d;%s;%d;%s;%d#\n",
                        index,
                        m_temp->word,
                        m_temp->file_count,
                        s_temp->file_name,
                        s_temp->word_count);

                s_temp = s_temp->sub_link;
            }

            m_temp = m_temp->main_link;
        }
    }

    fclose(fp);

    printf("Database saved successfully\n");

    return SUCCESS;
}