#include "inverted_search.h"

int display_database(main_node *HT[])
{
    int index;
    int empty = 1;

    // Check whether database is empty
    for (index = 0; index < HT_SIZE; index++)
    {
        if (HT[index] != NULL)
        {
            empty = 0;
            break;
        }
    }

    if (empty)
    {
        printf("Database is empty\n");
        return FAILURE;
    }

    printf("Index\tWord\tFile_count\tFile_name\tWord_count\n");

    for (index = 0; index < HT_SIZE; index++)
    {
        main_node *m_temp = HT[index];

        while (m_temp != NULL)
        {
            sub_node *s_temp = m_temp->sub_link;

            while (s_temp != NULL)
            {
                printf("%d\t%s\t%d\t%s\t%d\n",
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

    return SUCCESS;
}